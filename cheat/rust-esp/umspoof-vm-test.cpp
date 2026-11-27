// Usermode registry-identity spoofer test harness (VM sandbox):
// calls the same spoofer::SpoofAll() the loader runs once per install,
// then waits for the detached worker threads to finish their registry
// edits so the caller can snapshot the result.
#include <umspoof.hpp>
#include <windows.h>
#include <cstdio>

int main() {
    printf("[*] umspoof VM test: SpoofAll()\n");
    if (!spoofer::SpoofAll()) {
        printf("[-] SpoofAll failed (privilege?)\n");
    }
    // SpoofAll spawns detached worker threads - give them time to finish
    printf("[*] waiting 20s for the spoof threads...\n");
    Sleep(20000);
    printf("[+] done - registry identity should now be spoofed\n");
    return 0;
}
