#include "wib.hpp"

#include "i2c.hpp"
#include "CLI11.hpp"

#include <iostream>
#include <string>
#include <array>
#include <string_view>

namespace wib{
    int power_on(int wib_id, bool power_state){
        uint8_t reg = get_wib_reg(wib_id);

        try{
            I2CDevice i2c("/dev/i2c-1", 0x40);
            i2c.writeReg(reg, static_cast<uint8_t>(power_state));

            std::cout << "Power to WIB " << wib_id << " set to " << (power_state ? "on." : "off.") << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return 0;
        }
        return 0;
    };

    void register_cli(CLI::App& app) {
        auto* wib_cmd = app.add_subcommand("wib");
        wib_cmd->require_subcommand(1);

        auto* on_cmd = wib_cmd->add_subcommand("on");
        auto on_id = std::make_shared<int>(0);

        on_cmd->add_option("wib_id", *on_id, "WIB ID (0-5)")
        ->required()
        ->check(CLI::Range(0, 5));

        on_cmd->callback([on_id](){
            power_on(*on_id, true);
        });

        auto* off_cmd = wib_cmd->add_subcommand("off");
        auto off_id = std::make_shared<int>(0);

        off_cmd->add_option("wib_id", *off_id, "WIB ID (0-5)")
        ->required()
        ->check(CLI::Range(0,5));

        off_cmd->callback([off_id](){
            power_on(*off_id, false);
        });
    }
}