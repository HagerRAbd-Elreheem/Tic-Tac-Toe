#include"Pyramid_XO.h"
#include <iostream>
#include <limits>
#include <vector>
#include <algorithm>
PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK) {
}
bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (x == 0 && (y== 0 || y == 1 || y ==3 || y == 4)) {
        return false;
    }
    if(x == 1 && (y== 0 || y == 4)) {
        return false;
    }
    board[x][y] = sym;
    ++n_moves;
    return true;
}
bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    board[x][y] = BLANK;
    --n_moves;
    return true;
}
bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    // Check rows
        if ((board[2][0] == s && board[2][1] == s && board[2][2] == s )||
           ( board[2][1] == s && board[2][2] == s && board[2][3] == s)||
           ( board[2][2] == s && board[2][3] == s && board[2][4] == s)||
           (board[1][1] == s && board[1][2] == s && board[1][3] == s)){
            return true;

    }
    // Check columns
        if (board[0][2] == s && board[1][2] == s && board[2][2] == s ) {
            return true;
        }
    
    // Check diagonals
    if ((board[0][2] == s && board[1][3] == s && board[2][4] == s ) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s )) {
        return true;
    }
    return false;
}
bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}
std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                if (i == 0 && (j== 0 || j == 1 || j ==3 || j == 4)) {
                    continue;
                }
                if(i == 1 && (j== 0 || j == 4)) {
                    continue;
                }
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

PyramidAIPlayer::PyramidAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char PyramidAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int PyramidAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> me("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Human", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(me))  return 10 - depth;
    if (sim_board.is_win(opp)) return depth - 10;
    if (sim_board.is_draw(me)) return 0;
    if (depth >= 9) return 0;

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

std::optional<bgf::Move<char>> PyramidAIPlayer::choose_move() {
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
PyramidUI::PyramidUI() : bgf::ConsoleUI<char>(3) {} 
std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    for (int i = 0; i < 2; ++i) {
        std::string label = (i == 0) ? "Player 1 (X)" : "Player 2 (O)";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        char symbol = (i == 0) ? 'X' : 'O';
        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<PyramidAIPlayer>(name, symbol); 
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    while (true) {
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";
        
        if (std::cin >> x >> y) {
            bool valid_pyramid_pos = true;
            if (x == 0 && (y == 0 || y == 1 || y == 3 || y == 4)) valid_pyramid_pos = false;
            if (x == 1 && (y == 0 || y == 4)) valid_pyramid_pos = false;

            if (x >= 0 && x < 3 && y >= 0 && y < 5 && valid_pyramid_pos) {
                return bgf::Move<char>(x, y, player.get_symbol());
            } else {
                std::cout << "Invalid position in the pyramid. Try again.\n";
            }
        } else {
            std::cout << "Invalid input. Please enter two integers.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}
void PyramidUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    std::cout << "\n";
    
    std::cout << "        " << matrix[0][2] << "\n";
    
    std::cout << "    " << matrix[1][1] << " | " << matrix[1][2] << " | " << matrix[1][3] << "\n";
    
    std::cout << matrix[2][0] << " | " << matrix[2][1] << " | " << matrix[2][2] 
              << " | " << matrix[2][3] << " | " << matrix[2][4] << "\n\n";
    
    std::cout << "Coordinates to play (Row, Col):\n";
    std::cout << "            (0,2)\n";
    std::cout << "      (1,1) (1,2) (1,3)\n";
    std::cout << "(2,0) (2,1) (2,2) (2,3) (2,4)\n\n";
}