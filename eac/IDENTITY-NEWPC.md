# New-PC Identity Dossier — as EAC would see it
Collected: 2026-11-21 (non-admin; TPM/WmiMonitorID partial). Raw: identity-capture\

| Source | Value | EAC collection path |
|---|---|---|
| MachineGuid | `e0084521-0d98-45db-8d89-d1535eb73ac3` | ZwQueryValueKey cryptography |
| System UUID | `0E2C7C80-2E84-11EC-8028-6543FF796000` | SMBIOS type 1 |
| System | Intel(R) Client Systems LAPKC71F, family KC, SKU BKC71FBGU6000 | SMBIOS type 1 + registry |
| Baseboard | Intel LAPKC71F rev M22222-402, serial `M1KC13700E2C` | SMBIOS type 2 |
| BIOS | Intel Corp. `KCTGL357.0051.2024.1218.1352` (12/18/2024), sys serial `MRKC14202764` | SMBIOS type 3 + registry |
| Boot disk | KINGSTON SKC2500M81000G (NVMe), serial `0026_B768_52E9_0B75.`, fw S7780101 | STORAGE_DEVICE_DESCRIPTOR / ATA IDENTIFY |
| Disk GPT GUID | `{cabd340f-e1e1-465a-8d89-1b09ac577d13}` | disk 0 GPT header |
| Monitor | SHP product 0x1532, serial `0`, wk45/2020 (single panel) | WmiMonitorID |
| NIC WiFi | `94-E2-3C-C2-18-B6` (UP) | interface identity |
| NIC Ethernet | I225-V `D8-5E-D3-13-0F-62` (disconnected, enumerated) | same |
| NIC Bluetooth | PAN `94-E2-3C-C2-18-BA` (disconnected) | same |
| NIC Tailscale | tunnel, UP (no MAC in standard query) | same |
| GPU0 | Intel UHD Graphics VEN_8086 DEV_9A60 SUBSYS_30188086 | PCI |
| GPU1 | RTX 3070 Laptop VEN_10DE DEV_249D SUBSYS_30188086 | PCI |
| CPU | i7-11800H, ProcessorId BFEBFBFF000806D1, 8C | CPUID |
| OS build | 26300.10075 (staged emulator nt = 26100.9444 — mismatch noted) | RtlGetVersion / registry |
| TPM | unknown (Get-Tpm needs admin; Tiger Lake fTPM likely present) | Tbsi_GetDeviceInfo |

## Notable vs OLD machine (banned)
- OLD: Gigabyte Z590 UD AC desktop, KINGSTON SNV2S1000G SATA, KGN monitor, VMware VMnets present
- NEW: Intel laptop, NVMe SKC2500M81000G, NO VMware, Tailscale instead
- VMware VMnet adapters (blacklist family on old machine) NOT present here
