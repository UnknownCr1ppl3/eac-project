// EAC-style disk identity probe: the same query paths the anti-cheat
// driver uses - IOCTL_STORAGE_QUERY_PROPERTY (cached descriptor) and
// ATA PASS THROUGH IDENTIFY (live drive read). If both return the SPOOFED
// serial, the dual-source comparison is consistent.
#include <windows.h>
#include <winioctl.h>
#include <cstdio>
#include <cstring>

// ATA_PASS_THROUGH_EX from ntddscsi.h (manual definition - usermode
// winioctl.h doesn't carry it)
#ifndef IOCTL_ATA_PASS_THROUGH
#define IOCTL_SCSI_BASE FILE_DEVICE_CONTROLLER
#define IOCTL_ATA_PASS_THROUGH CTL_CODE(IOCTL_SCSI_BASE, 0x040B, METHOD_BUFFERED, FILE_READ_ACCESS | FILE_WRITE_ACCESS)
#endif
typedef struct _ATA_PT_USER {
    USHORT Length;
    USHORT AtaFlags;
    UCHAR PathId;
    UCHAR TargetId;
    UCHAR Lun;
    UCHAR ReservedAsUchar;
    ULONG DataTransferLength;
    ULONG TimeOutValue;
    ULONG ReservedAsUlong;
    ULONG_PTR DataBufferOffset;
    UCHAR PreviousTaskFile[8];
    UCHAR CurrentTaskFile[8];
} ATA_PT_USER, *PATA_PT_USER;
#define ATA_PT_FLAGS_DATA_IN 2

static void QueryStorageProperty(HANDLE h) {
    STORAGE_PROPERTY_QUERY query = {};
    query.PropertyId = StorageDeviceProperty;
    query.QueryType = PropertyStandardQuery;
    unsigned char buf[4096] = {};
    DWORD br = 0;
    if (!DeviceIoControl(h, IOCTL_STORAGE_QUERY_PROPERTY, &query, sizeof(query),
        buf, sizeof(buf), &br, nullptr)) {
        printf("  STORAGE_QUERY_PROPERTY: FAILED (0x%lx)\n", GetLastError());
        return;
    }
    auto* desc = (STORAGE_DEVICE_DESCRIPTOR*)buf;
    auto* base = (unsigned char*)desc;
    printf("  STORAGE_QUERY_PROPERTY (%lu bytes):\n", br);
    if (desc->VendorIdOffset) printf("    Vendor:  '%s'\n", (char*)(base + desc->VendorIdOffset));
    if (desc->ProductIdOffset) printf("    Product: '%s'\n", (char*)(base + desc->ProductIdOffset));
    if (desc->ProductRevisionOffset) printf("    Rev:     '%s'\n", (char*)(base + desc->ProductRevisionOffset));
    if (desc->SerialNumberOffset) printf("    SERIAL:  '%s'\n", (char*)(base + desc->SerialNumberOffset));
    else printf("    SERIAL:  (not reported)\n");
}

static void QueryAtaIdentify(HANDLE h) {
    // ATA PASS THROUGH with IDENTIFY DEVICE - the live dual-source read
    unsigned char buf[sizeof(ATA_PT_USER) + 512] = {};
    auto* apte = (ATA_PT_USER*)buf;
    apte->Length = sizeof(ATA_PT_USER);
    apte->AtaFlags = ATA_PT_FLAGS_DATA_IN;
    apte->DataTransferLength = 512;
    apte->TimeOutValue = 5;
    apte->DataBufferOffset = sizeof(ATA_PT_USER);
    apte->CurrentTaskFile[6] = 0xEC;  // IDENTIFY DEVICE

    DWORD br = 0;
    if (!DeviceIoControl(h, IOCTL_ATA_PASS_THROUGH, apte, sizeof(buf),
        buf, sizeof(buf), &br, nullptr)) {
        printf("  ATA_PASS_THROUGH IDENTIFY: FAILED (0x%lx) - passthrough not supported\n", GetLastError());
        return;
    }
    unsigned char* idd = buf + sizeof(ATA_PT_USER);
    // words 10-19: serial number, 20 bytes, byte-swapped per ATA spec
    char serial[21] = {};
    for (int i = 0; i < 10; i++) {
        serial[i * 2]     = idd[10 * 2 + i * 2 + 1];
        serial[i * 2 + 1] = idd[10 * 2 + i * 2];
    }
    char model[41] = {};
    for (int i = 0; i < 20; i++) {
        model[i * 2]     = idd[27 * 2 + i * 2 + 1];
        model[i * 2 + 1] = idd[27 * 2 + i * 2];
    }
    printf("  ATA IDENTIFY (live):\n    Model:   '%s'\n    SERIAL:  '%s'\n", model, serial);
}

int main() {
    for (DWORD drive = 0; drive < 4; drive++) {
        char path[32];
        sprintf_s(path, "\\\\.\\PhysicalDrive%lu", drive);
        HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) {
            printf("[drive %lu] not present\n", drive);
            continue;
        }
        printf("[drive %lu]\n", drive);
        QueryStorageProperty(h);
        QueryAtaIdentify(h);
        CloseHandle(h);
    }
    return 0;
}
