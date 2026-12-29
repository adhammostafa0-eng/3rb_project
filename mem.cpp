#include "mem.h"
#include <vector>

bool Mem::Open() {
    h_ = CreateFileW(MODULE_LINK, GENERIC_READ | GENERIC_WRITE,
                     FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                     OPEN_EXISTING, 0, nullptr);
    return h_ != INVALID_HANDLE_VALUE;
}

void Mem::Close() {
    if (h_ != INVALID_HANDLE_VALUE) { CloseHandle(h_); h_ = INVALID_HANDLE_VALUE; }
}

bool Mem::Attach(DWORD id) {
    if (!Ok()) return false;
    ATTACH_REQ r{ id }; DWORD got = 0;
    if (!DeviceIoControl(h_, OP_ATTACH, &r, sizeof(r), &r, sizeof(r), &got, nullptr))
        return false;
    BASE_RESP b{}; got = 0;
    if (!DeviceIoControl(h_, OP_BASE, nullptr, 0, &b, sizeof(b), &got, nullptr))
        return false;
    base_ = b.at;
    return base_ != 0;
}

uint64_t Mem::Base() { return base_; }

bool Mem::Read(uint64_t at, void* out, size_t n) {
    if (!Ok() || !at || n == 0 || n > 0x1000) return false;
    std::vector<unsigned char> buf(sizeof(READ_REQ) + n);
    READ_REQ* r = (READ_REQ*)buf.data();
    r->at = at; r->size = (ULONG)n;
    DWORD got = 0;
    if (!DeviceIoControl(h_, OP_READ, buf.data(), (DWORD)buf.size(),
                         buf.data(), (DWORD)buf.size(), &got, nullptr))
        return false;
    if (got < sizeof(READ_REQ) + n) return false;
    memcpy(out, buf.data() + sizeof(READ_REQ), n);
    return true;
}

bool Mem::Write(uint64_t at, const void* data, size_t n) {
    if (!Ok() || !at || n == 0 || n > 0x1000) return false;
    std::vector<unsigned char> buf(sizeof(WRITE_REQ) + n);
    WRITE_REQ* r = (WRITE_REQ*)buf.data();
    r->at = at; r->size = (ULONG)n;
    memcpy(buf.data() + sizeof(WRITE_REQ), data, n);
    DWORD got = 0;
    return DeviceIoControl(h_, OP_WRITE, buf.data(), (DWORD)buf.size(),
                           buf.data(), (DWORD)buf.size(), &got, nullptr) != 0;
}