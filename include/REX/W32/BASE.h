#pragma once

#include <cstddef>
#include <cstdint>

namespace REX::W32 {

/// Win32-compatible scalar and handle shims for ported headers.
using BOOL = std::int32_t;
using BYTE = std::uint8_t;
using WORD = std::uint16_t;
using DWORD = std::uint32_t;
using DWORD64 = std::uint64_t;
using LONG = std::int32_t;
using ULONG = std::uint32_t;
using ULONG64 = std::uint64_t;
using HRESULT = std::int32_t;
using HANDLE = void*;
using HMODULE = void*;
using HINSTANCE = void*;
using FARPROC = void (*)();
using LPVOID = void*;
using LPCVOID = const void*;
using LPBYTE = BYTE*;
using LPCSTR = const char*;
using WCHAR = char16_t;
using LPCWSTR = const WCHAR*;

inline constexpr std::size_t INFINITE = std::size_t(-1);

}
