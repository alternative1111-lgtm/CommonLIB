#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace RE::Platform {

/// Memory protection flags; pass native PROT_* values or combine Protection values.
enum Protection : int {
    None = 0,
    Read = 1,
    Write = 2,
    Execute = 4,
};

/// Change protection for a range rounded to the containing pages.
bool SetMemoryProtection(std::uintptr_t address, std::size_t size, Protection protection);

/// Load a system shared library by name or absolute path.
void* LoadSystemLibrary(const char* name);

/// Resolve an exported symbol from a loaded library.
void* GetLibrarySymbol(void* library, const char* symbol);

/// Release a previously loaded system library.
void FreeSystemLibrary(void* library);

/// Write a message to Android logcat.
void LogMessage(int priority, const char* tag, const char* message);

/// Return the current executable/module directory, or an empty string if unavailable.
std::string GetExecutableDirectory();

/// Return the fixed Android Skyrim data directory used by external hosts.
std::string GetDocumentsDirectory();

}
