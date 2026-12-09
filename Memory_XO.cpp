#include "Memory_XO.h"
#include <iostream>
#include <limits>

MemoryBoard::MemoryBoard () : bgf::Board<char> (3,3,BLANK)
{
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false; 
    }
    board[x][y] = move.get_symbol();
    n_moves++;
    return true;   
}
bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    for (int i = 0; i < rows; ++i) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
            return true;
        }
    }
    for (int j = 0; j < columns; ++j) {
        if (board[0][j] == symbol && board[1][j] == symbol && board[2][j] == symbol) {
            return true;
        }
    }
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) {
        return true;
    }
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) {
        return true;
    }
    return false;
}
bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}
MemoryUI::MemoryUI() : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    
    for (int i = 0; i < 2; ++i) {
        std::string label = (i == 0) ? "Player 1" : "Player 2";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        char symbol = (i == 0) ? 'X' : 'O';
        
        if (type == bgf::PlayerType::RANDOM ) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        } 
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<MemoryAIPlayer>(name, symbol);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
        }
    }
    return players;
}
std::optional<bgf::Move<char>> MemoryUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    
    while (true) {
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";
        
        if (std::cin >> x >> y) {
            if (x >= 0 && x < 3 && y >= 0 && y < 3) {
                return bgf::Move<char>(x, y, player.get_symbol());
            } else {
                std::cout << "Move out of bounds. Please enter values between 0 and 2.\n";
            }
        } else {
            std::cout << "Invalid input. Please enter two integers.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}
bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    
    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    
    board[x][y] = BLANK;
    n_moves--;
    return true;
}
// function خاصة بلعبة memory tic-tac-toe
std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    // بناخد نسخة من البورد الحقيقي
    std::vector<std::vector<char>> display_board = board; 
// بنخبي الرموز 
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (display_board[i][j] != BLANK) {
                display_board[i][j] = '?'; 
            }
        }
    }
    
    return display_board;
}
///////////////////////////////////// smart ai /////////////////////////////////////
std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    // اكتبي الكود هنا 
    return std::make_unique<MemoryBoard>(*this);
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    // اكتبي الكود هنا 
    std::vector<bgf::Move<char>> valid_moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                valid_moves.emplace_back(i, j, symbol);
            }
        }
    }
    return valid_moves;
}


MemoryAIPlayer::MemoryAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char MemoryAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int MemoryAIPlayer::minimax(bgf::Board<char>& b, int depth, bool maximizing) const {
    bgf::Player<char> me("me", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("opp", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (b.is_win(me))  return 10 - depth;
    if (b.is_win(opp)) return depth - 10;
    if (b.is_draw(me)) return 0;

    char turn = maximizing ? symbol : opponent_symbol();
    auto moves = b.get_valid_moves(turn);
    if (moves.empty()) return 0;

    int best = maximizing ? std::numeric_limits<int>::min()
                          : std::numeric_limits<int>::max();
    for (const auto& m : moves) {
        b.update_board(m);
        int score = minimax(b, depth + 1, !maximizing);
        b.undo_move(m);
        best = maximizing ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<char>> MemoryAIPlayer::choose_move() {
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