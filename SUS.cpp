#include "SUS.h"
#include <algorithm>
#include <iostream>
#include <limits>

SUSGame::SUSGame()
    : bgf::Board<char>(3, 3, BLANK) {
}
int SUSGame:: countSUS() const {
    int count = 0;
    for ( int i=0;i<3;++i){
        if(board[i][0] == 'S'&& board[i][1] == 'U'&& board[i][2] == 'S'){
            count++;
        }
    }
    for( int j=0; j<3 ; ++j){
        if(board[0][j] == 'S' && board[1][j] == 'U' && board[2][j] == 'S'){
            count++;
        }
    }
    if(board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S'){
        count++;
    }
    if(board[0][2] =='S' && board[1][1]=='U' && board[2][0]=='S'){
        count++;
    }
    return count;
}

int SUSGame :: get_score(char sym) const {
    return sym =='S' ? score_s : score_u;
}

bool SUSGame ::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

   int before = countSUS();
   board[x][y] = sym;
   ++n_moves;
   int gained = countSUS() - before;
   if (sym =='S') score_s += gained;
   else score_s += gained;
   return true;
}
bool SUSGame::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    int before = countSUS();
    char sym = board[x][y];
    board[x][y] = BLANK;
    --n_moves;
    int lost = before - countSUS();
    if (sym == 'S') score_s -= lost;
    else score_u -= lost;
    return true;
}
bool SUSGame::is_win(const bgf::Player<char>& player) const {
    if (n_moves< 9) return false;
    char me = player.get_symbol();
    char other = (me =='S') ? 'U' : 'S';
    return get_score(me)> get_score(other);
}
bool SUSGame::is_lose(const bgf::Player<char>& player) const {
    if (n_moves< 9) return false;
    char me = player.get_symbol();
    char other = (me== 'S') ? 'U' : 'S';
    return get_score(me)< get_score(other);
}
bool SUSGame::is_draw(const bgf::Player<char>& player) const {
    return n_moves== 9 && score_s== score_u;
}
std::unique_ptr<bgf::Board<char>> SUSGame::clone() const {
    return std::make_unique<SUSGame>(*this);
}

std::vector<bgf::Move<char>> SUSGame::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i= 0; i<rows; ++i) {
        for (int j= 0; j<columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i,j, symbol);
            }
        }
    }
    return moves;
}




SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char SUSMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}
int SUSMinimaxPlayer::minimax(SUSGame& sim_board, bool is_maximizing) const {
    if (sim_board.get_n_moves() == 9) {
        return sim_board.get_score(this->symbol) - sim_board.get_score(opponent_symbol());
    }
    char turn = is_maximizing ? this->symbol : opponent_symbol();
    int best_score = is_maximizing ? std::numeric_limits<int>::min()
                                   : std::numeric_limits<int>::max();

    for (const auto& move : sim_board.get_valid_moves(turn)) {
        sim_board.update_board(move);
        int score = minimax(sim_board, !is_maximizing);
        sim_board.undo_move(move);

        if (is_maximizing) best_score = std::max(best_score, score);
        else best_score = std::min(best_score, score);
    }
    return best_score;
}
std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> cloned = board->clone();
    SUSGame* sim_board = dynamic_cast<SUSGame*>(cloned.get());
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}
SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<SUSMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}



std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout <<"\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}



