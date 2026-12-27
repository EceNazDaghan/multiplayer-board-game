#include "Benchmark.h"
#include "GameManager.h"
#include "InputUtils.h"
#include <climits>
#include <iostream>
#include <new>
#include <string>

namespace {
void menu() {
    std::cout << "\n====================================================\n"
                 "       MULTIPLAYER BOARD GAME MANAGER\n"
                 "       COMP 2233 - PROJECT #34\n"
                 "====================================================\n"
                 "1. Add Player\n2. Remove Player\n3. Search Player\n4. Display Active Players\n"
                 "5. Start/Resume Automatic Game\n6. Start/Resume Manual Dice Game\n"
                 "7. View Elimination History\n8. View Champion\n9. Run Demonstration Scenario\n"
                 "10. Run Performance Benchmark\n11. Reset Game\n0. Exit\n";
}
bool gameplay(GameManager& game, bool manual) {
    if (game.getState() == GameState::Completed) {
        std::cout << "Game already completed. Reset to start a new game.\n";
        game.results(std::cout); return true;
    }
    if (game.active().empty()) { std::cout << "Add at least one player.\n"; return true; }
    int mode = 1;
    if (!manual && !InputUtils::readInteger(std::cin, std::cout,
        "Automatic mode: 1=complete, 2=step by step: ", 1, 2, mode)) return false;
    if (game.getState() == GameState::Setup) game.start();
    while (game.getState() == GameState::Running) {
        int dice;
        if (manual) {
            if (!InputUtils::readInteger(std::cin, std::cout, "Dice (1-6, 0=pause): ", 0, 6, dice)) return false;
            if (!dice) return true;
        } else {
            if (mode == 2) {
                int proceed;
                if (!InputUtils::readInteger(std::cin, std::cout, "1=roll, 0=pause: ", 0, 1, proceed)) return false;
                if (!proceed) return true;
            }
            dice = game.rollDice();
        }
        game.playRound(dice, &std::cout);
    }
    game.results(std::cout); return true;
}
}
int main(int argc, char* argv[]) {
    try {
        if (argc == 2 && std::string(argv[1]) == "--demo") { runDemonstration(std::cout); return 0; }
        if (argc >= 2 && std::string(argv[1]) == "--benchmark") {
            runBenchmark(argc >= 3 ? argv[2] : "docs/benchmark_results.csv", std::cout); return 0;
        }
        if (argc > 1) { std::cerr << "Usage: board_game [--demo | --benchmark [csv-path]]\n"; return 1; }
        GameManager game;
        int choice;
        while (true) {
            menu();
            if (!InputUtils::readInteger(std::cin, std::cout, "Choice: ", 0, 11, choice) || choice == 0) break;
            try {
                if (choice == 1) {
                    std::string name;
                    std::cout << "Player name (1-80 bytes): ";
                    if (!std::getline(std::cin, name)) break;
                    const int id = game.addPlayer(name);
                    std::cout << "Added player ID " << id << '\n';
                } else if (choice == 2 || choice == 3) {
                    int id;
                    if (!InputUtils::readInteger(std::cin, std::cout, "Player ID: ", 1, INT_MAX, id)) break;
                    if (choice == 2) std::cout << (game.removePlayer(id) ? "Player removed.\n" : "ID not found.\n");
                    else {
                        const auto* player = game.active().search(id);
                        if (player) std::cout << "Found: " << player->name << " (#" << id << ")\n";
                        else std::cout << "ID not found.\n";
                    }
                } else if (choice == 4) {
                    std::cout << "Active order (from current):\n"; game.active().display(std::cout);
                } else if (choice == 5 || choice == 6) {
                    if (!gameplay(game, choice == 6)) break;
                } else if (choice == 7) game.eliminations().display(std::cout);
                else if (choice == 8) game.results(std::cout);
                else if (choice == 9) runDemonstration(std::cout);
                else if (choice == 10) runBenchmark("docs/benchmark_results.csv", std::cout);
                else if (choice == 11) { game.reset(); std::cout << "New empty setup; history and champion cleared.\n"; }
            } catch (const std::bad_alloc&) { throw; }
              catch (const std::exception& error) { std::cout << "Error: " << error.what() << '\n'; }
        }
        std::cout << "Goodbye.\n";
    } catch (const std::exception& error) {
        std::cerr << "Fatal: " << error.what() << '\n'; return 1;
    }
    return 0;
}
