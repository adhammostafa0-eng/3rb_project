#include <ntddk.h>
#include "shared.h"

PVOID PsGetProcessSectionBaseAddress(PEPROCESS Process);

static PEPROCESS g_proc = nullptr;
static ULONG     g_id   = 0;
static PDEVICE_OBJECT g_dev = nullptr;

static VOID Unlink() {
    if (g_proc) { ObDereferenceObject(g_proc); g_proc = nullptr; }
    g_id = 0;
}

static NTSTATUS Link(ULONG id) {
    Unlink();
    PEPROCESS p = nullptr;
    NTSTATUS st = PsLookupProcessByProcessId((HANDLE)(ULONG_PTR)id, &p);
    if (!NT_SUCCESS(st)) return st;
    g_proc = p; g_id = id;
    return STATUS_SUCCESS;
}

static NTSTATUS Pass(PDEVICE_OBJECT, PIRP irp) {
    irp->IoStatus.Status = STATUS_SUCCESS;
    irp->IoStatus.Information = 0;
    IoCompleteRequest(irp, IO_NO_INCREMENT);
    return STATUS_SUCCESS;
}

static NTSTATUS Dispatch(PDEVICE_OBJECT, PIRP irp) {
    PIO_STACK_LOCATION sp = IoGetCurrentIrpStackLocation(irp);
    PVOID buf = irp->AssociatedIrp.SystemBuffer;
    ULONG inLen = sp->Parameters.DeviceIoControl.InputBufferLength;
    ULONG outLen = sp->Parameters.DeviceIoControl.OutputBufferLength;
    NTSTATUS st = STATUS_INVALID_PARAMETER;
    ULONG info = 0;

    switch (sp->Parameters.DeviceIoControl.IoControlCode) {
    case OP_ATTACH:
        if (buf && inLen >= sizeof(ATTACH_REQ)) {
            st = Link(((ATTACH_REQ*)buf)->id);
            if (NT_SUCCESS(st)) info = sizeof(ATTACH_REQ);
        }
        break;
    case OP_ID:
        if (buf && outLen >= sizeof(ID_RESP)) {
            ((ID_RESP*)buf)->id = g_id;
            info = sizeof(ID_RESP);
            st = g_id ? STATUS_SUCCESS : STATUS_NOT_FOUND;
        }
        break;
    case OP_BASE:
        if (!g_proc) { st = STATUS_NOT_FOUND; break; }
        if (buf && outLen >= sizeof(BASE_RESP)) {
            ((BASE_RESP*)buf)->at = (unsigned __int64)PsGetProcessSectionBaseAddress(g_proc);
            info = sizeof(BASE_RESP); st = STATUS_SUCCESS;
        }
        break;
    case OP_READ: {
        if (!g_proc) { st = STATUS_NOT_FOUND; break; }
        if (!buf || inLen < sizeof(READ_REQ)) break;
        READ_REQ* r = (READ_REQ*)buf;
        if (outLen < sizeof(READ_REQ) + r->size) { st = STATUS_BUFFER_TOO_SMALL; break; }
        SIZE_T done = 0;
        st = MmCopyVirtualMemory(g_proc, (PVOID)r->at, PsGetCurrentProcess(),
                                 (PUCHAR)buf + sizeof(READ_REQ), r->size,
                                 UserMode, &done);
        if (NT_SUCCESS(st)) info = sizeof(READ_REQ) + (ULONG)done;
        break;
    }
    case OP_WRITE: {
        if (!g_proc) { st = STATUS_NOT_FOUND; break; }
        if (!buf || inLen < sizeof(WRITE_REQ)) break;
        WRITE_REQ* r = (WRITE_REQ*)buf;
        if (inLen < sizeof(WRITE_REQ) + r->size) { st = STATUS_BUFFER_TOO_SMALL; break; }
        SIZE_T done = 0;
        st = MmCopyVirtualMemory(PsGetCurrentProcess(),
                                 (PUCHAR)buf + sizeof(WRITE_REQ),
                                 g_proc, (PVOID)r->at, r->size,
                                 UserMode, &done);
        if (NT_SUCCESS(st)) info = sizeof(WRITE_REQ);
        break;
    }
    }
    irp->IoStatus.Status = st;
    irp->IoStatus.Information = info;
    IoCompleteRequest(irp, IO_NO_INCREMENT);
    return st;
}

static VOID Unload(PDRIVER_OBJECT drv) {
    Unlink();
    if (g_dev) {
        UNICODE_STRING s; RtlInitUnicodeString(&s, MODULE_LINK);
        IoDeleteSymbolicLink(&s);
        IoDeleteDevice(g_dev);
        g_dev = nullptr;
    }
    (void)drv;
}

extern "C" NTSTATUS DriverEntry(PDRIVER_OBJECT drv, PUNICODE_STRING) {
    UNICODE_STRING dev, sym;
    RtlInitUnicodeString(&dev, MODULE_DEV);
    RtlInitUnicodeString(&sym, MODULE_LINK);
    NTSTATUS st = IoCreateDevice(drv, 0, &dev, MODULE_TYPE, FILE_DEVICE_UNKNOWN, FALSE, &g_dev);
    if (!NT_SUCCESS(st)) return st;
    st = IoCreateSymbolicLink(&sym, &dev);
    if (!NT_SUCCESS(st)) { IoDeleteDevice(g_dev); g_dev = nullptr; return st; }
    drv->MajorFunction[IRP_MJ_CREATE] = Pass;
    drv->MajorFunction[IRP_MJ_CLOSE] = Pass;
    drv->MajorFunction[IRP_MJ_DEVICE_CONTROL] = Dispatch;
    drv->DriverUnload = Unload;
    return STATUS_SUCCESS;
}