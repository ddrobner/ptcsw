#include "sensors.hpp"

#include "i2c.hpp"
#include "CLI11.hpp"

#include <vector>
#include <iostream>

namespace sensor {
    constexpr const char* I2C_BUS = "/dev/i2c-5";
    constexpr double TMP117_RESOLUTION = 0.0078125;
    constexpr uint8_t TEMP_RESULT_REG = 0x00;
    static const std::vector<uint8_t> sensor_addrs = {0x48, 0x49, 0x4A, 0x4B};
    
        
    double read_temp(uint8_t addr) {
        I2CDevice dev(I2C_BUS, addr);
        int16_t raw = dev.readReg16(TEMP_RESULT_REG);
        return raw * TMP117_RESOLUTION;
    }

    void display_temps() {
        std::cout << " Address   | Temperature (°C) | Status  \n";
        std::cout << "-----------+------------------+---------\n";
        for (uint8_t addr : sensor_addrs) {
            std::cout << " 0x" << std::hex << std::uppercase << std::setw(2) 
                  << std::setfill('0') << static_cast<int>(addr) << std::dec << "     | ";
            try {
                double temp = read_temp(addr);
                std::cout << std::setfill(' ') << std::fixed << std::setprecision(4) 
                        << std::setw(12) << temp << "     | OK\n";
            } catch (const std::exception& e) {
                std::cout << std::setfill(' ') << std::setw(12) << "---" 
                        << "     | FAILED\n";
            }
        }
    }

    void register_cli(CLI::App& app) {
        auto* sensors_cmd = app.add_subcommand("sensors");
        sensors_cmd->require_subcommand(1);

        auto* temp_cmd = sensors_cmd->add_subcommand("temp");
        temp_cmd->require_subcommand(1);

        auto* temp_display_cmd = temp_cmd->add_subcommand("display");
        temp_display_cmd->callback([]() -> void {
            display_temps();
        });

        auto* temp_read_cmd = temp_cmd->add_subcommand("read");
        auto temp_sensor = std::make_shared<uint8_t>(0);

        temp_read_cmd->add_option("sensor", *temp_sensor, "Sensor Address")
        ->required()
        ->check(CLI::IsMember(sensor_addrs));

        temp_read_cmd->callback([temp_sensor]() -> void {
            std::cout << read_temp(*temp_sensor) << std::endl;
        });
    }
}