#pragma once

#include <cstdint>
#include <string>

namespace crate {

    void set_level_translator(bool state);
    uint32_t get_crate_id();
    std::string crate_id_display(uint32_t crate_id);

}