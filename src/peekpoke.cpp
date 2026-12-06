#include "peekpoke.hpp"

#include <cstdint>
#include <fcntl.h>
#include <sys/mman.h>
#include <system_error>
#include <unistd.h>

namespace mem{
    uint32_t peek(uintptr_t addr) {
        int fd = open("/dev/mem", O_RDWR | O_SYNC);
        if (fd < 0) {
            throw std::system_error(
                errno, std::generic_category(), "Failed to open /dev/mem"
            );
        }

        const size_t page_size = sysconf(_SC_PAGESIZE);
        const uintptr_t page_addr = addr & ~(page_size - 1);
        const uintptr_t page_offset = addr - page_addr;

        void* ptr = mmap(
            nullptr,
            page_size,
            PROT_READ | PROT_WRITE,
            MAP_SHARED,
            fd,
            static_cast<off_t>(page_addr)
        );

        close(fd);

        if (ptr == MAP_FAILED) {
            throw std::system_error(
                errno, std::generic_category(), "mmap failed"
            );
        }

        auto* target = reinterpret_cast<volatile uint32_t*>(
            static_cast<char*>(ptr) + page_offset
        );
        uint32_t value = *target;

        munmap(ptr, page_size);

        return value;
    }

    void poke(uintptr_t addr, uint32_t val) {
        int fd = open("/dev/mem", O_RDWR | O_SYNC);
        if (fd < 0) {
            throw std::system_error(
                errno, std::generic_category(), "Failed to open /dev/mem"
            );
        }

        const size_t page_size = sysconf(_SC_PAGESIZE);
        const uintptr_t page_addr = addr & ~(page_size - 1);
        const uintptr_t page_offset = addr - page_addr;

        void* ptr = mmap(
            nullptr,
            page_size,
            PROT_READ | PROT_WRITE,
            MAP_SHARED,
            fd,
            static_cast<off_t>(page_addr)
        );

        close(fd);

        if (ptr == MAP_FAILED) {
            throw std::system_error(
                errno, std::generic_category(), "mmap failed"
            );
        }

        auto* target = reinterpret_cast<volatile uint32_t*>(
            static_cast<char*>(ptr) + page_offset
        );

        *target = val;
        munmap(ptr, page_size);
    }
}