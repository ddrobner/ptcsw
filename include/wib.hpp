#pragma once
#include <cstdint>
#include <array>

// forward declaration
namespace CLI {
    class App;
}

namespace wib {
    constexpr uint8_t get_wib_reg(int wib_id) {
        constexpr std::array<uint8_t, 6> kRegs = {
            0x10, 0x14, 0x18, 0x1c, 0x20, 0x24
        };
        if (wib_id >= 0 && wib_id < static_cast<int>(kRegs.size())) {
            return kRegs[wib_id];
        }
        return 0xfc;
    }

    int power_on(int wib_id, bool power_state);

    void register_cli(CLI::App& app);
}
