// External Rust ESP v2 - menu, aimbot, skeleton.
// Runs unprivileged: reads game memory through the live hypervisor's
// identity mapping; no game-module injection, no handles to the game.
#define RUST_SDK_DRIVER_HEADER "memory_reader.h"
#include "rust_sdk.h"

#include <SharedCheatLibrary\internal.hpp>
#include <SharedCheatLibrary\communication.hpp>
#include "loader.h"
#include "vdm.hpp"

#include <cstdio>
#include <cmath>
#include <malloc.h>
#include <thread>

RustReader* g_driver = nullptr;
SKLibVdm vdm;

DWORD64 gameCr3 = 0;
ULONG64 callbackAddress = 0;
constexpr DWORD64 sklibKey = 0xcc717f65b6da49d2;

struct Vec3 { float x, y, z; };

// ---- feature settings (menu-controlled) ----
struct Settings {
    bool boxEsp = true;
    bool nameTags = true;
    bool distanceTags = true;
    bool skeletonEsp = true;
    bool aimbot = true;
    bool showFov = true;
    float aimFov = 5.0f;        // radius in degrees
    float aimSmoothing = 5.0f;  // 1 = instant, higher = slower
    int aimKey = VK_XBUTTON2;   // mouse side button (rebindable)
    int targetBone = 0;         // 0=chest, 1=head
};
static Settings g_settings;

// menu state
static bool g_showMenu = false;
static int g_menuIndex = 0;
static int g_menuCount = 10; // number of toggleable items

// ---- shared entity snapshot (scan thread -> render thread) ----
// skeleton chain indices into EspEntity.bones[]
// 0 pelvis, 1 spine2, 2 spine4, 3 neck, 4 head,
// 5 l_clav, 6 l_uparm, 7 l_fore, 8 l_hand,
// 9 r_clav, 10 r_uparm, 11 r_fore, 12 r_hand,
// 13 l_hip, 14 l_knee, 15 l_foot, 16 r_hip, 17 r_knee, 18 r_foot
constexpr int BONE_PELVIS = 0, BONE_SPINE2 = 1, BONE_SPINE4 = 2, BONE_NECK = 3, BONE_HEAD = 4;
constexpr int BONE_LCLAV = 5, BONE_LUPARM = 6, BONE_LFORE = 7, BONE_LHAND = 8;
constexpr int BONE_RCLAV = 9, BONE_RUPARM = 10, BONE_RFORE = 11, BONE_RHAND = 12;
constexpr int BONE_LHIP = 13, BONE_LKNEE = 14, BONE_LFOOT = 15, BONE_RHIP = 16, BONE_RKNEE = 17, BONE_RFOOT = 18;

struct EspEntity {
    float x, y, z;
    float headX, headY, headZ;   // head position for aimbot targeting
    float hp;
    float dist;
    char name[36];
    bool isPlayer;
    bool isNpc;
    std::uintptr_t addr;         // entity pointer: aimbot re-reads live positions
    Vec3 bones[19];              // skeleton chain (3D, scan-time capture)
};
static std::vector<EspEntity> g_entities;
static SRWLOCK g_entityLock = { 0 };

static std::uintptr_t g_gameBase = 0;

// il2cpp gchandle target resolution
static std::uintptr_t ResolveHandle(std::uintptr_t uHandle) {
    if (!uHandle)
        return 0;
    const auto uTarget = g_driver->read<std::uintptr_t>(uHandle);
    return uTarget ? uTarget : uHandle;
}

// read a bone world position from the bone array
static Vec3 BonePosition(std::uintptr_t uBones, int boneIndex) {
    using namespace rust_sdk;
    if (!uBones || boneIndex < 0)
        return {};
    const auto uCount = g_driver->read<std::uint32_t>(uBones + model::bone_array_count_off);
    if ((uint32_t)boneIndex >= uCount)
        return {};
    const auto uManaged = g_driver->read<std::uintptr_t>(uBones + model::bone_array_data_off + boneIndex * 8);
    if (!uManaged)
        return {};
    const auto uNative = g_driver->read<std::uintptr_t>(uManaged + unity_object::cached_ptr);
    if (!uNative)
        return {};
    const auto uData = g_driver->read<std::uintptr_t>(uNative + unity_transform::indirect_ptr_off);
    if (!uData)
        return {};
    return g_driver->read<Vec3>(uData + transform_data::root_pos_off);
}

static Vec3 EntityPosition(std::uintptr_t uEntity) {
    using namespace rust_sdk;
    const auto uModel = g_driver->read<std::uintptr_t>(uEntity + base_entity::model);
    if (!uModel)
        return {};
    const auto uBones = g_driver->read<std::uintptr_t>(uModel + model::boneTransforms);
    if (!uBones)
        return {};
    return BonePosition(uBones, 0); // root bone
}

static Vec3 HeadPosition(std::uintptr_t uEntity) {
    using namespace rust_sdk;
    const auto uModel = g_driver->read<std::uintptr_t>(uEntity + base_entity::model);
    if (!uModel)
        return {};
    const auto uBones = g_driver->read<std::uintptr_t>(uModel + model::boneTransforms);
    if (!uBones)
        return {};
    // the rig's head bone (live-probed index 0x35 from the SDK dump)
    auto head = BonePosition(uBones, model::head_bone_idx);
    if (!head.x && !head.y && !head.z) {
        // fallback: neck bone + 0.15m up
        auto neck = BonePosition(uBones, model::neck_bone_idx);
        return { neck.x, neck.y + 0.15f, neck.z };
    }
    return head;
}

// read an il2cpp string
static std::string ReadIl2String(std::uintptr_t uStr, size_t maxChars = 32) {
    std::string out;
    if (!uStr)
        return out;
    const auto len = g_driver->read<std::uint32_t>(uStr + 0x10);
    if (!len || len > 256)
        return out;
    wchar_t buf[128] = {};
    auto sz = len; if (sz > 127) sz = 127;
    if (!g_driver->read_memory((void*)(uStr + 0x14), buf, sz * sizeof(wchar_t)))
        return out;
    int n = WideCharToMultiByte(CP_UTF8, 0, buf, sz, nullptr, 0, nullptr, nullptr);
    out.resize(n);
    WideCharToMultiByte(CP_UTF8, 0, buf, sz, out.data(), n, nullptr, nullptr);
    if (out.size() > maxChars) out.resize(maxChars);
    return out;
}

static Vec3 CameraPosition() {
    using namespace rust_sdk;
    const auto uKlass = g_driver->read<std::uintptr_t>(g_gameBase + main_camera::main_camera_c);
    if (!uKlass) return {};
    const auto uSfd = g_driver->read<std::uintptr_t>(uKlass + main_camera::static_fields);
    if (!uSfd) return {};
    const auto uCamera = g_driver->read<std::uintptr_t>(uSfd + main_camera::camera_object);
    if (!uCamera) return {};
    const auto uNative = g_driver->read<std::uintptr_t>(uCamera + main_camera::cached_ptr);
    if (!uNative) return {};
    return g_driver->read<Vec3>(uNative + camera::position);
}

static bool GetViewMatrix(float m[16], Vec3& camPos) {
    using namespace rust_sdk;
    const auto uKlass = g_driver->read<std::uintptr_t>(g_gameBase + main_camera::main_camera_c);
    if (!uKlass) return false;
    const auto uSfd = g_driver->read<std::uintptr_t>(uKlass + main_camera::static_fields);
    if (!uSfd) return false;
    const auto uCamera = g_driver->read<std::uintptr_t>(uSfd + main_camera::camera_object);
    if (!uCamera) return false;
    const auto uNative = g_driver->read<std::uintptr_t>(uCamera + main_camera::cached_ptr);
    if (!uNative) return false;
    camPos = g_driver->read<Vec3>(uNative + camera::position);
    return g_driver->read_memory((void*)(uNative + camera::viewMatrix), m, 16 * sizeof(float));
}

static bool AttachAndMap() {
    if (!loader::LoadSKLib(sklibKey, &callbackAddress, true)) {
        Log("[-] hypervisor is not running");
        return false;
    }
    vdm.Init(sklibKey, callbackAddress);

    KERNEL_REQUEST kernelRequest = {};
    kernelRequest.instructionID = INST_IDENTITY_MAP;
    if (!vdm.CallbackInvoke(&kernelRequest)) {
        Log("[-] identity mapping failed");
        return false;
    }

    g_driver = new RustReader();
    g_driver->Init((PVOID)kernelRequest.pIdentityMapping, &gameCr3);

    kernelRequest = {};
    kernelRequest.instructionID = INST_SUBSCRIBE_GAME;
    kernelRequest.procInfo.pImageName = (char*)"RustClient.exe";
    kernelRequest.procInfo.cr3 = &gameCr3;
    kernelRequest.procInfo.mapInfo.pBuffer = nullptr;
    kernelRequest.procInfo.mapInfo.bMapped = false;
    kernelRequest.procInfo.mapInfo.bEPTHide = false;
    kernelRequest.procInfo.mapInfo.sz = 0;
    vdm.CallbackInvoke(&kernelRequest);
    return true;
}

static std::uintptr_t FindGameModule(const char* pNameUtf8) {
    std::uintptr_t uBase = 0;
    if (!gameCr3)
        return 0;
    PROC_INFO* p = (PROC_INFO*)_aligned_malloc(sizeof(*p), 0x1000);
    memset(p, 0, sizeof(*p));
    if (CPU::CPUIDVmCall(VMCALL_GET_INFO, (ULONG64)p, (ULONG64)&gameCr3, sklibKey) == 0 && p->pPeb) {
        const auto uLdr = g_driver->read<std::uintptr_t>(p->pPeb + 0x18);
        if (uLdr) {
            const auto uHead = uLdr + 0x10;
            auto uCur = g_driver->read<std::uintptr_t>(uHead);
            for (int i = 0; i < 300 && uCur && uCur != uHead; i++) {
                const auto uDllBase = g_driver->read<std::uintptr_t>(uCur + 0x30);
                auto uLen = g_driver->read<unsigned short>(uCur + 0x58);
                const auto uBuf = g_driver->read<std::uintptr_t>(uCur + 0x60);
                if (uLen && uLen < 260 && uBuf) {
                    wchar_t wName[64] = {};
                    auto sz = uLen; if (sz > sizeof(wName) - 2) sz = sizeof(wName) - 2;
                    if (g_driver->read_memory((void*)uBuf, wName, sz)) {
                        char a[64] = {};
                        for (int j = 0; j < sz / 2 && j < 63; j++) {
                            auto c = wName[j];
                            a[j] = (char)((c >= L'a' && c <= L'z') ? c - 32 : c);
                        }
                        if (!_stricmp(a, pNameUtf8)) { uBase = uDllBase; break; }
                    }
                }
                uCur = g_driver->read<std::uintptr_t>(uCur);
            }
        }
    }
    _aligned_free(p);
    return uBase;
}

static bool WaitForGame() {
    PROC_INFO* pProcInfo = (PROC_INFO*)_aligned_malloc(sizeof(*pProcInfo), 0x1000);
    for (int i = 0; i < 3600; i++) {
        memset(pProcInfo, 0, sizeof(*pProcInfo));
        NTSTATUS nt = CPU::CPUIDVmCall(VMCALL_GET_INFO, (ULONG64)pProcInfo, (ULONG64)&gameCr3, sklibKey);
        if (!gameCr3 && pProcInfo->lastTrackedCr3)
            gameCr3 = pProcInfo->lastTrackedCr3;
        if (nt == 0 && pProcInfo->lastDllBase && gameCr3) {
            g_gameBase = pProcInfo->lastDllBase;
            _aligned_free(pProcInfo);
            return g_gameBase != 0;
        }
        if (gameCr3 && !g_gameBase) {
            g_gameBase = FindGameModule("GameAssembly.dll");
            if (g_gameBase) {
                _aligned_free(pProcInfo);
                return true;
            }
        }
        Sleep(1000);
    }
    _aligned_free(pProcInfo);
    return false;
}

// ---- scan thread ----
static void ScanLoop() {
    using namespace rust_sdk;
    static std::uintptr_t s_clsBasePlayer = 0;
    Vec3 cam = CameraPosition();
    int iter = 0;
    DWORD64 lastExitTotal = 0;

    for (;;) {
        if (!s_clsBasePlayer)
            s_clsBasePlayer = g_driver->read<std::uintptr_t>(g_gameBase + klass_rvas::BasePlayer);

        PROC_INFO* p = (PROC_INFO*)_aligned_malloc(sizeof(*p), 0x1000);
        memset(p, 0, sizeof(*p));
        if (CPU::CPUIDVmCall(VMCALL_GET_INFO, (ULONG64)p, (ULONG64)&gameCr3, sklibKey) == 0
            && p->lastTrackedCr3) {
            gameCr3 = p->lastTrackedCr3;
        }
        // exit profiling readout every 5s: which VM-exit dominates and
        // what the HV is actually costing
        if (++iter % 25 == 0 && p->exitTotal) {
            printf("hv-exits: total=%llu cycles=%llu | top: ", p->exitTotal, p->exitCyclesTotal);
            for (int slot = 0; slot < 4; slot++) {
                if (!p->exitCountTop[slot]) break;
                printf("r%llu(n=%llu,c=%llu) ",
                    p->exitReasonTop[slot], p->exitCountTop[slot], p->exitCyclesTop[slot]);
            }
            printf("| crQual=0x%llu types=[%llu,%llu,%llu,%llu] | eptGfn=%llu*%llu | delta=%llu\n",
                p->exitCrQual, p->exitCrTypes[0], p->exitCrTypes[1], p->exitCrTypes[2], p->exitCrTypes[3],
                p->exitEptGfn, p->exitEptGfnCount, p->exitTotal - lastExitTotal);
            lastExitTotal = p->exitTotal;
        }
        _aligned_free(p);

        cam = CameraPosition();

        int players = 0;
        std::vector<EspEntity> fresh;

        auto result = npc_entities::for_each_entity(g_gameBase, ResolveHandle,
            [&](const npc_entities::entity_entry& rEntity) {
                bool isPlayer = s_clsBasePlayer && rEntity.runtime_class == s_clsBasePlayer;
                bool isNpc = !isPlayer && rEntity.type
                    && rEntity.type->group != npc_entities::family::none;
                if (!isPlayer && !isNpc) return;
                if (!isPlayer) return; // skip NPCs for now (clutter)

                Vec3 pos = EntityPosition(rEntity.entity);
                if (!pos.x && !pos.y && !pos.z) return;
                float dx = pos.x - cam.x, dz = pos.z - cam.z;
                float dist = sqrtf(dx * dx + dz * dz);
                if (dist > 400.0f) return;

                EspEntity e = {};
                e.addr = rEntity.entity;
                e.x = pos.x; e.y = pos.y; e.z = pos.z;
                e.dist = dist;
                auto name = ReadIl2String(g_driver->read<std::uintptr_t>(
                    rEntity.entity + base_player::_displayName));
                strncpy(e.name, name.c_str(), sizeof(e.name) - 1);
                e.hp = g_driver->read<float>(rEntity.entity + base_combat_entity::_health);
                e.isPlayer = true;

                // head position for aimbot targeting
                Vec3 head = HeadPosition(rEntity.entity);
                e.headX = head.x; e.headY = head.y; e.headZ = head.z;

                // skeleton chain capture (live-probed bone indices from the SDK)
                {
                    const auto uBones = g_driver->read<std::uintptr_t>(
                        g_driver->read<std::uintptr_t>(rEntity.entity + base_entity::model)
                        + model::boneTransforms);
                    if (uBones) {
                        e.bones[BONE_PELVIS] = BonePosition(uBones, model::pelvis_bone_idx);
                        e.bones[BONE_SPINE2] = BonePosition(uBones, model::spine2_bone_idx);
                        e.bones[BONE_SPINE4] = BonePosition(uBones, model::spine4_bone_idx);
                        e.bones[BONE_NECK]    = BonePosition(uBones, model::neck_bone_idx);
                        e.bones[BONE_HEAD]    = { head.x, head.y, head.z };
                        e.bones[BONE_LCLAV]   = BonePosition(uBones, model::l_clavicle_bone_idx);
                        e.bones[BONE_LUPARM]  = BonePosition(uBones, model::l_upperarm_bone_idx);
                        e.bones[BONE_LFORE]   = BonePosition(uBones, model::l_forearm_bone_idx);
                        e.bones[BONE_LHAND]   = BonePosition(uBones, model::l_hand_bone_idx);
                        e.bones[BONE_RCLAV]   = BonePosition(uBones, model::r_clavicle_bone_idx);
                        e.bones[BONE_RUPARM]  = BonePosition(uBones, model::r_upperarm_bone_idx);
                        e.bones[BONE_RFORE]   = BonePosition(uBones, model::r_forearm_bone_idx);
                        e.bones[BONE_RHAND]   = BonePosition(uBones, model::r_hand_bone_idx);
                        e.bones[BONE_LHIP]    = BonePosition(uBones, model::l_hip_bone_idx);
                        e.bones[BONE_LKNEE]   = BonePosition(uBones, model::l_knee_bone_idx);
                        e.bones[BONE_LFOOT]   = BonePosition(uBones, model::l_foot_bone_idx);
                        e.bones[BONE_RHIP]    = BonePosition(uBones, model::r_hip_bone_idx);
                        e.bones[BONE_RKNEE]   = BonePosition(uBones, model::r_knee_bone_idx);
                        e.bones[BONE_RFOOT]   = BonePosition(uBones, model::r_foot_bone_idx);
                    }
                }

                players++;
                fresh.push_back(e);
            });

        AcquireSRWLockExclusive(&g_entityLock);
        g_entities = fresh;
        ReleaseSRWLockExclusive(&g_entityLock);

        printf("scan: %s  players=%d\n",
            result.status == npc_entities::scan_status::complete ? "ok" : "chg",
            players);
        Sleep(120);   // faster refresh: less stale aim + snappier ESP
    }
}

// ---- projection ----
static bool WorldToScreen(const float m[16], const Vec3& v, int W, int H, float& sx, float& sy) {
    const float cw = m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15];
    if (cw < 0.1f)
        return false;
    const float cx = m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12];
    const float cy = m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13];
    sx = (cx / cw * 0.5f + 0.5f) * W;
    sy = (0.5f - cy / cw * 0.5f) * H;
    return true;
}

// ---- aimbot ----
static void AimbotTick(const float view[16], int W, int H) {
    if (!g_settings.aimbot)
        return;
    if (!(GetAsyncKeyState(g_settings.aimKey) & 0x8000))
        return;

    std::vector<EspEntity> snap;
    AcquireSRWLockShared(&g_entityLock);
    snap = g_entities;
    ReleaseSRWLockShared(&g_entityLock);

    // find best target: closest to crosshair
    float bestDist = 1e9f;
    float bestSx = 0, bestSy = 0;
    std::uintptr_t bestAddr = 0;
    float bestHeadX = 0, bestHeadY = 0, bestHeadZ = 0;
    float bestX = 0, bestY = 0, bestZ = 0;
    float fovRadiusPx = g_settings.aimFov / 90.0f * (float)H; // approximate: fov degrees -> pixels

    for (const auto& e : snap) {
        float sx, sy;
        // aim at head or chest based on setting
        Vec3 target = g_settings.targetBone == 1
            ? Vec3{ e.headX, e.headY, e.headZ }
            : Vec3{ e.bones[BONE_SPINE4].x, e.bones[BONE_SPINE4].y, e.bones[BONE_SPINE4].z };
        if (g_settings.targetBone == 0 && !target.x && !target.y && !target.z)
            target = { e.x, e.y + 1.1f, e.z }; // spine4 unavailable: feet + 1.1m
        if (!WorldToScreen(view, target, W, H, sx, sy))
            continue;

        // distance from crosshair (screen center)
        float dx = sx - W * 0.5f;
        float dy = sy - H * 0.5f;
        float screenDist = sqrtf(dx * dx + dy * dy);

        if (screenDist < fovRadiusPx && screenDist < bestDist) {
            bestDist = screenDist;
            bestSx = sx;
            bestSy = sy;
            bestAddr = e.addr;
            bestHeadX = e.headX; bestHeadY = e.headY; bestHeadZ = e.headZ;
            bestX = e.x; bestY = e.y; bestZ = e.z;
        }
    }

    if (bestDist < 1e9f) {
        // LIVE re-read: the snapshot is up to a scan-interval old - for a
        // moving target that means aim lag. Re-read the selected target's
        // bone positions right now (a handful of reads, not a full scan).
        Vec3 target = g_settings.targetBone == 1
            ? Vec3{ bestHeadX, bestHeadY, bestHeadZ }
            : Vec3{ bestX, bestY + 1.1f, bestZ };
        if (bestAddr) {
            Vec3 live = HeadPosition(bestAddr);
            if (g_settings.targetBone == 1 && (live.x || live.y || live.z)) {
                target = live;
            }
            else if (g_settings.targetBone == 0) {
                // chest = spine4 bone
                const auto uModel = g_driver->read<std::uintptr_t>(bestAddr + rust_sdk::base_entity::model);
                if (uModel) {
                    const auto uBones = g_driver->read<std::uintptr_t>(uModel + rust_sdk::model::boneTransforms);
                    if (uBones) {
                        Vec3 chest = BonePosition(uBones, rust_sdk::model::spine4_bone_idx);
                        if (chest.x || chest.y || chest.z)
                            target = chest;
                    }
                }
            }
        }

        float sx, sy;
        if (WorldToScreen(view, target, W, H, sx, sy)) {
            // move mouse toward target with smoothing
            float dx = sx - W * 0.5f;
            float dy = sy - H * 0.5f;
            dx /= g_settings.aimSmoothing;
            dy /= g_settings.aimSmoothing;

            // deadzone: don't jitter when very close
            if (fabsf(dx) < 0.5f) dx = 0;
            if (fabsf(dy) < 0.5f) dy = 0;
            if (dx == 0 && dy == 0) return;

            INPUT input = {};
            input.type = INPUT_MOUSE;
            input.mi.dx = (LONG)dx;
            input.mi.dy = (LONG)dy;
            input.mi.dwFlags = MOUSEEVENTF_MOVE;
            SendInput(1, &input, sizeof(INPUT));
        }
        // fresh projection failed (target moved behind camera): skip this
        // frame entirely rather than aiming at a stale screen position
    }
}

// ---- overlay ----
static LRESULT CALLBACK OverlayWndProc(HWND h, UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
    case WM_DESTROY: PostQuitMessage(0); return 0;
    case WM_PAINT: ValidateRect(h, nullptr); return 0;
    }
    return DefWindowProcA(h, msg, w, l);
}

static void DrawMenu(HDC mem, HFONT font, HFONT fontSel) {
    const int menuX = 30, menuY = 60;
    const int menuW = 240, menuH = g_menuCount * 22 + 70;

    // background
    RECT bg = { menuX, menuY, menuX + menuW, menuY + menuH };
    HBRUSH bgBrush = CreateSolidBrush(RGB(20, 20, 20));
    FillRect(mem, &bg, bgBrush);
    DeleteObject(bgBrush);
    FrameRect(mem, &bg, (HBRUSH)GetStockObject(GRAY_BRUSH));

    SetBkMode(mem, TRANSPARENT);
    SelectObject(mem, font);
    SetTextColor(mem, RGB(200, 200, 200));
    TextOutA(mem, menuX + 10, menuY + 8, "cheat menu", 10);

    const char* items[] = {
        "box esp", "name tags", "distance", "skeleton", "aimbot",
        "show fov", "aim fov", "smoothing", "target bone", "aim key"
    };
    char val[32];

    for (int i = 0; i < g_menuCount; i++) {
        int y = menuY + 30 + i * 22;
        bool sel = (i == g_menuIndex);

        SelectObject(mem, sel ? fontSel : font);
        SetTextColor(mem, sel ? RGB(255, 255, 0) : RGB(180, 180, 180));

        // value
        const char* valStr = "";
        switch (i) {
        case 0: valStr = g_settings.boxEsp ? "[on]" : "[off]"; break;
        case 1: valStr = g_settings.nameTags ? "[on]" : "[off]"; break;
        case 2: valStr = g_settings.distanceTags ? "[on]" : "[off]"; break;
        case 3: valStr = g_settings.skeletonEsp ? "[on]" : "[off]"; break;
        case 4: valStr = g_settings.aimbot ? "[on]" : "[off]"; break;
        case 5: valStr = g_settings.showFov ? "[on]" : "[off]"; break;
        case 6: sprintf_s(val, "%.1f", g_settings.aimFov); valStr = val; break;
        case 7: sprintf_s(val, "%.1f", g_settings.aimSmoothing); valStr = val; break;
        case 8: valStr = g_settings.targetBone == 0 ? "chest" : "head"; break;
        case 9: sprintf_s(val, "0x%02X", g_settings.aimKey); valStr = val; break;
        }

        char line[80];
        sprintf_s(line, "%s %s %s", sel ? ">" : " ", items[i], valStr);
        TextOutA(mem, menuX + 8, y, line, (int)strlen(line));
    }

    // footer
    SetTextColor(mem, RGB(120, 120, 120));
    TextOutA(mem, menuX + 10, menuY + menuH - 18,
        "ins=close up/dn=sel l/r=chg", 26);
}

static void OverlayLoop() {
    const int W = GetSystemMetrics(SM_CXSCREEN);
    const int H = GetSystemMetrics(SM_CYSCREEN);

    // fingerprint hygiene (research 4.1): randomized class name and
    // title per launch - EAC's string dictionary targets known tool
    // names; ours is never the same twice
    srand(GetTickCount());
    static char className[24];
    sprintf_s(className, "DWM%d%04X", GetCurrentProcessId() & 0xFFFF, rand() & 0xFFFF);
    static char windowTitle[24];
    sprintf_s(windowTitle, "%d", GetCurrentProcessId());

    WNDCLASSA wc = {};
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = GetModuleHandleA(nullptr);
    wc.lpszClassName = className;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
        className, windowTitle, WS_POPUP | WS_VISIBLE,
        0, 0, W, H, nullptr, nullptr, wc.hInstance, nullptr);
    SetLayeredWindowAttributes(hwnd, RGB(255, 0, 255), 0, LWA_COLORKEY);
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);

    HDC hdc = GetDC(hwnd);
    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, W, H);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);
    HBRUSH bg = CreateSolidBrush(RGB(255, 0, 255));
    HFONT font = CreateFontA(15, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET,
        0, 0, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_MODERN, "Consolas");
    HFONT fontSmall = CreateFontA(13, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
        0, 0, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_MODERN, "Consolas");
    HPEN penPlayer = CreatePen(PS_SOLID, 2, RGB(0, 255, 0));
    HPEN penSkeleton = CreatePen(PS_SOLID, 1, RGB(255, 50, 50));
    HPEN penFov = CreatePen(PS_SOLID, 1, RGB(255, 255, 0));

    float view[16] = {};
    Vec3 cam = {};
    int frame = 0;

    for (;;) {
        // TOPMOST refresh ~every 2s: doing it every frame forces DWM
        // recomposition and was a measurable system-wide drag
        if ((frame++ % 120) == 0)
            SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);

        // input: menu toggle and navigation
        if (GetAsyncKeyState(VK_INSERT) & 1)
            g_showMenu = !g_showMenu;

        if (g_showMenu) {
            if (GetAsyncKeyState(VK_UP) & 1)
                g_menuIndex = (g_menuIndex - 1 + g_menuCount) % g_menuCount;
            if (GetAsyncKeyState(VK_DOWN) & 1)
                g_menuIndex = (g_menuIndex + 1) % g_menuCount;

            bool left = GetAsyncKeyState(VK_LEFT) & 1;
            bool right = GetAsyncKeyState(VK_RIGHT) & 1;
            if (left || right) {
                int dir = right ? 1 : -1;
                switch (g_menuIndex) {
                case 0: g_settings.boxEsp ^= 1; break;
                case 1: g_settings.nameTags ^= 1; break;
                case 2: g_settings.distanceTags ^= 1; break;
                case 3: g_settings.skeletonEsp ^= 1; break;
                case 4: g_settings.aimbot ^= 1; break;
                case 5: g_settings.showFov ^= 1; break;
                case 6: g_settings.aimFov = max(1.0f, g_settings.aimFov + dir * 0.5f); break;
                case 7: g_settings.aimSmoothing = max(1.0f, g_settings.aimSmoothing + dir * 0.5f); break;
                case 8: g_settings.targetBone ^= 1; break;
                }
            }
        }

        // draw
        RECT rc = { 0, 0, W, H };
        FillRect(mem, &rc, bg);

        bool haveMatrix = g_gameBase && g_driver && GetViewMatrix(view, cam);
        std::vector<EspEntity> snap;
        AcquireSRWLockShared(&g_entityLock);
        snap = g_entities;
        ReleaseSRWLockShared(&g_entityLock);

        // draw FOV circle
        if (g_settings.showFov && g_settings.aimbot && haveMatrix) {
            float fovR = g_settings.aimFov / 90.0f * (float)H;
            SelectObject(mem, penFov);
            SelectObject(mem, GetStockObject(NULL_BRUSH));
            Ellipse(mem, (int)(W / 2 - fovR), (int)(H / 2 - fovR),
                    (int)(W / 2 + fovR), (int)(H / 2 + fovR));
        }

        if (haveMatrix) {
            SelectObject(mem, fontSmall);
            for (const auto& e : snap) {
                // project feet and head
                float feetSx, feetSy, headSx, headSy;
                if (!WorldToScreen(view, { e.x, e.y, e.z }, W, H, feetSx, feetSy))
                    continue;
                if (!WorldToScreen(view, { e.x, e.y + 1.8f, e.z }, W, H, headSx, headSy))
                    continue;
                if (feetSy <= headSy) // behind camera or inverted
                    continue;
                if (feetSx < -50 || feetSx > W + 50 || feetSy < -50 || feetSy > H + 50)
                    continue;

                const float boxH = feetSy - headSy;
                const float boxW = boxH * 0.42f;
                const int x1 = (int)(feetSx - boxW * 0.5f);
                const int x2 = (int)(feetSx + boxW * 0.5f);
                const int y1 = (int)headSy;
                const int y2 = (int)feetSy;

                // box esp
                if (g_settings.boxEsp) {
                    SelectObject(mem, penPlayer);
                    SelectObject(mem, GetStockObject(NULL_BRUSH));
                    Rectangle(mem, x1, y1, x2, y2);
                }

                // skeleton: real bone chain (live-probed indices, scan-time 3D)
                if (g_settings.skeletonEsp) {
                    SelectObject(mem, penSkeleton);
                    // helper to project a stored bone and draw a segment chain
                    auto bonePt = [&](int idx, float& sx, float& sy) -> bool {
                        const Vec3& v = e.bones[idx];
                        if (!v.x && !v.y && !v.z) return false;
                        return WorldToScreen(view, v, W, H, sx, sy);
                    };
                    auto chain = [&](const int* idx, int n) {
                        float px, py, cx, cy;
                        bool have = false;
                        for (int j = 0; j < n; j++) {
                            if (!bonePt(idx[j], cx, cy)) { have = false; continue; }
                            if (have) {
                                MoveToEx(mem, (int)px, (int)py, nullptr);
                                LineTo(mem, (int)cx, (int)cy);
                            }
                            px = cx; py = cy; have = true;
                        }
                    };
                    // spine: pelvis -> spine2 -> spine4 -> neck -> head
                    const int spine[] = { BONE_PELVIS, BONE_SPINE2, BONE_SPINE4, BONE_NECK, BONE_HEAD };
                    chain(spine, 5);
                    // left arm: neck -> clavicle -> upperarm -> forearm -> hand
                    const int larm[] = { BONE_NECK, BONE_LCLAV, BONE_LUPARM, BONE_LFORE, BONE_LHAND };
                    chain(larm, 5);
                    // right arm
                    const int rarm[] = { BONE_NECK, BONE_RCLAV, BONE_RUPARM, BONE_RFORE, BONE_RHAND };
                    chain(rarm, 5);
                    // left leg: pelvis -> hip -> knee -> foot
                    const int lleg[] = { BONE_PELVIS, BONE_LHIP, BONE_LKNEE, BONE_LFOOT };
                    chain(lleg, 4);
                    // right leg
                    const int rleg[] = { BONE_PELVIS, BONE_RHIP, BONE_RKNEE, BONE_RFOOT };
                    chain(rleg, 4);
                }

                // name + distance
                if (g_settings.nameTags || g_settings.distanceTags) {
                    SetTextColor(mem, RGB(0, 255, 80));
                    char line[80] = {};
                    if (g_settings.nameTags && g_settings.distanceTags)
                        sprintf_s(line, "%s %dm", e.name, (int)(e.dist + 0.5f));
                    else if (g_settings.nameTags)
                        sprintf_s(line, "%s", e.name);
                    else
                        sprintf_s(line, "%dm", (int)(e.dist + 0.5f));
                    TextOutA(mem, x1, y1 - 17, line, (int)strlen(line));
                }
            }
        }

        // aimbot (after rendering so it uses the same matrix)
        if (haveMatrix)
            AimbotTick(view, W, H);

        // draw menu on top
        if (g_showMenu)
            DrawMenu(mem, font, fontSmall);

        BitBlt(hdc, 0, 0, W, H, mem, 0, 0, SRCCOPY);

        // pump messages
        MSG msg;
        while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) return;
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
        Sleep(16); // 60fps: full-screen GDI blits at 120fps eat a core through DWM
    }
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    Log("[*] service started");

    if (!AttachAndMap())
        return 1;

    if (!WaitForGame()) {
        Log("[-] game not found");
        return 1;
    }

    std::thread scanThread(ScanLoop);
    scanThread.detach();
    OverlayLoop();
    return 0;
}
