#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Memory_XO.h"
#include "SUS.h"
#include "connect_4.h"
#include "numerical_XO.h"
#include "Pyramid_XO.h"
#include"FourByFour_XO.h"
#include <iostream>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_SUS() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSGame>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_memory_xo() {
    auto ui = std::make_shared<MyXOUI>();
    auto board = std::make_shared<MyXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_connect_4() {
    auto ui = std::make_shared<connect_4BoardConsoleUI>();
    auto board = std::make_shared<connect_4Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void Play_numericalXO(){
    auto board = std::make_shared<NumericalXO>();
    auto ui = std::make_shared<NumericalXOConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}
void play_pyramid_xo() {
    auto ui = std::make_shared<PyramidUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_4x4_xo() {
    auto ui = std::make_shared<FourByFourUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            <<"2.SUS\n"
            <<"3.Memory X-O (3x3)\n"
            <<"4.connect_4\n"
            <<"5.numerical_XO\n"
            <<"6.Pyramid X-O\n"
            <<"7.Four-by-Four X-O\n"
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
            play_xo();
            break;
        case 2:
            play_SUS();  
            break;  
        case 3:
            play_memory_xo();
            break;
        case 4:
            play_connect_4();
            break;   
        case 5:
            Play_numericalXO();
            break;
        case 6:
            play_pyramid_xo();
            break;
        case 7:
            play_4x4_xo();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}