#include "pdbparse.h"
#include <atlstr.h>
#include <filesystem>

DWORD g_dwMachineType = CV_CFL_80386;

// Registration-free DIA: the registered COM server may be an older msdia
// that rejects newer PDBs. VS2026 ships a current one in the DIA SDK.
static bool LoadDiaFromDll(const wchar_t* dllPath, IDiaDataSource** ppOut)
{
    HMODULE h = LoadLibraryW(dllPath);
    if (!h)
        return false;
    typedef HRESULT(__stdcall* DllGetClassObject_t)(REFCLSID, REFIID, void**);
    auto fn = (DllGetClassObject_t)GetProcAddress(h, "DllGetClassObject");
    if (!fn)
        return false;
    IClassFactory* pFactory = nullptr;
    if (FAILED(fn(__uuidof(DiaSource), __uuidof(IClassFactory), (void**)&pFactory)))
        return false;
    HRESULT hr = pFactory->CreateInstance(nullptr, __uuidof(IDiaDataSource), (void**)ppOut);
    pFactory->Release();
    return SUCCEEDED(hr);
}

PdbParser::PdbParser(std::wstring path)
{
    // members must be zeroed before any early return: failure paths used
    // to leave them uninitialized and callers then dereferenced garbage
    pDiaDataSource = nullptr;
    pDiaSession = nullptr;
    pGlobalSymbol = nullptr;

    DWORD dwMachType = 0;
    HRESULT hr = CoInitialize(NULL);

    // Obtain access to the provider

    hr = CoCreateInstance(__uuidof(DiaSource),
        NULL,
        CLSCTX_INPROC_SERVER,
        __uuidof(IDiaDataSource),
        (void**)&pDiaDataSource);

    if (SUCCEEDED(hr)) {
        hr = pDiaDataSource->loadDataFromPdb(path.c_str());
        if (SUCCEEDED(hr))
            hr = pDiaDataSource->openSession(&pDiaSession);
        if (SUCCEEDED(hr))
            hr = pDiaSession->get_globalScope(&pGlobalSymbol);
    }

    if (FAILED(hr)) {
        wprintf(L"DIA via registered COM failed - HRESULT = %08X (%ls)\n", hr, path.c_str());

        if (pGlobalSymbol) { pGlobalSymbol->Release(); pGlobalSymbol = nullptr; }
        if (pDiaSession) { pDiaSession->Release(); pDiaSession = nullptr; }
        if (pDiaDataSource) { pDiaDataSource->Release(); pDiaDataSource = nullptr; }

        if (LoadDiaFromDll(L"C:\\Program Files\\Microsoft Visual Studio\\18\\Community\\DIA SDK\\bin\\amd64\\msdia140.dll", &pDiaDataSource)) {
            hr = pDiaDataSource->loadDataFromPdb(path.c_str());
            if (SUCCEEDED(hr))
                hr = pDiaDataSource->openSession(&pDiaSession);
            if (SUCCEEDED(hr))
                hr = pDiaSession->get_globalScope(&pGlobalSymbol);
        }
        else {
            hr = E_FAIL;
        }

        if (FAILED(hr)) {
            wprintf(L"DIA init failed entirely - HRESULT = %08X, path: %ls\n", hr, path.c_str());
            return;
        }
    }

    if (pGlobalSymbol->get_machineType(&dwMachType) == S_OK) {
        switch (dwMachType) {
        case IMAGE_FILE_MACHINE_I386: g_dwMachineType = CV_CFL_80386; break;
        case IMAGE_FILE_MACHINE_IA64: g_dwMachineType = CV_CFL_IA64; break;
        case IMAGE_FILE_MACHINE_AMD64: g_dwMachineType = CV_CFL_AMD64; break;
        }
    }
}

PdbParser::~PdbParser()
{
    if (pGlobalSymbol) {
        pGlobalSymbol->Release();
        pGlobalSymbol = NULL;
    }

    if (pDiaSession) {
        pDiaSession->Release();
        pDiaSession = NULL;
    }

    CoUninitialize();
}

bool PdbParser::IsInit()
{
    return pDiaDataSource
        && pDiaSession
        && pGlobalSymbol;
}

bool PdbParser::GetAllRVA(std::vector<OFFSET_DATA>& vRVAs)
{
    size_t rva = 0;

    IDiaEnumSymbols* pEnumSymbols;

    if (FAILED(pGlobalSymbol->findChildren(SymTagPublicSymbol, NULL, nsNone, &pEnumSymbols))) {
        return false;
    }

    IDiaSymbol* pSymbol;
    ULONG celt = 0;

    int i = 0;
    while (SUCCEEDED(pEnumSymbols->Next(1, &pSymbol, &celt)) && (celt == 1)) {
        BSTR bstrUndname;

        if (pSymbol->get_undecoratedNameEx(0x1000, &bstrUndname) == S_OK) {
            pSymbol->get_relativeVirtualAddress((DWORD*)&rva);
            const std::wstring ws(bstrUndname);
            const std::string s(ws.begin(), ws.end());

            vRVAs.emplace_back(s, rva);
        }

        pSymbol->Release();
        i++;
    }

    pEnumSymbols->Release();

    return rva;
}

size_t PdbParser::GetSymbolRVA(std::wstring funcName)
{
    size_t rva = 0;

    if (!pGlobalSymbol) {
        printf("[-] PDB parser not initialised (msdia/load failed)\n");
        return INVALID_OFFSET;
    }

    IDiaEnumSymbols* pEnumSymbols;

    if (FAILED(pGlobalSymbol->findChildren(SymTagPublicSymbol, NULL, nsNone, &pEnumSymbols))) {
        return INVALID_OFFSET;
    }

    IDiaSymbol* pSymbol;
    ULONG celt = 0;

    int i = 0;
    while (SUCCEEDED(pEnumSymbols->Next(1, &pSymbol, &celt)) && (celt == 1)) {
        BSTR bstrUndname;

        if (pSymbol->get_undecoratedNameEx(0x1000, &bstrUndname) == S_OK) {
            //printf("%ls\n", bstrUndname);
            if (!wcscmp(funcName.c_str(), bstrUndname)) {

                pSymbol->get_relativeVirtualAddress((DWORD*)&rva);

                break;
            }
        }


        pSymbol->Release();
        i++;
    }

    pEnumSymbols->Release();

    return rva;
}

size_t PdbParser::GetStructMemberOffset(std::wstring structName, std::wstring memberName)
{
    size_t offset = 0;

    if (!pGlobalSymbol) {
        printf("[-] PDB parser not initialised (msdia/load failed)\n");
        return INVALID_OFFSET;
    }

    IDiaEnumSymbols* pEnumSymbols;

    if (FAILED(pGlobalSymbol->findChildren(SymTagNull, NULL, nsNone, &pEnumSymbols))) {
        return INVALID_OFFSET;
    }

    CComPtr<IDiaSymbol> pSymudt;
    CComPtr<IDiaSymbol> pSymTags;
    IDiaSymbol* pSymbolChild;
    ULONG celt = 0;

    int i = 0;
    bool bFound = false;
    while (SUCCEEDED(pEnumSymbols->Next(1, &pSymudt, &celt)) && (celt == 1)) {
        BSTR bstrUndname;

        if (pSymudt->get_name(&bstrUndname) == S_OK) {
            if (!wcscmp(structName.c_str(), bstrUndname)) {
                //This is the correct struct
                LONG ulMemberCount = 0;
                IDiaEnumSymbols* pEnumMembers;
                pSymudt->findChildren(SymTagNull, NULL, nsNone, &pEnumMembers);
                pEnumMembers->get_Count(&ulMemberCount);

                for (int i = 0; i < ulMemberCount; i++) {
                    pEnumMembers->Next(1, &pSymbolChild, &celt);
                    pSymbolChild->get_offset((LONG*)&offset);
                    pSymbolChild->get_name(&bstrUndname);

                    if (!wcscmp(memberName.c_str(), bstrUndname)) {
                        bFound = true;
                        break;
                    }
                }
                break;
            }
        }

        pSymudt.Release();
        i++;
    }

    pEnumSymbols->Release();

    if (!bFound)
        return INVALID_OFFSET;

    return offset;
}
