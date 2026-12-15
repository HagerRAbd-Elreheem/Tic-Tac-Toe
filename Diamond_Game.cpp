#include "Diamond_Game.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>



DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, INVALID_CELL) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_diamond_cell(r, c)) {
                board[r][c] = BLANK;
            }
        }
    }
}

bool DiamondBoard::is_diamond_cell(int r, int c) const {
    return std::abs(r - 3) + std::abs(c - 3) <= 3;
}

std::vector<std::vector<std::pair<int, int>>> DiamondBoard::get_lines_of_length(char symbol, int target_len) const {
    std::vector<std::vector<std::pair<int, int>>> lines;
    
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;

            for (int d = 0; d < 4; ++d) {
                int prev_r = r - dr[d];
                int prev_c = c - dc[d];
                if (in_bounds(prev_r, prev_c) && board[prev_r][prev_c] == symbol) {
                    continue;
                }

                std::vector<std::pair<int, int>> segment;
                int cr = r, cc = c;
                while (in_bounds(cr, cc) && board[cr][cc] == symbol) {
                    segment.emplace_back(cr, cc);
                    cr += dr[d];
                    cc += dc[d];
                }

                if (static_cast<int>(segment.size()) >= target_len) {
                    for (size_t start = 0; start + target_len <= segment.size(); ++start) {
                        std::vector<std::pair<int, int>> sub(
                            segment.begin() + start,
                            segment.begin() + start + target_len
                        );
                        sub.emplace_back(d, -1);
                        lines.push_back(std::move(sub));
                    }
                }
            }
        }
    }
    return lines;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || !is_diamond_cell(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}


bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    auto lines3 = get_lines_of_length(sym, 3);
    auto lines4 = get_lines_of_length(sym, 4);

    if (lines3.empty() || lines4.empty()) return false;

    for (const auto& l3 : lines3) {
        int dir3 = l3.back().first;
        for (const auto& l4 : lines4) {
            int dir4 = l4.back().first;
            if (dir3 != dir4) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_lose(const bgf::Player<char>& player) const {
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == VALID_CELLS_COUNT && !is_win(player);
}

int DiamondBoard::evaluate_position(char ai_sym, char opp_sym) const {
    int ai_score = 0;
    int opp_score = 0;

    ai_score += static_cast<int>(get_lines_of_length(ai_sym, 4).size()) * 45;
    ai_score += static_cast<int>(get_lines_of_length(ai_sym, 3).size()) * 16;
    ai_score += static_cast<int>(get_lines_of_length(ai_sym, 2).size()) * 4;

    opp_score += static_cast<int>(get_lines_of_length(opp_sym, 4).size()) * 50;
    opp_score += static_cast<int>(get_lines_of_length(opp_sym, 3).size()) * 18;
    opp_score += static_cast<int>(get_lines_of_length(opp_sym, 2).size()) * 4;

    if (board[3][3] == ai_sym) ai_score += 8;
    else if (board[3][3] == opp_sym) opp_score += 8;

    return ai_score - opp_score;
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(VALID_CELLS_COUNT - n_moves);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

//AI

DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondAIPlayer::minimax(DiamondBoard& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 1000 - depth * 10;
    if (sim_board.is_win(opp_probe)) return depth * 10 - 1000;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= MAX_DEPTH) {
        return sim_board.evaluate_position(this->symbol, opponent_symbol());
    }

    if (is_maximizing) {
        int max_eval = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int eval = minimax(sim_board, depth + 1, alpha, beta, false);
            sim_board.undo_move(move);

            max_eval = std::max(max_eval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break;
        }
        return max_eval;
    }
    else {
        int min_eval = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            int eval = minimax(sim_board, depth + 1, alpha, beta, true);
            sim_board.undo_move(move);

            min_eval = std::min(min_eval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return min_eval;
    }
}

std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> cloned = board->clone();
    auto* sim_board = dynamic_cast<DiamondBoard*>(cloned.get());
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// UI 

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 6, inside the diamond): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}