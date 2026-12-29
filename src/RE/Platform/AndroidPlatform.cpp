#include "PCH.h"
#include "RE/Platform/Platform.h"

#include <cerrno>

#if !defined(__ANDROID__)
#include <cstdio>
#endif

namespace RE::Platform {

bool SetMemoryProtection(std::uintptr_t address, std::size_t size, Protection protection)
{
    if (address == 0 || size == 0) {
        return false;
    }
    const auto page = static_cast<std::uintptr_t>(getpagesize());
    const auto start = address & ~(page - 1);
    const auto end = address + size;
    const auto span = (end - start + page - 1) & ~(page - 1);

    int nativeProtection = 0;
    if (protection & Read) {
        nativeProtection |= PROT_READ;
    }
    if (protection & Write) {
        nativeProtection |= PROT_WRITE;
    }
    if (protection & Execute) {
        nativeProtection |= PROT_EXEC;
    }
    return ::mprotect(reinterpret_cast<void*>(start), span, nativeProtection) == 0;
}

void* LoadSystemLibrary(const char* name)
{
    return name ? ::dlopen(name, RTLD_LAZY | RTLD_LOCAL) : nullptr;
}

void* GetLibrarySymbol(void* library, const char* symbol)
{
    if (!library || !symbol) {
        return nullptr;
    }
    ::dlerror();
    void* result = ::dlsym(library, symbol);
    return ::dlerror() == nullptr ? result : nullptr;
}

void FreeSystemLibrary(void* library)
{
    if (library) {
        ::dlclose(library);
    }
}

void LogMessage(int priority, const char* tag, const char* message)
{
#if defined(__ANDROID__)
    __android_log_write(priority, tag ? tag : "CommonLibSSE", message ? message : "");
#else
    std::fprintf(stderr, "[%s:%d] %s\n", tag ? tag : "CommonLibSSE", priority,
                 message ? message : "");
#endif
}

std::string GetExecutableDirectory()
{
    Dl_info info{};
    if (::dladdr(reinterpret_cast<void*>(&GetExecutableDirectory), &info) && info.dli_fname) {
        const std::string path(info.dli_fname);
        const auto slash = path.find_last_of('/');
        return slash == std::string::npos ? "." : path.substr(0, slash);
    }
    return {};
}

std::string GetDocumentsDirectory()
{
    return "/sdcard/Android/data/com.bethesda.skyrim/files";
}

}
