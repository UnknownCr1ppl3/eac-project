#include "OpScan.h"
#include "ImportAudit.h"

#include <cinttypes>
#include <algorithm>
#include <cstdio>
#include <fstream>

namespace dl
{
    namespace
    {
        // ==================================================================
        // Bounded x64 decoder, "accuracy over coverage": supports exactly the
        // opcode families WDM-style MSVC code emits in this image's windows
        // (prologues, cmp/je dispatch chains, movzx/movsxd, rip-relative
        // call/jmp, group5 push). Unknown opcode => len 0 and the WINDOW
        // stops loudly; nothing ever guesses. Every fetch bounds-checked.
        // ==================================================================
        const char* kW[4] = { "byte", "word", "dword", "qword" };

        std::string RegN(int idx, int width, uint8_t rex)
        {
            static const char* R64[8] = { "rax","rcx","rdx","rbx","rsp","rbp","rsi","rdi" };
            static const char* R32[8] = { "eax","ecx","edx","ebx","esp","ebp","esi","edi" };
            static const char* R16[8] = { "ax","cx","dx","bx","sp","bp","si","di" };
            static const char* R8L[8] = { "al","cl","dl","bl","ah","ch","dh","bh" };
            static const char* R8R[8] = { "al","cl","dl","bl","spl","bpl","sil","dil" };
            static char buf[16];

            if (idx < 8)
            {
                if (width == 3) return R64[idx];
                if (width == 2) return R32[idx];
                if (width == 1) return R16[idx];
                return rex ? R8R[idx & 7] : R8L[idx & 7];
            }
            std::snprintf(buf, sizeof(buf), "r%d", (idx & 7) + 8);
            std::string n = buf;
            if (width == 0) return n + "b";
            if (width == 1) return n + "w";
            return n;
        }

        std::string HexImm(uint64_t v, uint32_t digits)
        {
            char b[24];
            std::snprintf(b, sizeof(b), "0x%0*llX", int(digits), (unsigned long long)v);
            return b;
        }

        // hex digits without the 0x prefix (composing disp formatters).
        std::string HexNP(uint64_t v, uint32_t digits)
        {
            char b[24];
            std::snprintf(b, sizeof(b), "%0*llX", int(digits), (unsigned long long)v);
            return b;
        }

        uint32_t Im32(const uint8_t* p, size_t sz, size_t i)
        {
            if (i + 4 > sz)
                return 0;
            return uint32_t(p[i]) | (uint32_t(p[i + 1]) << 8) |
                   (uint32_t(p[i + 2]) << 16) | (uint32_t(p[i + 3]) << 24);
        }

        uint64_t Im64(const uint8_t* p, size_t sz, size_t i)
        {
            if (i + 8 > sz)
                return 0;
            uint64_t v = 0;
            for (int k = 7; k >= 0; --k)
                v = (v << 8) | uint64_t(p[i + k]);
            return v;
        }

        struct Mrm
        {
            uint8_t mod = 0, reg = 0, rmIdx = 0;
            uint8_t sib = 0;
            bool    hasSib = false;
            uint8_t dispBytes = 0;
            int64_t disp = 0;
            bool    ripRel = false;
            uint8_t span = 0;      // bytes consumed after the opcode byte(s)
            std::string rm;        // "byte [rip+0x22AA]" | "rax"
        };

        // modrm(+sib+disp) span parser; wRm: rm-operand width class.
        Mrm Take(const uint8_t* p, size_t sz, size_t at, uint8_t rex, int wRm, bool& ok)
        {
            Mrm m;
            if (at >= sz) { ok = false; return m; }
            const uint8_t b = p[at];
            m.mod = uint8_t((b >> 6) & 3);
            m.reg = uint8_t(((b >> 3) & 7) | ((rex & 4) ? 8 : 0));
            m.rmIdx = uint8_t((b & 7) | ((rex & 1) ? 8 : 0));
            size_t k = 1;

            if (m.mod == 0 && (b & 7) == 5)
            {
                if (at + 5 > sz) { ok = false; return m; }
                m.disp = int32_t(Im32(p, sz, at + 1));
                m.dispBytes = 4;
                m.ripRel = true;
                m.span = 5;
                m.rm = std::string(kW[wRm]) + " [rip";
                char bb[16];
                if (m.disp >= 0)
                    std::snprintf(bb, sizeof(bb), "+0x%X", uint32_t(m.disp));
                else
                    std::snprintf(bb, sizeof(bb), "-0x%X", uint32_t(-m.disp));
                m.rm += bb;
                m.rm += "]";
                return m;
            }

            std::string addr;
            if (m.mod != 3 && (b & 7) == 4)
            {
                if (at + 1 >= sz) { ok = false; return m; }
                m.sib = p[at + 1];
                m.hasSib = true;
                ++k;
                const uint8_t baseIdx = uint8_t((m.sib & 7) | ((rex & 1) ? 8 : 0));
                const uint8_t idxIdx = uint8_t(((m.sib >> 3) & 7) | ((rex & 2) ? 8 : 0));
                const uint8_t scale = uint8_t(1u << ((m.sib >> 6) & 3));
                if (!(((m.sib & 7) == 5) && m.mod == 0))
                    addr = RegN(baseIdx, 3, rex);
                if (idxIdx != 4)
                {
                    if (scale != 1)
                    {
                        char ss[8];
                        std::snprintf(ss, sizeof(ss), "*%u", scale);
                        addr += "+" + RegN(idxIdx, 3, rex) + ss;
                    }
                    else
                        addr += "+" + RegN(idxIdx, 3, rex);
                }
            }
            else if (m.mod == 3)
            {
                m.rm = RegN(m.rmIdx, wRm, rex);
                m.span = 1;
                return m;
            }
            else
                addr = RegN(m.rmIdx, 3, rex);

            // displacement (mod 1/2, or SIB base 5 + mod 0)
            if (m.mod == 1)
            {
                if (at + k >= sz) { ok = false; return m; }
                const int8_t d = int8_t(p[at + k]);
                m.disp = d;
                m.dispBytes = 1;
                ++k;
            }
            else if (m.mod == 2 ||
                     (m.hasSib && (m.sib & 7) == 5 && m.mod == 0))
            {
                if (at + k + 4 > sz) { ok = false; return m; }
                m.disp = int32_t(Im32(p, sz, at + k));
                m.dispBytes = 4;
                k += 4;
            }

            m.rm = std::string(kW[wRm]) + " [" + addr;
            if (m.dispBytes == 1)
                m.rm += (m.disp >= 0) ? "+0x" + HexNP(m.disp, 2)
                     : "-0x" + HexNP(-m.disp, 2);
            else if (m.dispBytes == 4)
                m.rm += "+0x" + HexNP(m.disp, 8);
            m.rm += "]";
            m.span = uint8_t(k);
            return m;
        }

        struct Dec
        {
            uint32_t len = 0;           // 0 => unsupported
            std::string mnem;
            bool     isCall = false;
            bool     isJmp = false;
            bool     relForm = false;   // target = next-instr RVA + rel
            int64_t  rel = 0;
            bool     ffCallRip = false;
            bool     ffJmpRip = false;
            int32_t  ripDisp = 0;
        };

        // shared condition-code suffix table, minus the leading "j"/"cmov"/"set".
        const char* kCc[16] = { "o","no","b","ae","e","ne","be","a",
                                "s","ns","p","np","l","ge","le","g" };

        // shift-group /N names (reg field of the modrm).
        const char* kShift[8] = { "??0", "??1", "??2", "??3", "shl", "shr", "sal", "sar" };

        // The mnemonic-lite decode. Prefix handling consumes the standard
        // set; the switch covers the bounded family only.
        Dec DecodeAt(const uint8_t* p, size_t sz, size_t i)
        {
            Dec d;
            int w = 2;                  // 0=8 1=16 2=32 3=64
            uint8_t rex = 0;
            size_t j = 0;

            for (;;)
            {
                if (i + j >= sz)
                    return d;
                const uint8_t c = p[i + j];
                if (c == 0x66)
                {
                    w = (w == 3) ? 2 : 1;
                    ++j;
                    continue;
                }
                if (c == 0x67 || c == 0xF2 || c == 0xF3 || c == 0x2E ||
                    c == 0x3E || c == 0x26 || c == 0x36 || c == 0x64 || c == 0x65)
                {
                    ++j;
                    continue;
                }
                if (c == 0xF0)               // LOCK: decode-only images may
                {                             // consume it and decode the instr
                    ++j;
                    continue;                 // (semantics unaffected for audit)
                }
                if (c >= 0x40 && c <= 0x4F)
                {
                    rex = c;
                    if (c & 8) w = 3;
                    ++j;
                    continue;
                }
                break;
            }
            if (i + j >= sz)
                return d;
            const uint8_t op = p[i + j];
            ++j;

            bool ok = true;

            switch (op)
            {
            case 0x0F:
            {
                if (i + j >= sz)
                    return d;
                const uint8_t o2 = p[i + j];
                ++j;
                if (o2 >= 0x80 && o2 <= 0x8F)
                {
                    if (i + j + 4 > sz)
                        return d;
                    d.rel = int32_t(Im32(p, sz, i + j));
                    j += 4;
                    d.mnem = std::string("j") + kCc[o2 & 15];
                    d.relForm = true;
                    d.isJmp = true;
                    break;
                }
                if (o2 >= 0x40 && o2 <= 0x4F)
                {
                    // cmovcc — same condition codes as jcc.
                    Mrm m = Take(p, sz, i + j, rex, w, ok);
                    if (!ok) return d;
                    j += m.span;
                    d.mnem = std::string("cmov") + kCc[o2 & 15] + " " +
                             RegN(m.reg, (w == 3) ? 3 : 2, rex) + ", " + m.rm;
                    break;
                }
                if (o2 >= 0x90 && o2 <= 0x9F)
                {
                    // setcc rm8 — register destination only (mod != 3 stops).
                    Mrm m = Take(p, sz, i + j, rex, 0, ok);
                    if (!ok) return d;
                    j += m.span;
                    if (m.mod != 3)
                        return d;
                    d.mnem = std::string("set") + kCc[o2 & 15] + " " + m.rm;
                    break;
                }
                switch (o2)
                {
                case 0x1F:
                {
                    Mrm m = Take(p, sz, i + j, rex, 2, ok);
                    if (!ok) return d;
                    j += m.span;
                    d.mnem = "nop " + m.rm;
                    break;
                }
                case 0x05: d.mnem = "syscall"; break;
                case 0x0B: d.mnem = "ud2"; break;
                case 0xB6: case 0xB7:
                {
                    Mrm m = Take(p, sz, i + j, rex, (o2 == 0xB6) ? 0 : 1, ok);
                    if (!ok) return d;
                    j += m.span;
                    d.mnem = "movzx " +
                             RegN(m.reg, (w == 3) ? 3 : 2, rex) + ", " + m.rm;
                    break;
                }
                case 0xBE: case 0xBF:
                {
                    Mrm m = Take(p, sz, i + j, rex, (o2 == 0xBE) ? 0 : 1, ok);
                    if (!ok) return d;
                    j += m.span;
                    d.mnem = "movsx " +
                             RegN(m.reg, (w == 3) ? 3 : 2, rex) + ", " + m.rm;
                    break;
                }
                default:
                    return d;
                }
                break;
            }
            case 0xE8:
            {
                if (i + j + 4 > sz)
                    return d;
                d.rel = int32_t(Im32(p, sz, i + j));
                j += 4;
                d.isCall = true;
                d.relForm = true;
                d.mnem = "call";
                break;
            }
            case 0xE9:
            {
                if (i + j + 4 > sz)
                    return d;
                d.rel = int32_t(Im32(p, sz, i + j));
                j += 4;
                d.isJmp = true;
                d.relForm = true;
                d.mnem = "jmp";
                break;
            }
            case 0xEB:
            {
                if (i + j >= sz)
                    return d;
                d.rel = int8_t(p[i + j]);
                ++j;
                d.isJmp = true;
                d.relForm = true;
                d.mnem = "jmp";
                break;
            }
            case 0xC2:
            {
                if (i + j + 2 > sz)
                    return d;
                j += 2;
                d.mnem = "ret n";
                break;
            }
            case 0xC3: d.mnem = "ret"; break;
            case 0xC9: d.mnem = "leave"; break;
            case 0xCC: d.mnem = "int3"; break;
            case 0x90: d.mnem = "nop"; break;
            case 0x98: d.mnem = "cwde"; break;
            case 0x99: d.mnem = "cdq"; break;
            case 0xA8:
            {
                if (i + j >= sz)
                    return d;
                d.mnem = "test al, " + HexImm(p[i + j], 2);
                ++j;
                break;
            }
            case 0xA9:
            {
                const uint32_t n = (w == 1) ? 2 : 4;
                if (i + j + n > sz)
                    return d;
                d.mnem = "test " + RegN(0, w == 1 ? 1 : 2, rex) + ", " +
                         HexImm(Im32(p, sz, i + j) & ((n == 2) ? 0xFFFFu : 0xFFFFFFFFu), (n == 2) ? 4 : 8);
                j += n;
                break;
            }
            }
            if (!d.mnem.empty())
            {
                d.len = uint32_t(j);
                return d;
            }

            switch (op)
            {
            case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75:
            case 0x76: case 0x77: case 0x78: case 0x79:
            case 0x7A: case 0x7B: case 0x7C: case 0x7D: case 0x7E: case 0x7F:
            {
                if (i + j >= sz)
                    return d;
                d.rel = int8_t(p[i + j]);
                ++j;
                d.isJmp = true;
                d.relForm = true;
                d.mnem = std::string("j") +
                         kCc[(op < 0x78) ? (op - 0x70) : 8 + (op - 0x78)];
                break;
            }
            case 0x50: case 0x51: case 0x52: case 0x53:
            case 0x54: case 0x55: case 0x56: case 0x57:
                d.mnem = "push " + RegN((op - 0x50) | ((rex & 1) ? 8 : 0), 3, rex);
                break;
            case 0x58: case 0x59: case 0x5A: case 0x5B:
            case 0x5C: case 0x5D: case 0x5E: case 0x5F:
                d.mnem = "pop " + RegN((op - 0x58) | ((rex & 1) ? 8 : 0), 3, rex);
                break;
            case 0xB8: case 0xB9: case 0xBA: case 0xBB:
            case 0xBC: case 0xBD: case 0xBE: case 0xBF:
            {
                // mov r, imm: W=0 -> r32 (zero-extends, imm32), W=1 ->
                // movabs r64 (imm64), 66 -> r16 (imm16).
                const int idx = (op - 0xB8) | ((rex & 1) ? 8 : 0);
                const uint32_t n = (w == 3) ? 8 : ((w == 1) ? 2 : 4);
                if (i + j + n > sz)
                    return d;
                const uint64_t v = (n == 8) ? Im64(p, sz, i + j)
                                 : uint64_t(Im32(p, sz, i + j)) &
                                   ((n == 4) ? 0xFFFFFFFFull : 0xFFFFull);
                int width = (w == 3) ? 3 : (w == 0) ? 2 : w;
                d.mnem = std::string((w == 3) ? "movabs " : "mov ") +
                         RegN(idx, width, rex) + ", " +
                         HexImm(v, (n == 8) ? 16 : (n == 4) ? 8 : 4);
                j += n;
                break;
            }
            case 0x80: case 0x81: case 0x83:
            {
                Mrm m = Take(p, sz, i + j, rex, (op == 0x80) ? 0 : w, ok);
                if (!ok) return d;
                j += m.span;
                static const char* ALU[8] = { "add","or","adc","sbb","and","sub","xor","cmp" };
                if (op == 0x81)
                {
                    const uint32_t n = (w == 1) ? 2 : 4;
                    if (i + j + n > sz) return d;
                    d.mnem = std::string(ALU[m.reg]) + " " + m.rm + ", " +
                             HexImm(Im32(p, sz, i + j) & ((n == 2) ? 0xFFFFu : 0xFFFFFFFFu), (n == 2) ? 4 : 8);
                    j += n;
                }
                else
                {
                    if (i + j >= sz) return d;
                    d.mnem = std::string(ALU[m.reg]) + " " + m.rm + ", " +
                             HexImm(p[i + j], 2);
                    ++j;
                }
                break;
            }
            case 0x84: case 0x85:
            {
                Mrm m = Take(p, sz, i + j, rex, (op == 0x84) ? 0 : w, ok);
                if (!ok) return d;
                j += m.span;
                d.mnem = "test " + m.rm + ", " + RegN(m.reg, (op == 0x84) ? 0 : w, rex);
                break;
            }
            case 0x88: case 0x89: case 0x8A: case 0x8B:
            {
                const int ww = (op == 0x88 || op == 0x8A) ? 0 : w;
                Mrm m = Take(p, sz, i + j, rex, ww, ok);
                if (!ok) return d;
                j += m.span;
                const bool rmFirst = (op == 0x88 || op == 0x89);
                d.mnem = rmFirst ? "mov " + m.rm + ", " + RegN(m.reg, ww, rex)
                                 : "mov " + RegN(m.reg, ww, rex) + ", " + m.rm;
                break;
            }
            case 0x8D:
            {
                Mrm m = Take(p, sz, i + j, rex, w, ok);
                if (!ok) return d;
                j += m.span;
                d.mnem = "lea " + RegN(m.reg, w, rex) + ", " + m.rm;
                break;
            }
            case 0x63: // movsxd (requires REX.W on x64)
            {
                if (!(rex & 8))
                    return d;
                Mrm m = Take(p, sz, i + j, rex, 2, ok);
                if (!ok) return d;
                j += m.span;
                d.mnem = "movsxd " + RegN(m.reg, 3, rex) + ", " + m.rm;
                break;
            }
            case 0x69: case 0x6B: // imul r, r/m, imm32|8
            {
                Mrm m = Take(p, sz, i + j, rex, w, ok);
                if (!ok) return d;
                j += m.span;
                const uint32_t n = (op == 0x69) ? 4u : 1u;
                if (i + j + n > sz)
                    return d;
                const uint64_t v = (n == 1) ? uint64_t(p[i + j]) : uint64_t(Im32(p, sz, i + j));
                j += n;
                d.mnem = "imul " + RegN(m.reg, w, rex) + ", " + m.rm + ", " +
                         HexImm(v, (n == 1) ? 2 : 8);
                break;
            }
            case 0xC6:
            {
                Mrm m = Take(p, sz, i + j, rex, 0, ok);
                if (!ok) return d;
                j += m.span;
                if (i + j >= sz) return d;
                d.mnem = "mov " + m.rm + ", " + HexImm(p[i + j], 2);
                ++j;
                break;
            }
            case 0xC7:
            {
                Mrm m = Take(p, sz, i + j, rex, w, ok);
                if (!ok) return d;
                j += m.span;
                const uint32_t n = (w == 1) ? 2 : 4;
                if (i + j + n > sz) return d;
                d.mnem = "mov " + m.rm + ", " +
                         HexImm(Im32(p, sz, i + j) & ((n == 2) ? 0xFFFFu : 0xFFFFFFFFu), (n == 2) ? 4 : 8);
                j += n;
                break;
            }
            case 0xC0: case 0xC1:
            {
                Mrm m = Take(p, sz, i + j, rex, (op == 0xC0) ? 0 : w, ok);
                if (!ok) return d;
                j += m.span;
                if (i + j >= sz) return d;
                d.mnem = std::string(kShift[m.reg & 7]) + " " + m.rm + ", " +
                         HexImm(p[i + j], 2);
                ++j;
                break;
            }
            case 0xD0: case 0xD1:
            {
                Mrm m = Take(p, sz, i + j, rex, (op == 0xD0) ? 0 : w, ok);
                if (!ok) return d;
                j += m.span;
                d.mnem = std::string(kShift[m.reg & 7]) + " " + m.rm + ", 1";
                break;
            }
            case 0xD2: case 0xD3:
            {
                Mrm m = Take(p, sz, i + j, rex, (op == 0xD2) ? 0 : w, ok);
                if (!ok) return d;
                j += m.span;
                d.mnem = std::string(kShift[m.reg & 7]) + " " + m.rm + ", cl";
                break;
            }
            case 0xF6: case 0xF7:
            {
                const int ww = (op == 0xF6) ? 0 : w;
                Mrm m = Take(p, sz, i + j, rex, ww, ok);
                if (!ok) return d;
                j += m.span;
                const uint8_t g = m.reg & 7;
                if (g == 0 || g == 1)
                {
                    const uint32_t n = (op == 0xF6) ? 1 : (ww == 1 ? 2 : 4);
                    if (i + j + n > sz) return d;
                    d.mnem = "test " + m.rm + ", " +
                             HexImm((n == 1) ? uint64_t(p[i + j]) : uint64_t(Im32(p, sz, i + j)), (n == 1) ? 2 : 8);
                    j += n;
                }
                else
                {
                    static const char* G3[8] = { "test","test","not","neg","mul","imul","div","idiv" };
                    d.mnem = std::string(G3[g]) + " " + m.rm;
                }
                break;
            }
            case 0xFE: case 0xFF:
            {
                Mrm m = Take(p, sz, i + j, rex, (op == 0xFE) ? 0 : w, ok);
                if (!ok) return d;
                j += m.span;
                const uint8_t g = m.reg & 7;
                if (op == 0xFF)
                {
                    if (g == 2)
                    {
                        d.isCall = true;
                        d.mnem = "call " + m.rm;
                        if (m.mod == 0 && m.ripRel)
                        {
                            d.ffCallRip = true;
                            d.ripDisp = int32_t(m.disp);
                        }
                    }
                    else if (g == 4 || g == 5)
                    {
                        d.isJmp = true;
                        d.mnem = "jmp " + m.rm;
                        if (m.mod == 0 && m.ripRel)
                        {
                            d.ffJmpRip = true;
                            d.ripDisp = int32_t(m.disp);
                        }
                    }
                    else if (g == 6)
                        d.mnem = "push " + m.rm;
                    else if (g == 0 || g == 1)
                        d.mnem = "inc " + m.rm;
                    else
                        d.mnem = "dec " + m.rm;
                }
                else
                    d.mnem = (g == 0) ? "inc " + m.rm : "dec " + m.rm;
                break;
            }
            default:
            {
                if (op <= 0x3D && (op & 7) <= 5)
                {
                    static const char* ALU[8] = { "add","or","adc","sbb","and","sub","xor","cmp" };
                    const uint8_t group = uint8_t((op >> 3) & 7);
                    const uint8_t lo = op & 7;
                    if (lo <= 3)
                    {
                        const int ww = (op & 1) ? w : 0;  // N-1 form is BYTE
                        Mrm m = Take(p, sz, i + j, rex, ww, ok);
                        if (!ok) return d;
                        j += m.span;
                        if (lo == 0 || lo == 1)
                            d.mnem = std::string(ALU[group]) + " " + m.rm + ", " +
                                     RegN(m.reg, ww, rex);
                        else
                            d.mnem = std::string(ALU[group]) + " " +
                                     RegN(m.reg, ww, rex) + ", " + m.rm;
                    }
                    else if (lo == 4)
                    {
                        if (i + j >= sz) return d;
                        d.mnem = std::string(ALU[group]) + " al, " + HexImm(p[i + j], 2);
                        ++j;
                    }
                    else
                    {
                        const uint32_t n = (w == 1) ? 2 : 4;
                        if (i + j + n > sz) return d;
                        d.mnem = std::string(ALU[group]) + " " +
                                 RegN(0, w == 1 ? 1 : 2, rex) + ", " +
                                 HexImm(Im32(p, sz, i + j) & ((n == 2) ? 0xFFFFu : 0xFFFFFFFFu), (n == 2) ? 4 : 8);
                        j += n;
                    }
                    break;
                }
                return d;
            }
            }

            d.len = uint32_t(j);
            return d;
        }

        // ==================================================================
        // PE layout reading (house reader rules) + the audit body.
        // ==================================================================
        struct SecRow
        {
            std::string name;
            uint32_t va = 0, vSize = 0, raw = 0, rSize = 0, chars = 0;
        };

        bool ReadRows(const uint8_t* p, size_t sz, std::vector<SecRow>& rws,
                      uint64_t& base, uint32_t& entry, std::string& err)
        {
            if (sz < 0x40 || p[0] != 'M' || p[1] != 'Z')
            {
                err = "no MZ header";
                return false;
            }
            const uint32_t pe = Im32(p, sz, 0x3C);
            if (pe + 6 + 2 > sz || p[pe] != 'P' || p[pe + 1] != 'E')
            {
                err = "bad lfanew/PE sig";
                return false;
            }
            const uint16_t n = uint16_t(p[pe + 6] | (uint16_t(p[pe + 7]) << 8));
            const uint32_t opt = pe + 24;
            if (opt + 240 > sz)
            {
                err = "optional header truncated";
                return false;
            }
            if (uint16_t(p[opt] | (uint16_t(p[opt + 1]) << 8)) != 0x20B)
            {
                err = "not PE32+";
                return false;
            }
            base = Im64(p, sz, opt + 24);
            entry = Im32(p, sz, opt + 16);
            const size_t sec0 = opt + 240;
            if (sec0 + 40ull * n > sz)
            {
                err = "section table truncated";
                return false;
            }
            for (uint32_t q = 0; q < n; ++q)
            {
                SecRow s;
                char nm[9] = {};
                for (int u = 0; u < 8; ++u)
                    nm[u] = char(p[sec0 + 40ull * q + u]);
                s.name = nm;
                s.vSize = Im32(p, sz, sec0 + 40ull * q + 8);
                s.va = Im32(p, sz, sec0 + 40ull * q + 12);
                s.rSize = Im32(p, sz, sec0 + 40ull * q + 16);
                s.raw = Im32(p, sz, sec0 + 40ull * q + 20);
                s.chars = Im32(p, sz, sec0 + 40ull * q + 36);
                rws.push_back(s);
            }
            return true;
        }

        bool RvaToRaw(const std::vector<SecRow>& rws, uint32_t rva, size_t& raw)
        {
            if (rva < 0x1000)
            {
                raw = size_t(rva);
                return true;
            }
            for (const SecRow& s : rws)
            {
                if (rva >= s.va && rva < s.va + s.vSize)
                {
                    if (s.rSize == 0)
                        return false;
                    raw = size_t(s.raw) + (size_t(rva) - s.va);
                    return true;
                }
            }
            return false;
        }

        void WalkWindow(OpScanResult& rep, const uint8_t* data, size_t sz,
                        const std::vector<SecRow>& rws,
                        uint32_t startRva, uint32_t cap, OpWindow& w)
        {
            w.startRva = startRva;
            w.byteCap = cap;
            size_t raw = 0;
            if (!RvaToRaw(rws, startRva, raw))
            {
                w.stoppedReason = "start RVA not in an on-disk span";
                return;
            }
            uint32_t curRva = startRva;
            uint32_t used = 0;
            while (used < cap)
            {
                const Dec d = DecodeAt(data, sz, raw);
                if (d.len == 0)
                {
                    w.stoppedReason = "unsupported/truncated opcode";
                    return;
                }
                if (used + d.len > cap)
                {
                    w.stoppedReason = "cap hit mid-instruction";
                    return;
                }

                OpLine l;
                l.rva = curRva;
                {
                    const uint32_t nb = (d.len > 15) ? 15 : d.len;
                    char hb[64];
                    size_t oi = 0;
                    for (uint32_t t = 0; t < nb; ++t)
                        oi += size_t(std::snprintf(hb + oi, sizeof(hb) - oi, "%02X ",
                                                   data[raw + t]));
                    if (oi)
                        hb[oi - 1] = '\0';
                    l.bytes = hb;
                    l.mnem = d.mnem;
                }

                OpCallSite c;
                if (d.relForm && (d.isCall || d.isJmp))
                {
                    const int64_t target = int64_t(curRva) + d.len + d.rel;
                    char tb[48];
                    std::snprintf(tb, sizeof(tb), " 0x%llX",
                                  (unsigned long long)target);
                    l.mnem += tb;
                    if (target >= 0 && uint64_t(target) < 0x100000000ull)
                    {
                        if (d.isJmp)
                            l.jccTarget = uint32_t(target); // deep-follow seed
                        c.siteRva = curRva;
                        c.targetRva = uint32_t(target);
                        size_t tr = 0;
                        if (d.isCall &&
                            RvaToRaw(rws, uint32_t(target), tr) &&
                            tr + 6 <= sz &&
                            data[tr] == 0xFF && data[tr + 1] == 0x25)
                        {
                            const uint32_t disp = Im32(data, sz, tr + 2);
                            const uint64_t slot =
                                uint64_t(target) + 6 + uint64_t(int64_t(int32_t(disp)));
                            auto it = rep.iatNames.find(uint32_t(slot));
                            if (it != rep.iatNames.end())
                            {
                                c.iatRva = uint32_t(slot);
                                c.iat = true;
                                c.name = it->second;
                                l.mnem += " -> " + c.name;
                            }
                        }
                    }
                }
                if (d.ffCallRip || d.ffJmpRip)
                {
                    const uint64_t slot = uint64_t(curRva) + uint64_t(d.len) +
                        uint64_t(uint32_t(d.ripDisp));
                    auto it = rep.iatNames.find(uint32_t(slot));
                    if (it != rep.iatNames.end())
                    {
                        c.siteRva = curRva;
                        c.iatRva = uint32_t(slot);
                        c.iat = true;
                        c.targetRva = uint32_t(slot);
                        c.name = it->second;
                        l.mnem += std::string(" -> ") + c.name;
                    }
                }
                if (c.siteRva || c.iat)
                    w.calls.push_back(c);

                w.lines.push_back(l);
                used += d.len;
                curRva += d.len;
                raw += d.len;
            }
            w.bytesDecoded = used;
            w.complete = true;
        }
    } // anonymous namespace

    OpScanResult OpScan::Run(const uint8_t* data, size_t size)
    {
        OpScanResult rep;
        std::vector<SecRow> rws;
        std::string err;
        if (!ReadRows(data, size, rws, rep.imageBase, rep.entryRva, err))
        {
            rep.ok = false;
            rep.firstError = err;
            return rep;
        }

        for (const SecRow& s : rws)
        {
            OpScanResult::Section r;
            r.name = s.name;
            r.rva = s.va;
            r.size = s.vSize;
            rep.allSections.push_back(r);
            if (s.chars & 0x20)
                rep.execSections.push_back(r);
        }

        const ImportAuditResult ia = ImportAudit::Run(data, size);
        if (ia.ok)
            for (const ImportItem& it : ia.items)
            {
                std::string nm = it.dll + "!" +
                    (it.byOrdinal ? std::string("<ordinal>") : it.function);
                rep.iatNames[it.thunkRva] = nm;
            }

        for (const SecRow& s : rws)
        {
            if (!(s.chars & 0x20) || s.vSize == 0 || s.raw == 0 || s.rSize == 0)
                continue;
            const size_t end = (size_t(s.raw) + s.rSize > size) ? size
                              : size_t(s.raw) + s.rSize;
            for (size_t i = s.raw + 2; i + 10 <= end; ++i)
            {
                if (data[i + 2] != 0x22 || data[i + 3] != 0x00)
                    continue;
                const uint8_t b1 = data[i - 1];
                const uint8_t b2 = data[i - 2];
                const bool eaxForm =
                    (b1 == 0x2D || b1 == 0x3D || b1 == 0x05 || b1 == 0xB8 ||
                     b1 == 0xB9 || b1 == 0xBA || b1 == 0xBB || b1 == 0xBF);
                const bool rexMov = (b2 == 0x41 && b1 >= 0xB8 && b1 <= 0xBF);
                const bool grpImm = (b2 == 0x81 && (b1 & 0xF8) == 0xF8);
                if (!eaxForm && !rexMov && !grpImm)
                    continue;

                IoctlCase ic;
                ic.code = Im32(data, size, i);
                ic.compareRva = uint32_t(s.va + (i - size_t(s.raw)));
                // instruction start: 1-byte opcodes sit at compareRva-1; the
                // 81-group and REX+reg forms leave 2 bytes before the imm.
                ic.instrRva = ic.compareRva -
                    ((rexMov || grpImm) ? 2 : 1);
                {
                    char hb[128];
                    size_t oi = 0;
                    const size_t from = i - 8;
                    for (size_t t = 0; from + t < i + 12 && oi + 3 < sizeof(hb); ++t)
                        oi += size_t(std::snprintf(hb + oi, sizeof(hb) - oi, "%02X ",
                                                   data[from + t]));
                    ic.rawContext = hb;
                }
                if (data[i + 4] == 0x0F && (data[i + 5] == 0x84 || data[i + 5] == 0x85))
                {
                    const int64_t rel = int32_t(Im32(data, size, i + 6));
                    const int64_t tr = int64_t(ic.compareRva) + 10 + rel;
                    ic.caseRva = (tr < 0) ? 0 : uint32_t(tr);
                }
                rep.ioctlCases.push_back(ic);
            }
        }

        // decode windows (anchors are the per-run banked RVAs of the same
        // on-disk image; the byte content in the report gives away whether
        // the file under test actually matches that provenance).
        WalkWindow(rep, data, size, rws, 0x1BA8, 0x60, rep.helper);
        WalkWindow(rep, data, size, rws, 0x1E00, 0x48, rep.executor);

        // dispatch chain: MSVC unrolls the ioctl switch as sub eax, delta /
        // je caseN — so start at the smallest ioctl INSTRUCTION and walk the
        // whole unrolled chain (covers every case-compare, not just the
        // immediates that happen to carry the 0x22 low bytes).
        uint32_t minInstr = 0;
        for (const IoctlCase& ic : rep.ioctlCases)
            if (ic.instrRva && (minInstr == 0 || ic.instrRva < minInstr))
                minInstr = ic.instrRva;
        if (minInstr)
            WalkWindow(rep, data, size, rws, minInstr, 0x240, rep.dispatch);

        // deep follow: pinned op-body windows first, then a BFS over the
        // jcc/jmp targets of every walked window (dispatch first — the
        // op-table is the deliverable — then executor, helper, and the
        // sweep's direct case hits; internal rel-CALL targets join the
        // queue). Bounded by design: deduped set plus a hard window-count
        // cap; every window decode is cap-bounded anyway.
        std::vector<uint32_t> followed;
        auto seen = [&followed](uint32_t t)
        {
            for (uint32_t f : followed)
                if (f == t)
                    return true;
            return false;
        };

        // TARGETED SEEDS FIRST (iteration #2 of the audit rung): the banked
        // RVAs decoded from ioManager.sys's own byte stream — every op-router
        // target (op 0..7, both reject paths), the CMOS executor + status
        // sink, the undecoded bulk-variant + device paths, and the word-op
        // subhandlers. The old 40-window BFS cap consumed its budget before
        // op bodies got windows; seeding them directly is the fix and leaves
        // the generic BFS for whatever new targets these windows surface.
        // These are ioManager.sys-shaped RVAs; on a foreign image the windows
        // simply refuse (start RVA not resident / garbage decode) and the
        // report marks them partial — same loud-stopped contract as seeds.
        struct PinnedSeed { const char* label; uint32_t rva; uint32_t cap; };
        const PinnedSeed kSeeds[] =
        {
            { "op3 phys",     0x170D, 0x180 },   // phys byte handler body
            { "op4 pci",      0x1686, 0x180 },
            { "op2 iport",    0x178E, 0x180 },
            { "op1 ps2",      0x17E0, 0x180 },   // engine-FORBIDDEN family; decode-only
            { "op0 noop",     0x17F5, 0x0C },
            { "op7 block",    0x17FC, 0x180 },   // staged copy; <4GB claim owed
            { "opRouter rej", 0x180A, 0x40 },
            { "op5 cmos",     0x1676, 0x10 },    // 4-byte pair into 0x19E8
            { "cmos 0x19E8",  0x19E8, 0x180 },
            { "op6 helper",   0x1664, 0x10 },
            { "imm status",   0x19B2, 0x40 },
            { "bulk 0x1C78",  0x1C78, 0x200 },   // SECOND MmMapIoSpace site
            { "wordop 0x262C", 0x262C, 0x180 },
            { "wordop 0x2704", 0x2704, 0x180 },
            { "wordop 0x27D4", 0x27D4, 0x180 },
            { "wordop 0x28A8", 0x28A8, 0x180 },
            { "wordop 0x2B68", 0x2B68, 0x180 },
            { "wm smi mbox",  0x3042, 0x180 },   // session-mode 1 path
            { "wm waitport",  0x2F20, 0x80 },    // session-mode 2 path
            // helpers surfaced by iteration #2: the phys-write executor,
            // its memset/memcpy workhorses, and the .data table-builder
            // zone between the tag-swap family and the mailbox code.
            { "physwrite 0x2FE0", 0x2FE0, 0x100 },
            { "memset 0x30E0",    0x30E0, 0x100 },
            { "memcpy 0x31E0",    0x31E0, 0x110 },
            { "tblbuild 0x2C34",  0x2C34, 0xC0 },
            { "gap2D 0x2D00",     0x2D00, 0x100 },
            // ioctl-case tails the deep-follow never reached before cap:
            // 0x1544 = 0x22E02C (Sim/event setup) landing area, 0x1290 =
            // the 0x22E028 get/select response path (kernel -> OUT).
            { "case 0x1544",      0x1544, 0x70 },
            { "case 0x1290",      0x1290, 0x80 },
        };

        std::vector<uint32_t> queue;
        auto seedJmp = [&queue](const OpWindow& w)
        {
            for (const OpLine& l : w.lines)
                if (l.jccTarget)
                    queue.push_back(l.jccTarget);
        };
        auto seedCall = [&queue](const OpWindow& w)
        {
            for (const OpCallSite& c : w.calls)
                if (!c.iat && c.targetRva)   // internal rel-calls only
                    queue.push_back(c.targetRva);
        };
        for (const PinnedSeed& s : kSeeds)
        {
            if (s.rva == 0 || seen(s.rva))
                continue;
            followed.push_back(s.rva);
            OpWindow cw;
            WalkWindow(rep, data, size, rws, s.rva, s.cap, cw);
            for (const OpLine& l : cw.lines)     // pins feed the generic BFS
            {
                if (l.jccTarget && !seen(l.jccTarget))
                    queue.push_back(l.jccTarget);
            }
            seedCall(cw);
            rep.cases.push_back(cw);
        }

        // generic BFS seeds, unpinned (dispatch first, then executor/helper
        // anchors and the sweep's direct case hits).
        seedJmp(rep.dispatch);
        seedCall(rep.dispatch);
        seedJmp(rep.executor);
        seedJmp(rep.helper);
        for (const IoctlCase& ic : rep.ioctlCases)
            if (ic.caseRva)
                queue.push_back(ic.caseRva);

        // cap = the generic BFS budget; the pinned windows above did not
        // consume it (enumerated, curated targets — not a sweep), so 40
        // fresh BFS windows remain available.
        const size_t kWindowCap = 40 + (sizeof(kSeeds) / sizeof(kSeeds[0]));
        for (size_t qi = 0; qi < queue.size() && followed.size() < kWindowCap; ++qi)
        {
            const uint32_t t = queue[qi];
            if (t == 0 || seen(t))
                continue;
            followed.push_back(t);
            OpWindow cw;
            WalkWindow(rep, data, size, rws, t, 0x80, cw);
            rep.cases.push_back(cw);
            for (const OpLine& l : cw.lines)
                if (l.jccTarget && !seen(l.jccTarget))
                    queue.push_back(l.jccTarget);
            seedCall(cw);
        }

        // stable readable order: ascending case start RVA.
        std::sort(rep.cases.begin(), rep.cases.end(),
                  [](const OpWindow& a, const OpWindow& b)
                  { return a.startRva < b.startRva; });

        return rep;
    }

    OpScanResult OpScan::ScanFile(const std::wstring& path)
    {
        std::ifstream f(path, std::ios::binary);
        if (!f)
        {
            OpScanResult rep;
            rep.ok = false;
            rep.firstError = "cannot open file";
            return rep;
        }
        std::vector<uint8_t> buf;
        buf.assign(std::istreambuf_iterator<char>(f),
                   std::istreambuf_iterator<char>());
        return Run(buf.data(), buf.size());
    }

} // namespace dl
