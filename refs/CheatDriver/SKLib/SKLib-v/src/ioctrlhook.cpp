#include "ioctlhook.h"
#include <Vmcall.h>

random::Random rnd(random::SecurityLevel::PREDICTABLE);
bool spoofer::bLogHooks = false;

// Shared IRP interception layer. Contract notes (the old version violated
// every one of these - see audit S04/S05/S08):
//  1. Control: the completion must fire on ALL outcomes (success/error/
//     cancel) - a spoof that only rewrites successful queries leaks the
//     real serial through a retried failed query.
//  2. Buffer: at completion time (arbitrary thread, <= DISPATCH) only
//     SystemBuffer (METHOD_BUFFERED) or the MDL mapping is valid. A raw
//     UserBuffer (METHOD_NEITHER / DIRECT) is a user VA that can fault or
//     alias another process here.
//  3. Epilogue: pending propagation (IoMarkIrpPending when
//     PendingReturned), the OLD completion runs under its ORIGINAL
//     Control conditions only, and its return status (it may own the IRP
//     and return STATUS_MORE_PROCESSING_REQUIRED) is honored instead of
//     being replaced by a blanket STATUS_SUCCESS.
void ChangeIoc(PIO_STACK_LOCATION ioc, PIRP irp, PIO_COMPLETION_ROUTINE routine) {
    PIOC_REQUEST request = (PIOC_REQUEST)ExAllocatePool(POOL_TYPE::NonPagedPoolNx, sizeof(IOC_REQUEST));
    if (!request) {
        DbgMsg("! failed to allocate IOC_REQUEST !");
        return;
    }

    request->Buffer = irp->AssociatedIrp.SystemBuffer;
    if (!request->Buffer && irp->MdlAddress) {
        // DIRECT/METHOD_NEITHER: map the user pages into system VA so the
        // completion-time rewrite is legal in any thread context.
        request->Buffer = MmGetSystemAddressForMdlSafe(irp->MdlAddress, NormalPagePriority);
    }
    request->BufferLength = ioc->Parameters.DeviceIoControl.OutputBufferLength;
    request->OldContext = ioc->Context;
    request->OldRoutine = ioc->CompletionRoutine;
    request->OldControl = ioc->Control;

    ioc->Control = SL_INVOKE_ON_SUCCESS | SL_INVOKE_ON_ERROR | SL_INVOKE_ON_CANCEL;
    ioc->Context = request;
    ioc->CompletionRoutine = routine;
}

// Correct completion epilogue shared by every spoof completion routine.
// Call AFTER the buffer rewrite (or its skip), with the request contents
// still copied out (the request memory is freed by the caller before
// calling this - matching the old pattern).
NTSTATUS FinishIoc(PDEVICE_OBJECT device, PIRP irp, IOC_REQUEST& request)
{
    // pending propagation: if a lower driver pended and we let completion
    // continue, the originator must still observe the pending state
    if (irp->PendingReturned) {
        IoMarkIrpPending(irp);
    }

    if (request.OldRoutine) {
        // run the original completion under ITS conditions, not ours
        NTSTATUS st = irp->IoStatus.Status;
        BOOLEAN invoke =
            (NT_SUCCESS(st) && (request.OldControl & SL_INVOKE_ON_SUCCESS)) ||
            (!NT_SUCCESS(st) && (request.OldControl & SL_INVOKE_ON_ERROR)) ||
            (irp->Cancel && (request.OldControl & SL_INVOKE_ON_CANCEL));
        if (invoke) {
            return request.OldRoutine(device, irp, request.OldContext);
        }
    }

    return STATUS_CONTINUE_COMPLETION;
}

// Rewrite preconditions: the lower driver must have completed the request
// successfully and actually written at least ulMinValid bytes into the
// (system-VA) buffer. Capacity alone is not a completion contract.
BOOLEAN IocBufferReady(PIRP irp, IOC_REQUEST& request, ULONG ulMinValid)
{
    return NT_SUCCESS(irp->IoStatus.Status)
        && request.Buffer
        && irp->IoStatus.Information >= (ULONG_PTR)ulMinValid
        && request.BufferLength >= ulMinValid;
}

PWCHAR TrimGUID(PWCHAR guid, DWORD max) {
    DWORD i = 0;
    PWCHAR start = guid;

    --max;
    for (; i < max && *start != L'{'; ++i, ++start);
    for (; i < max && guid[i++] != L'}';);

    guid[i] = 0;
    return start;
}