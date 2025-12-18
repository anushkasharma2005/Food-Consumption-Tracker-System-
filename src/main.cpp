#include <iostream>
#include "cli/cli_manager.hpp"

int main() {
    CLIManager cliManager;
    cliManager.initialize();
    cliManager.run();
    return 0;
}