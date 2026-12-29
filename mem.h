#pragma once
#include <windows.h>
#include <cstdint>
#include "shared.h"

class Mem {
public:
    bool Open();
    void Close();
    bool Attach(DWORD id);
    uint64_t Base();
    bool Read(uint64_t at, void* out, size_t n);
    bool Write(uint64_t at, const void* data, size_t n);
    template <class T> T Read(uint64_t a) { T v{}; Read(a, &v, sizeof(T)); return v; }
    template <class T> bool Write(uint64_t a, T v) { return Write(a, &v, sizeof(T)); }
    bool Ok() const { return h_ != INVALID_HANDLE_VALUE; }
private:
    HANDLE h_ = INVALID_HANDLE_VALUE;
    uint64_t base_ = 0;
};

inline Mem g_mem;