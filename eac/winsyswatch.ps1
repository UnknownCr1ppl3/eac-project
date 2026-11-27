# Watches for RustClient.exe; once per game session, waits for the mapped
# module to settle, then takes a full dump via comsvcs MiniDump.

$ErrorActionPreference = 'Continue'

$BaseDir    = 'C:\Users\kian\Desktop\EAC\eac'
$DumpDir    = Join-Path $BaseDir 'live-dumps'
$LogFile    = Join-Path $DumpDir 'watcher.log'
$Rundll32   = Join-Path $env:SystemRoot 'System32\rundll32.exe'
$ComsvcsDll = Join-Path $env:SystemRoot 'System32\comsvcs.dll'
$MinBytes   = 200MB
$PollSecs   = 5
$SettleSecs = 90
$RetrySecs  = 30
$ExitPollSecs = 15

if (-not (Test-Path -LiteralPath $DumpDir)) {
    New-Item -ItemType Directory -Path $DumpDir -Force | Out-Null
}

function Write-WLog {
    param([int]$ProcId, [string]$Result, [string]$Detail = '')
    $ts = Get-Date -Format 'yyyy-MM-dd HH:mm:ss'
    $line = '{0} pid={1} result={2}' -f $ts, $ProcId, $Result
    if ($Detail -ne '') { $line += ' ' + $Detail }
    Add-Content -LiteralPath $LogFile -Value $line
}

function Invoke-ComsvcsMiniDump {
    param([int]$ProcId, [string]$OutPath)
    if (Test-Path -LiteralPath $OutPath) {
        Remove-Item -LiteralPath $OutPath -Force -ErrorAction SilentlyContinue
    }
    # canonical form: rundll32.exe C:\Windows\System32\comsvcs.dll, MiniDump <pid> <out> full
    $null = & $Rundll32 ($ComsvcsDll + ',') 'MiniDump' $ProcId $OutPath 'full'
}

function Test-DumpOk {
    param([string]$Path)
    if (-not (Test-Path -LiteralPath $Path)) { return $false }
    try { return ((Get-Item -LiteralPath $Path).Length -gt $MinBytes) } catch { return $false }
}

Write-WLog -ProcId 0 -Result 'WATCHER_START' -Detail ('script=' + $PSCommandPath)

while ($true) {
    $SessionPid = 0
    try {
        $proc = Get-Process -Name RustClient -ErrorAction SilentlyContinue | Select-Object -First 1
        if ($null -eq $proc) {
            Start-Sleep -Seconds $PollSecs
            continue
        }

        $SessionPid = $proc.Id
        Write-WLog -ProcId $SessionPid -Result 'DETECTED' -Detail ('settle_wait_s=' + $SettleSecs)
        Start-Sleep -Seconds $SettleSecs

        if (-not (Get-Process -Id $SessionPid -ErrorAction SilentlyContinue)) {
            Write-WLog -ProcId $SessionPid -Result 'DUMP_SKIPPED' -Detail 'process_exited_during_settle'
            continue
        }

        $OutPath = Join-Path $DumpDir ('rustclient_' + (Get-Date -Format 'yyyyMMdd_HHmmss') + '.dmp')
        Write-WLog -ProcId $SessionPid -Result 'DUMP_ATTEMPT' -Detail ('attempt=1 file=' + $OutPath)
        Invoke-ComsvcsMiniDump -ProcId $SessionPid -OutPath $OutPath

        if (Test-DumpOk -Path $OutPath) {
            $mb = [math]::Round((Get-Item -LiteralPath $OutPath).Length / 1MB)
            Write-WLog -ProcId $SessionPid -Result 'DUMP_OK' -Detail ('file=' + $OutPath + ' size_mb=' + $mb)
        }
        else {
            Write-WLog -ProcId $SessionPid -Result 'DUMP_ATTEMPT_FAILED' -Detail 'missing_or_undersized'
            Start-Sleep -Seconds $RetrySecs

            if (-not (Get-Process -Id $SessionPid -ErrorAction SilentlyContinue)) {
                Write-WLog -ProcId $SessionPid -Result 'DUMP_FAILED' -Detail 'process_exited_before_retry'
            }
            else {
                Write-WLog -ProcId $SessionPid -Result 'DUMP_ATTEMPT' -Detail ('attempt=2 file=' + $OutPath)
                Invoke-ComsvcsMiniDump -ProcId $SessionPid -OutPath $OutPath

                if (Test-DumpOk -Path $OutPath) {
                    $mb = [math]::Round((Get-Item -LiteralPath $OutPath).Length / 1MB)
                    Write-WLog -ProcId $SessionPid -Result 'DUMP_OK' -Detail ('file=' + $OutPath + ' size_mb=' + $mb)
                }
                else {
                    Write-WLog -ProcId $SessionPid -Result 'DUMP_FAILED' -Detail 'missing_or_undersized_after_retry'
                }
            }
        }

        # one dump per session: idle until this pid is gone, then resume launch polling
        # (also applies after a failed pair of attempts, so a bad session is not re-hammered)
        Write-WLog -ProcId $SessionPid -Result 'SESSION_WAIT' -Detail 'waiting_for_process_exit'
        while (Get-Process -Id $SessionPid -ErrorAction SilentlyContinue) {
            Start-Sleep -Seconds $ExitPollSecs
        }
        Write-WLog -ProcId $SessionPid -Result 'SESSION_END' -Detail 'resuming_launch_polling'
    }
    catch {
        Write-WLog -ProcId $SessionPid -Result 'WATCHER_ERROR' -Detail ($_.Exception.Message)
        Start-Sleep -Seconds $PollSecs
    }
}
