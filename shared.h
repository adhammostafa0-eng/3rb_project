#pragma once
#include <windows.h>

#define MODULE_LINK  L"\\??\\3rbDrv"
#define MODULE_DEV   L"\\Device\\3rbDrv"
#define MODULE_TYPE  0x8337

#define OP_ATTACH CTL_CODE(MODULE_TYPE, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define OP_READ   CTL_CODE(MODULE_TYPE, 0x801, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define OP_BASE   CTL_CODE(MODULE_TYPE, 0x802, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define OP_ID     CTL_CODE(MODULE_TYPE, 0x803, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define OP_WRITE  CTL_CODE(MODULE_TYPE, 0x804, METHOD_BUFFERED, FILE_ANY_ACCESS)

#pragma pack(push, 8)
typedef struct _ATTACH_REQ { ULONG id; } ATTACH_REQ;
typedef struct _READ_REQ   { unsigned __int64 at; ULONG size; } READ_REQ;
typedef struct _WRITE_REQ  { unsigned __int64 at; ULONG size; } WRITE_REQ;
typedef struct _BASE_RESP  { unsigned __int64 at; } BASE_RESP;
typedef struct _ID_RESP    { ULONG id; } ID_RESP;
#pragma pack(pop)