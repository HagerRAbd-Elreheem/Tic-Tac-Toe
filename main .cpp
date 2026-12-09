#include "BoardGame_Framework.h"
#include "SUS.h"
#include "connect_4.h"
#include "FourByFour_XO.h"
#include "Pyramid_XO.h"
#include "numerical_XO.h"
#include "Memory_XO.h"
#include <iostream>

void Play_SUS() {
    auto board = std::make_shared<SUSGame>();
    auto ui = std::make_shared<SUSConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Play_Connect4() {
    auto board = std::make_shared<connect_4Board>();
    auto ui = std::make_shared<connect_4BoardConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Play_FourByFourXO() {
    auto board = std::make_shared<FourByFourBoard>();
    auto ui = std::make_shared<FourByFourUI>();
    auto players = ui->setup_players(); 
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Play_PyramidXO() {
    auto board = std::make_shared<PyramidBoard>();
    auto ui = std::make_shared<PyramidUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Play_numericalXO(){
    auto board = std::make_shared<NumericalXO>();
    auto ui = std::make_shared<NumericalXOConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}
void Play_MemoryXO() {
    auto board = std::make_shared<MemoryBoard>();
    auto ui = std::make_shared<MemoryUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            <<"1. SUS Game\n"
            <<"2. Connect 4\n"
            <<"3. Four By Four X-O\n"
            <<"4. Pyramid X-O\n"
            <<"5. numerical_XO\n"
            <<"6. Memory X-O (3x3)\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            Play_SUS();
            break;
        case 2:
            Play_Connect4();
            break;
        case 3:
            Play_FourByFourXO();
            break;
        case 4:
            Play_PyramidXO();   
            break;
        case 5:
            Play_numericalXO();
            break;
        case 6:
            Play_MemoryXO();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}