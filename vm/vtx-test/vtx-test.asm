.code
AsmVmxOn proc
    vmxon qword ptr [rcx]
    jnz vmx_fail
    jc vmx_fail
    xor eax, eax
    ret
vmx_fail:
    mov eax, 0C0000001h
    ret
AsmVmxOn endp

AsmVmxOff proc
    vmxoff
    ret
AsmVmxOff endp
end