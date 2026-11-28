#include "ServiceUtils.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <shlobj.h>
#include <time.h>
#include <cstring>
#include <cstdio>

#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "shell32.lib")

namespace dl
{
    static constexpr const char* kRandomPrefix = "dl";

    uint64_t Entropy()
    {
        ULARGE_INTEGER li{};
        QueryUnbiasedInterruptTime(&li.QuadPart);
        HANDLE h = GetCurrentProcess();
        uint64_t p = reinterpret_cast<uintptr_t>(h);
        uint64_t t = li.QuadPart ^ (p * 0x9E3779B97F4A7C15ull);
        t ^= t >> 33; t *= 0xFF51AFD7ED558CCDull; t ^= t >> 33;
        t *= 0xC4CEB9FE1A85EC53ull; t ^= t >> 33;
        return t;
    }

    std::string ServiceUtils::RandomName()
    {
        static const char* kAlpha = "abcdefghijklmnopqrstuvwxyz0123456789";
        uint64_t x = Entropy();
        std::string name = kRandomPrefix;
        for (int i = 0; i < 10; ++i)
        {
            x ^= x << 13; x ^= x >> 7; x ^= x << 17;
            name += kAlpha[(x >> 24) & 35];
        }
        return name;
    }

    bool ServiceUtils::StageBinary(const std::string& sysSource,
                                   const std::string& serviceName,
                                   std::string& outPath)
    {
        // Stage into %TEMP% rather than the exe directory so a backend .sys
        // never sits beside the shipped executable where an AV sweep or a
        // curious user would see it. TearDown deletes the file when the
        // service unloads.
        char tempDir[MAX_PATH]{};
        if (!GetTempPathA(MAX_PATH, tempDir))
            return false;

        outPath = std::string(tempDir) + serviceName + ".sys";
        if (!CopyFileA(sysSource.c_str(), outPath.c_str(), FALSE))
        {
            // ASR or ACL interference possible — fail loudly, do NOT retry with
            // anything that looks like an evasion workaround.
            return false;
        }
        return true;
    }

    bool ServiceUtils::Exists(const std::string& name)
    {
        SC_HANDLE scm = OpenSCManagerA(nullptr, nullptr, SC_MANAGER_CONNECT);
        if (!scm)
            return false;
        SC_HANDLE svc = OpenServiceA(scm, name.c_str(), SERVICE_QUERY_STATUS);
        bool exists = svc != nullptr;
        if (svc)
            CloseServiceHandle(svc);
        CloseServiceHandle(scm);
        return exists;
    }

    bool ServiceUtils::Create(const std::string& name, const std::string& sysPath)
    {
        SC_HANDLE scm = OpenSCManagerA(nullptr, nullptr, SC_MANAGER_CREATE_SERVICE);
        if (!scm)
            return false;
        SC_HANDLE svc = CreateServiceA(scm,
                                       name.c_str(),
                                       name.c_str(),
                                       SERVICE_START | SERVICE_STOP | DELETE,
                                       SERVICE_KERNEL_DRIVER,
                                       SERVICE_DEMAND_START,
                                       SERVICE_ERROR_NORMAL,
                                       sysPath.c_str(),
                                       nullptr, nullptr,
                                       nullptr,          // no dependencies
                                       nullptr,
                                       nullptr);
        if (svc)
            CloseServiceHandle(svc);
        CloseServiceHandle(scm);
        return svc != nullptr;
    }

    bool ServiceUtils::Start(const std::string& name)
    {
        SC_HANDLE scm = OpenSCManagerA(nullptr, nullptr, SC_MANAGER_CONNECT);
        if (!scm)
            return false;
        SC_HANDLE svc = OpenServiceA(scm, name.c_str(), SERVICE_START);
        bool ok = false;
        if (svc)
        {
            ok = StartServiceA(svc, 0, nullptr) != 0;
            if (!ok && GetLastError() == ERROR_SERVICE_ALREADY_RUNNING)
                ok = true;
            CloseServiceHandle(svc);
        }
        CloseServiceHandle(scm);
        return ok;
    }

    bool ServiceUtils::Stop(const std::string& name)
    {
        SC_HANDLE scm = OpenSCManagerA(nullptr, nullptr, SC_MANAGER_CONNECT);
        if (!scm)
            return false;
        SC_HANDLE svc = OpenServiceA(scm, name.c_str(), SERVICE_STOP);
        bool ok = true;
        if (svc)
        {
            SERVICE_STATUS st{};
            ok = ControlService(svc, SERVICE_CONTROL_STOP, &st) != 0;
            if (!ok && GetLastError() == ERROR_SERVICE_NOT_ACTIVE)
                ok = true;
            CloseServiceHandle(svc);
        }
        CloseServiceHandle(scm);
        return ok;
    }

    bool ServiceUtils::Delete(const std::string& name)
    {
        SC_HANDLE scm = OpenSCManagerA(nullptr, nullptr, SC_MANAGER_CONNECT);
        if (!scm)
            return false;
        SC_HANDLE svc = OpenServiceA(scm, name.c_str(), DELETE);
        bool ok = svc != nullptr;
        if (svc)
        {
            ok = DeleteService(svc) != 0;
            CloseServiceHandle(svc);
        }
        CloseServiceHandle(scm);
        return ok;
    }

    bool ServiceUtils::BringUp(const std::string& sysSource,
                               const std::string& name,
                               std::string& devicePathOut,
                               std::string& stagedPathOut)
    {
        if (!Exists(name) && !StageBinary(sysSource, name, stagedPathOut))
            return false;
        if (!Exists(name) && !Create(name, stagedPathOut))
        {
            DeleteFileA(stagedPathOut.c_str());   // don't leave the copy behind
            return false;
        }
        if (!Start(name))
            return false;
        devicePathOut = R"(\\.\)" + name;
        return true;
    }

    bool ServiceUtils::TearDown(const std::string& name,
                                const std::string& stagedPath,
                                bool deleteFile)
    {
        Stop(name);
        bool del = Delete(name);
        if (deleteFile && !stagedPath.empty())
            DeleteFileA(stagedPath.c_str());
        return del;
    }

} // namespace dl
