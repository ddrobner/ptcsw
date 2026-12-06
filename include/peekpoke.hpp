#pragma once

#include <cstdint>

namespace mem{
    uint32_t peek(uintptr_t addr);
    void poke(uintptr_t addr, uint32_t val);
}