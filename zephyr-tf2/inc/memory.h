#pragma once

#include "typedefs.h"

#include <windows.h>
#include <cstddef>
#include <vector>

namespace memory
{
    template <typename T> inline T find_interface(const char* module, const char* interface_name) {
        // get a handle to the module
        if (const auto handle = GetModuleHandleA(module)) {
            // get the exported function from the handle
            if (const auto interface_func = reinterpret_cast<cint_fn>(GetProcAddress(handle, "CreateInterface"))) {

                return reinterpret_cast<T>(interface_func(interface_name, nullptr));
            }
        }
        return T();
    }

    template <typename T> inline T find_vfunc(void* vmt, i32 index) {
        return (*static_cast<T**>(vmt))[index]; // create an array of pointers
    }

    // find_vfunc but simplified, for use in hooks
    constexpr void* vfunc_ptr(void* vmt, i32 index) {
        return (*static_cast<void***>(vmt))[index]; // create an array of pointers
    }

    // who knows
    inline uptr rel2abs(uptr address) {
        return static_cast<uptr>(address + 4 + *reinterpret_cast<i32*>(address));
    }

    template <typename T, const u16 offset = 0> inline T find_pattern(const char* module, const char* pattern) {
        if (const auto handle = GetModuleHandleA(module)) { // get a handle to the dll
            // convert our inputted signature from chars to a byte array
            static auto sig2byte = [](const char* pattern) {
                // get the start and end of our pattern
                char* start = const_cast<char*>(pattern);
                char* end = const_cast<char*>(pattern) + strlen(pattern);

                // store our bytes into an array
                auto  bytes = std::vector<i32>{};

                // iterate through the characters
                for (char* current = start; current < end; ++current) {
                    if (*current == '?') {
                        ++current;
                        // check if the next char is also a wild card
                        if (*current == '?') {
                            ++current;
                        }
                        bytes.push_back(-1);
                    }
                    else
                        bytes.push_back(strtoul(current, &current, 16));
                }
                return bytes;
                };

            auto dos_header = reinterpret_cast<PIMAGE_DOS_HEADER>(handle);
            auto nt_header =
                reinterpret_cast<PIMAGE_NT_HEADERS>(reinterpret_cast<u8*>(handle) + dos_header->e_lfanew);

            DWORD image_size = nt_header->OptionalHeader.SizeOfImage;

            if (!image_size) // image is faulty
                return {};

            std::vector<i32> pattern_bytes = sig2byte(pattern);
            u8* scan = reinterpret_cast<u8*>(handle);

            const std::size_t size = pattern_bytes.size();
            const i32* data = pattern_bytes.data();

            if (size == 0 || size > image_size)
                return T{};

            // iterate through our image
            for (std::size_t i = 0; i <= image_size - size; ++i) {
                bool found = true;

                for (std::size_t j = 0; j < size; ++j) {
                    if (scan[i + j] != data[j] && data[j] != -1) {
                        found = false;
                        break;
                    }
                }

                if (found)
                    return reinterpret_cast<T>(scan + i + offset);
            }
        }
        return T();
    }
}