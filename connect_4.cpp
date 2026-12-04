#include "connect_4.h"
#include <algorithm>
#include <iostream>
#include <limits>
connect_4Board::connect_4Board()
    : bgf::Board<char>(6, 7, BLANK) {
}
int connect_4Board::get_lowest_available_row(int col) const {
    for (int row = rows - 1; row >= 0; --row) {
        if (board[row][col] == BLANK) {
            return row;
        }
    }
    return -1; // Column is full
}
bool connect_4Board::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(0, col)) {
        return false; // Invalid column 
    }

    int row = get_lowest_available_row(col);
    if (row == -1) {
        return false; // Column is full
    }

    board[row][col] = sym;
    ++n_moves;
    return true;
}
bool connect_4Board::undo_move(const bgf::Move<char>& move){
    int col = move.get_y();
    for (int i = 0; i< rows; ++i) {
        if (board[i][col] != ' ') {
            board[i][col] = ' ';
            n_moves--;
            return true;
        }
    }
    return false;
}
std::vector<bgf::Move<char>> connect_4Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;
    for (int j = 0; j < columns; ++j) {
        if (board[0][j] == ' ') {
            valid_moves.emplace_back(0, j, symbol);
        }
    }
    return valid_moves;
}
std::unique_ptr<bgf::Board<char>> connect_4Board::clone() const {
    return std::make_unique<connect_4Board>(*this);
}
bool connect_4Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == s) {
                //  horizontal
                if (j <= columns - 4 && board[i][j + 1] == s && board[i][j + 2] == s && board[i][j + 3] == s) {
                    return true;
                }
                // vertical
                if (i <= rows - 4 && board[i + 1][j] == s && board[i + 2][j] == s && board[i + 3][j] == s) {
                    return true;
                }
                //  diagonal 
                if (i <= rows - 4 && j <= columns - 4 && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s && board[i + 3][j + 3] == s) {
                    return true;
                }
                //  - diagonal 
                if (i >= 3 && j <= columns - 4 && board[i - 1][j + 1] == s && board[i - 2][j + 2] == s && board[i - 3][j + 3] == s) {
                    return true;
                }
            }
        }
    }
    return false;
}
bool connect_4Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows*columns && !is_win(player);
}
connect_4MinimaxPlayer::connect_4MinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}
char connect_4MinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}
int connect_4MinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(get_name(), get_symbol(), bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe))  return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe) || depth == 4) return 0;
    char turn = is_maximizing ? symbol : opponent_symbol();
    auto moves = sim_board.get_valid_moves(turn);
    if (moves.empty()) return 0;

    int best = is_maximizing ? std::numeric_limits<int>::min()
                          : std::numeric_limits<int>::max();
                          
    for (const auto& m : moves) {
        sim_board.update_board(m);
        int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(m);
        best = is_maximizing ? std::max(best, score) : std::min(best, score);
    }
    return best;
}
std::optional<bgf::Move<char>> connect_4MinimaxPlayer::choose_move() {
    const bgf::Board<char>* real = get_board_ptr();
    if (!real) return std::nullopt;

    auto sim = real->clone();
    if (!sim) return std::nullopt;

    auto moves = sim->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move;
    
    for (const auto& m : moves) {
        sim->update_board(m);
        int score = minimax(*sim, 1, false);
        sim->undo_move(m);
        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}
connect_4BoardConsoleUI::connect_4BoardConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> connect_4BoardConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    
    for (int i = 0; i < 2; ++i) {
        std::string label = (i == 0) ? "Player 1" : "Player 2";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        char symbol = (i == 0) ? 'X' : 'O';
        
        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        } 
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<connect_4MinimaxPlayer>(name, symbol);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
        }
    }
    return players;
}
std::optional<bgf::Move<char>> connect_4BoardConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    while (true) {
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter column (0 to 6): ";
        if (std::cin >> col) {
            if (col >= 0 && col < 7) {
                return bgf::Move<char>(0, col, player.get_symbol());
            } else {
                std::cout << "Invalid column! Please enter a value between 0 and 6.\n";
            }
        } else {
            std::cout << "Invalid input. Please enter an integer.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}