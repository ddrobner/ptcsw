#include "crateid.hpp"

#include "CLI11.hpp"
#include "peekpoke.hpp"
#include <cstdint>
#include <string>
#include <iostream>

namespace crate {
    
    void set_level_translator(bool state) {
        if (state) {
            mem::poke(0x80020000, 0x00800201);
        } else {
            mem::poke(0x80020000, 0x00000201);
        }
    }

    uint32_t get_crate_id() {
        set_level_translator(true);
        return mem::peek(0x8002010C);
        set_level_translator(false);
    }

    std::string crate_id_display(uint32_t crate_id) {
        uint8_t raw_byte = (crate_id >> 24) & 0xFF;

        uint8_t inv_byte = ~raw_byte;

        std::string binary_str = "";
        for (int i = 7; i >= 0; --i) {
            int bit = (inv_byte >> i) & 1;
            binary_str += (bit ? '1' : '0');
        }

        return binary_str;
    }



    void register_cli(CLI::App &app){
        auto* crateid_cmd = app.add_subcommand("crateid");
        crateid_cmd->require_subcommand(1);

        //TODO: do we want to return this from the program somehow?
        auto* read_cmd = crateid_cmd->add_subcommand("read");
        read_cmd->callback([]() -> void {
            std::cout << 255 - (get_crate_id() >> 24) << std::endl;
        });

        auto* display_cmd = crateid_cmd->add_subcommand("display");
        display_cmd->callback([]() -> void {
            std::cout << "Dip Switch Positions: " << crate_id_display(get_crate_id()) << std::endl;
        });
    }
}