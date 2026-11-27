# NEUTRALIZED (Nov 27, Sol readiness audit): this task ran every minute
# with Invoke-Expression on admin-cmd.txt at highest privilege - a
# standing arbitrary-command-execution channel contradicting the
# quiescent-machine assumption. The elevated work goes through the
# UAC-accepted admin-runner.ps1 process instead. The EACRun scheduled
# task itself still fires this script every minute; delete that task
# from an elevated shell with:
#   schtasks /Delete /TN EACRun /F
exit 0
