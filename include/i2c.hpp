#pragma once
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <cstdint>
#include <stdexcept>
#include <string>

class I2CDevice {
public:
    I2CDevice(const std::string& bus, uint8_t address) {
        fd_ = open(bus.c_str(), O_RDWR);
        if (fd_ < 0) throw std::runtime_error("Failed to open I2C bus");
        if (ioctl(fd_, I2C_SLAVE, address) < 0) {
            close(fd_);
            throw std::runtime_error("Failed to connect to I2C device");
        }
    }

    ~I2CDevice() {
        if (fd_ >= 0) close(fd_);
    }

    void writeReg(uint8_t reg, uint8_t value) {
        uint8_t buf[2] = {reg, value};
        if (write(fd_, buf, 2) != 2) throw std::runtime_error("I2C write failed");
    }

    uint8_t readReg(uint8_t reg) {
        if (write(fd_, &reg, 1) != 1) throw std::runtime_error("I2C register select failed");
        uint8_t val = 0;
        if (read(fd_, &val, 1) != 1) throw std::runtime_error("I2C read failed");
        return val;
    }

    int16_t readReg16(uint8_t reg) {
        if (write(fd_, &reg, 1) != 1) throw std::runtime_error("I2C register select failed");
        uint8_t buf[2] = {0};
        if (read(fd_, buf, 2) != 2) throw std::runtime_error("I2C 16-bit read failed");
        return static_cast<int16_t>((buf[0] << 8) | buf[1]);
    }


private:
    int fd_ = -1;
};
