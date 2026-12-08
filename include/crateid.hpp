#pragma once

#include <cstdint>
#include <string>

// forward declaration
namespace CLI {
    class App;
}

namespace crate {

    void set_level_translator(bool state);
    uint32_t get_crate_id();
    std::string crate_id_display(uint32_t crate_id);

    void register_cli(CLI::App &app);

}