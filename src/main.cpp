#include "CLI11.hpp"
#include "wib.hpp"
#include "crateid.hpp"
#include <iostream>
#include <format>

int main(int argc, char **argv) {
    CLI::App app;

    int wib_id = 0;
    app.add_option("-w, --wib-id", wib_id, "WIB Index") -> capture_default_str();

    CLI11_PARSE(app, argc, argv);
    std::cout << "WIB ID: " << wib_id << " WIB REG: " << std::format("{:08x}", wib::get_wib_reg(wib_id)) << std::endl;
    return 0;
}