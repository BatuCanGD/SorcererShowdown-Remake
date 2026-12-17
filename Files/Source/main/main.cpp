#include "../../Header/GameStation.hpp"
#include "../../Header/Utilities/Tests.hpp"
int main(int argc, char* argv[]) {
    Tests::callWantedTests(argc, argv);
    return 0;
    while(Game::run());
    return 0;
}