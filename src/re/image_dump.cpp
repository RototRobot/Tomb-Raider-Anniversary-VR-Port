#include "image_dump.h"

#include "../common/log.h"

#include <windows.h>
#include <cstdio>
#include <vector>

namespace trlvr
{
    namespace
    {
        // Apart, for __try: no C++ objects to unwind here.
        bool copy_guarded(void* to, const void* from, size_t size)
        {
            __try
            {
                memcpy(to, from, size);
                return true;
            }
            __except (EXCEPTION_EXECUTE_HANDLER)
            {
                return false;
            }
        }

        void write_image(const wchar_t* name)
        {
            const auto* base = reinterpret_cast<const unsigned char*>(
                GetModuleHandleW(nullptr));
            const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
            const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(
                base + dos->e_lfanew);
            const DWORD size = nt->OptionalHeader.SizeOfImage;

            std::vector<unsigned char> copy(size, 0);
            DWORD readable = 0;
            for (DWORD offset = 0; offset < size;)
            {
                MEMORY_BASIC_INFORMATION info{};
                if (!VirtualQuery(base + offset, &info, sizeof(info)))
                    break;
                const DWORD region_end = (DWORD)((const unsigned char*)
                    info.BaseAddress + info.RegionSize - base);
                const DWORD end = region_end < size ? region_end : size;
                const DWORD protect = info.Protect & 0xFF;
                const bool can_read = info.State == MEM_COMMIT &&
                    !(info.Protect & PAGE_GUARD) && protect != PAGE_NOACCESS &&
                    protect != 0;
                if (can_read &&
                    copy_guarded(&copy[offset], base + offset, end - offset))
                    readable += end - offset;
                if (end <= offset)
                    break;
                offset = end;
            }

            wchar_t path[MAX_PATH]{};
            swprintf_s(path, L"%s%s", exe_dir(), name);
            FILE* f = nullptr;
            if (_wfopen_s(&f, path, L"wb") != 0 || !f)
            {
                log("image: could not write %S", name);
                return;
            }
            fwrite(copy.data(), 1, copy.size(), f);
            fclose(f);
            log("image: wrote %S (0x%lX bytes, 0x%lX readable)", name, size,
                readable);
        }

        DWORD WINAPI later_thread(void*)
        {
            Sleep(60000);
            write_image(L"travr_image_60s.bin");
            return 0;
        }
    }

    void image_dump_once()
    {
        static bool done = false;
        if (done)
            return;
        done = true;

        const auto* base = reinterpret_cast<const unsigned char*>(
            GetModuleHandleW(nullptr));
        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(
            base + dos->e_lfanew);
        log("image: base %p (preferred %08lX), size 0x%lX, timestamp %lu",
            base, nt->OptionalHeader.ImageBase,
            nt->OptionalHeader.SizeOfImage, nt->FileHeader.TimeDateStamp);
        const IMAGE_SECTION_HEADER* section = IMAGE_FIRST_SECTION(nt);
        for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i)
        {
            char name[9]{};
            memcpy(name, section[i].Name, 8);
            log("image:   %-8s %08lX size %08lX", name,
                nt->OptionalHeader.ImageBase + section[i].VirtualAddress,
                section[i].Misc.VirtualSize);
        }

        wchar_t path[MAX_PATH]{};
        swprintf_s(path, L"%stravr_image.bin", exe_dir());
        if (GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES)
        {
            log("image: travr_image.bin already exists (delete it to dump "
                "again)");
            return;
        }
        write_image(L"travr_image.bin");
    }

    void image_dump_later()
    {
        static bool started = false;
        if (started)
            return;
        started = true;
        wchar_t path[MAX_PATH]{};
        swprintf_s(path, L"%stravr_image_60s.bin", exe_dir());
        if (GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES)
            return;
        HANDLE thread = CreateThread(nullptr, 0, later_thread, nullptr, 0,
                                     nullptr);
        if (thread)
            CloseHandle(thread);
    }
}
