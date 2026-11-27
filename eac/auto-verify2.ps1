# NEUTRALIZED 2026-11-27 ~18:25: the HV-Verify2 boot task auto-loaded the
# hypervisor (EneIo -> TestLoader -> CheatDriver) ~30-35s into EVERY boot
# since 11:47, against the operator's explicit "never load without me"
# rule - including during tonight's boot loop. The task itself is being
# deleted from the scheduler store; this file now exits immediately so
# that no surviving trigger can load anything.
# The controlled load path remains: run-m1.ps1, run manually, elevated,
# with the operator present.
exit 0
