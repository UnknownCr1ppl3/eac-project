$f = 'C:\Users\kian\Desktop\EAC\refs\CheatDriver\SKLib\SKLib-v\src\VMExitHandlers.cpp'
$enc = [System.Text.Encoding]::Unicode
$t = [System.IO.File]::ReadAllText($f, $enc)
$nl = if ($t.Contains("`r`n")) { "`r`n" } else { "`n" }

# Patch 1: CPUID leaf 1 -> native passthrough (no hypervisor bit, no feature mask)
$old1 = @(
'    if (pContext->rax == PROC_FEATURES_CPUID)'
'    {'
'        //'
'        // Unset the Hypervisor Present-bit in RCX, which Intel and AMD have both'
'        // reserved for this indication'
'        //'
'        CpuInfo[2] |= HYPERV_HYPERVISOR_PRESENT_BIT;'
'        CpuInfo[2] &= VMM_CPUIDECX_MASK;'
'    }'
) -join $nl
$new1 = @(
'    if (pContext->rax == PROC_FEATURES_CPUID)'
'    {'
'        // native passthrough: report the same feature bits the OS has been'
'        // running with since boot. Setting the hypervisor-present bit with no'
'        // 0x40000000 vendor leaf flags VMAware as "unknown hypervisor", and'
'        // masking VMX/PCID/x2APIC/DEADLINE diverges from boot-cached CPUID.'
'    }'
) -join $nl

# Patch 2: remove the public 'Hypr'/'Chck' probe leaf (answered anyone pre-key)
$old2 = @(
'    if (vmcall::ValidateCommunicationKey(0) && //Key not set yet'
"        pContext->rax == 'Hypr' && pContext->rcx == 'Chck') {"
"        pContext->rax = 'Yass';"
'        return false;'
'    }'
'    else if (vmcall::ValidateCommunicationKey(pContext->rax)'
) -join $nl
$new2 = '    if (vmcall::ValidateCommunicationKey(pContext->rax)'

if (-not $t.Contains($old1)) { throw 'patch 1 target not found' }
$t = $t.Replace($old1, $new1)
if (-not $t.Contains($old2)) { throw 'patch 2 target not found' }
$t = $t.Replace($old2, $new2)
[System.IO.File]::WriteAllText($f, $t, $enc)
'patched VMExitHandlers.cpp OK'
