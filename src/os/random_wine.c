// SPDX-License-Identifier: MIT
#include <windows.h>
#include <winternl.h>
#include <string.h>

#include "my_cpuid.h"
#include "debug.h"
#include "build_info.h"

// Wine fills SystemInterruptInformation with random bytes from the host, this is where its RtlGenRandom gets them
uint64_t get_random64(void)
{
    static volatile ULONG cached_size;
    ULONG size = cached_size;
    uint64_t ret = 0;
    if (!size) {
        NtQuerySystemInformation(SystemInterruptInformation, NULL, 0, &size);
        cached_size = size;
    }
    if (size >= sizeof(ret)) {
        uint8_t buffer[size];
        if (!NtQuerySystemInformation(SystemInterruptInformation, buffer, size, NULL))
            memcpy(&ret, buffer, sizeof(ret));
    }
    return ret;
}

uint32_t get_random32(void)
{
    return (uint32_t)get_random64();
}
