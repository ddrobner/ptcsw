#pragma once

#include <cstdint>

//forward declaration
namespace CLI {
    class App;
}

namespace sensor {
    double read_temp(uint8_t addr);
    void register_cli(CLI::App& app);
}