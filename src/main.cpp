#include "CLI11.hpp"
#include "wib.hpp"
#include "crateid.hpp"
#include "sensors.hpp"

int main(int argc, char **argv) {
    CLI::App app;
    app.require_subcommand(1);

    wib::register_cli(app);
    crate::register_cli(app);
    sensor::register_cli(app);

    CLI11_PARSE(app, argc, argv);

    return 0;
}