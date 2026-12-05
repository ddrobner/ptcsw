#include "wib.hpp"

#include "i2c.hpp"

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
}