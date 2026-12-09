#include"FourByFour_XO.h"
#include <iostream>
#include <limits>
#include <vector>
#include <algorithm>

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    board[0][0]='O'; board[0][1]='X'; board[0][2]='O'; board[0][3]='X';
    board[3][0]='X'; board[3][1]='O'; board[3][2]='X'; board[3][3]='O';
    n_moves = 8;
}
bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    int to_x = move.get_x();
    int to_y = move.get_y();
    if(!move.has_origin())
    return false;

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    
    if (!in_bounds(to_x, to_y) || board[to_x][to_y] != BLANK) {
        return false; 
    }
    if (!in_bounds(from_x, from_y) || board[from_x][from_y] != move.get_symbol()) {
        return false; 
    }
    int diff_x = std::abs(to_x - from_x);
    int diff_y = std::abs(to_y - from_y);
    if(diff_x + diff_y != 1) {
        return false; 
    }
    board[from_x][from_y] = BLANK;
    board[to_x][to_y] = move.get_symbol();
    n_moves++;
    return true;    
}
    bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            
            if (j <= 1) {
                if (board[i][j] == symbol && board[i][j+1] == symbol && board[i][j+2] == symbol) {
                    return true;
                }
            }
            
            if (i <= 1) {
                if (board[i][j] == symbol && board[i+1][j] == symbol && board[i+2][j] == symbol) {
                    return true;
                }
            }
            
            if (i <= 1 && j <= 1) {
                if (board[i][j] == symbol && board[i+1][j+1] == symbol && board[i+2][j+2] == symbol) {
                    return true;
                }
            }
            
            if (i <= 1 && j >= 2) {
                if (board[i][j] == symbol && board[i+1][j-1] == symbol && board[i+2][j-2] == symbol) {
                    return true;
                }
            }
        }
    }
    return false; 
}
bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= 100 && !is_win(player);
}
bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    int to_x = move.get_x();
    int to_y = move.get_y();
    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    
    board[from_x][from_y] = move.get_symbol();
    board[to_x][to_y] = BLANK;
    
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}
std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;
    
    for (int from_x = 0; from_x < 4; ++from_x) {
        for (int from_y = 0; from_y < 4; ++from_y) {
            if (board[from_x][from_y] == symbol) {
                
                int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
                
                for (int d = 0; d < 4; ++d) {
                    int to_x = from_x + directions[d][0];
                    int to_y = from_y + directions[d][1];
                    
                    if (in_bounds(to_x, to_y) && board[to_x][to_y] == BLANK) {
                        valid_moves.emplace_back(to_x, to_y, symbol, from_x, from_y);
                    }
                }
            }
        }
    }
    return valid_moves;
}
FourByFourUI::FourByFourUI() : bgf::ConsoleUI<char>(4) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    for (int i = 0; i < 2; ++i) {
        std::string label = (i == 0) ? "Player 1 (X)" : "Player 2 (O)";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        char symbol = (i == 0) ? 'X' : 'O';

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<FourByFourAIPlayer>(name, symbol); 
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
        }
    }
    return players;
}
std::optional<bgf::Move<char>> FourByFourUI::get_human_move(const bgf::Player<char>& player) {
    int from_x, from_y, to_x, to_y;
    
    while (true) {
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter your move (from_x from_y to_x to_y): ";
        
        if (std::cin >> from_x >> from_y >> to_x >> to_y) {
            if (from_x >= 0 && from_x < 4 && from_y >= 0 && from_y < 4 &&
                to_x >= 0 && to_x < 4 && to_y >= 0 && to_y < 4) {
                
                return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
            } else {
                std::cout << "Coordinates out of bounds. Please enter values between 0 and 3.\n";
            }
        } else {
            std::cout << "Invalid input. Please enter 4 integers.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

// ==================== Smart AI ====================

FourByFourAIPlayer::FourByFourAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char FourByFourAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FourByFourAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> me("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Human", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(me))  return 10 - depth;
    if (sim_board.is_win(opp)) return depth - 10;
    
    if (sim_board.is_draw(me)) return 0; 

    if (depth >= 4) return 0; 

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

std::optional<bgf::Move<char>> FourByFourAIPlayer::choose_move() {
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
