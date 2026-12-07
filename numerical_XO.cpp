#include"numerical_XO.h"
#include <algorithm>
#include <iostream>
#include <limits>
NumericalXO::NumericalXO()
    : bgf::Board<int>(3, 3, BLANK) {
}
bool NumericalXO::update_board(const bgf::Move<int>& move) {
    int x= move.get_x();
    int y= move.get_y();
    int num= move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || is_number_used(num)) {
        return false;
    }

    board[x][y] = num;
    ++n_moves;
    return true;
}
bool NumericalXO::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    board[x][y] = BLANK;
    --n_moves;
    return true;
}
bool NumericalXO::is_win(const bgf::Player<int>& player) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK &&
            (board[i][0] + board[i][1] + board[i][2] == 15)) {
            return true;
        }
        if (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK &&
            (board[0][i] + board[1][i] + board[2][i] == 15)) {
            return true;
        }
    }
    if (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK &&
        (board[0][0] + board[1][1] + board[2][2] == 15)) {
        return true;
    }
    if (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK &&
        (board[0][2] + board[1][1] + board[2][0] == 15)) {
        return true;
    }
    return false;
}
bool NumericalXO::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}
std::unique_ptr<bgf::Board<int>> NumericalXO::clone() const {
    return std::make_unique<NumericalXO>(*this);
}
bool NumericalXO::is_number_used(int num) const {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == num) return true;
        }
    }
    return false;
}
std::vector<bgf::Move<int>> NumericalXO::get_valid_moves(int player_id) const {
    std::vector<bgf::Move<int>> moves;
    std::vector<int> available_numbers;
    if (player_id == 1) {
        available_numbers = {1, 3, 5, 7, 9};
    } else {
        available_numbers = {2, 4, 6, 8};
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (int num : available_numbers) {
                    if (!is_number_used(num)) {
                        moves.emplace_back(i, j, num);
                    }
                }
            }
        }
    }
    return moves;
}
//                     smart ai 

NumericalAIMinimaxPlayer::NumericalAIMinimaxPlayer(std::string name, int player_id)
    : bgf::Player<int>(std::move(name), player_id, bgf::PlayerType::AI) {
}

int NumericalAIMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 1) ? 2 : 1;
}

int NumericalAIMinimaxPlayer::minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<int> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    int opp_id = opponent_symbol();
    bgf::Player<int> opp_probe("Opponent", opp_id, bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe) || depth >= 4) return 0;

    int current_player_id = is_maximizing ? this->symbol : opp_id;
    std::vector<bgf::Move<int>> candidates = sim_board.get_valid_moves(current_player_id);

    if (candidates.empty()) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : candidates) {
            if (sim_board.update_board(move)) {
                best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
                sim_board.undo_move(move);
            }
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : candidates) {
            if (sim_board.update_board(move)) {
                best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
                sim_board.undo_move(move);
            }
        }
        return best_score;
    }
} 

std::optional<bgf::Move<int>> NumericalAIMinimaxPlayer::choose_move() {
    const bgf::Board<int>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<int>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<int>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<int>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        if (sim_board->update_board(move)) {
            int score = minimax(*sim_board, 0, false);
            sim_board->undo_move(move);

            if (score > best_score) {
                best_score = score;
                best_move = move;
            }
        }
    }

    return best_move;
}

//                      ui

NumericalXOConsoleUI::NumericalXOConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalXOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int player_id, const std::string& numbers_desc) 
        -> std::shared_ptr<bgf::Player<int>> {
        
        std::string name = prompt_player_name(label + " (Plays with " + numbers_desc + ")");
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, player_id);
        case bgf::PlayerType::AI:
            return std::make_shared<NumericalAIMinimaxPlayer>(name, player_id);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, player_id, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1", 1, "Odd numbers: 1, 3, 5, 7, 9"),
        create_player("Player 2", 2, "Even numbers: 2, 4, 6, 8")
    };
}

std::optional<bgf::Move<int>> NumericalXOConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, num;
    int id = player.get_symbol(); 
    while (true) {
        std::cout << player.get_name() << " Turn (" 
                  << (id == 1 ? "Odd numbers only: 1, 3, 5, 7, 9" : "Even numbers only: 2, 4, 6, 8") << "):\n";
        
        std::cout << "Enter row (0-2), col (0-2), and your number: ";

        if (!(std::cin >> x >> y >> num)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input Please enter three numbers\n";
            continue;
        }

        if (x < 0 || x > 2 || y < 0 || y > 2) {
            std::cout << "Error: Row and column must be between 0 and 2\n";
            continue;
        }
        if (id == 1 && (num != 1 && num != 3 && num != 5 && num != 7 && num != 9)) {
            std::cout << "Error: Player 1 must choose ODD number (1, 3, 5, 7, 9)\n";
            continue;
        }
        if (id == 2 && (num != 2 && num != 4 && num != 6 && num != 8)) {
            std::cout << "Error: Player 2 must choose EVEN number (2, 4, 6, 8)\n";
            continue;
        }
        return bgf::Move<int>(x, y, num);
    }
}