#include "FiveByFive_Game.h"
#include <algorithm>
#include <limits>

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col))
    {
        return false;
    }
    
    if (board[row][col] != '.')
    {
        return false;
    }
    board[row][col] = symbol;
    empty_cells--;
    n_moves++;
    return true;
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const
{
    if (n_moves >= 24)
    {
        int x_count = count_sequences('X');
        int o_count = count_sequences('O');
    
        return x_count == o_count;
    }
    return false;
}

int FiveByFiveBoard::count_sequences(char symbol) const
{
    int count = 0;

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == symbol)
            {
                
                if (j <= 2 
                    &&
                    board[i][j + 1] == symbol 
                    &&
                    board[i][j + 2] == symbol)
                {
                    count++;
                }

                
                if (i <= 2 
                    &&
                    board[i + 1][j] == symbol 
                    &&
                    board[i + 2][j] == symbol)
                {
                    count++;
                }

                
                if (i <= 2 && j <= 2 
                    &&
                    board[i + 1][j + 1] == symbol 
                    &&
                    board[i + 2][j + 2] == symbol)
                {
                    count++;
                }

                
                if (i <= 2 && j >= 2 
                    &&
                    board[i + 1][j - 1] == symbol 
                    &&
                    board[i + 2][j - 2] == symbol)
                {
                    count++;
                }
            }
        }
    }

    return count;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const
{
    if (n_moves < 24)
    {
    return false;
    }
    char symbol = player.get_symbol();
    int player_count = count_sequences(symbol);
    int opponent_count = count_sequences(symbol == 'X' ? 'O' : 'X');

    return player_count > opponent_count;

}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const
{
    if (n_moves < 24)
    {
        return false;
    }

    char symbol = player.get_symbol();
    int player_count = count_sequences(symbol);
    int opponent_count = count_sequences(symbol == 'X' ? 'O' : 'X');

    return player_count < opponent_count;   
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == '.')
            {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

// ==================== FiveByFiveAIPlayer ====================
std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const
{
    return std::make_unique<FiveByFiveBoard>(*this);
}
FiveByFiveAIPlayer::FiveByFiveAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

char FiveByFiveAIPlayer::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveAIPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing) const
{
    const char ai = this->symbol;
    const char opponent = opponent_symbol();

    auto evaluate = [&](const bgf::Board<char>& b) {
        const auto& matrix = b.get_board_matrix();

        int score = 0;
        int ai_sequences = 0;
        int opponent_sequences = 0;

        auto check = [&](char a, char c, char d) {
            if (a == ai && c == ai && d == ai)
                ai_sequences++;
            else if (a == opponent && c == opponent && d == opponent)
                opponent_sequences++;

            int ai_count = (a == ai) + (c == ai) + (d == ai);
            int op_count = (a == opponent) +
                           (c == opponent) + (d == opponent);

            if (op_count == 0)
                score += ai_count * ai_count;

            if (ai_count == 0)
                score -= op_count * op_count;
        };

        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {

                if (j <= 2)
                    check(matrix[i][j], matrix[i][j + 1],
                          matrix[i][j + 2]);

                if (i <= 2)
                    check(matrix[i][j], matrix[i + 1][j],
                          matrix[i + 2][j]);

                if (i <= 2 && j <= 2)
                    check(matrix[i][j], matrix[i + 1][j + 1],
                          matrix[i + 2][j + 2]);

                if (i <= 2 && j >= 2)
                    check(matrix[i][j], matrix[i + 1][j - 1],
                          matrix[i + 2][j - 2]);
            }
        }

        if (b.get_n_moves() >= 24)
            return (ai_sequences - opponent_sequences) * 1000;

        return score;
    };

    if (depth == 0 || sim_board.get_n_moves() >= 24)
        return evaluate(sim_board);

    char current_symbol = is_maximizing ? ai : opponent;

    auto moves = sim_board.get_valid_moves(current_symbol);

    if (moves.empty())
        return evaluate(sim_board);

    int best_score = is_maximizing
        ? std::numeric_limits<int>::min()
        : std::numeric_limits<int>::max();

    for (const auto& move : moves) {

        auto next_board = sim_board.clone();

        if (!next_board || !next_board->update_board(move))
            continue;

        int score = minimax(*next_board, depth - 1,
                            !is_maximizing);

        if (is_maximizing)
            best_score = std::max(best_score, score);
        else
            best_score = std::min(best_score, score);
    }

    return best_score;
}

std::optional<bgf::Move<char>>
FiveByFiveAIPlayer::choose_move()
{
    const bgf::Board<char>* current_board = this->get_board_ptr();

    if (!current_board)
        return std::nullopt;

    auto moves = current_board->get_valid_moves(this->symbol);

    if (moves.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move;

    for (const auto& move : moves) {

        auto sim_board = current_board->clone();

        if (!sim_board || !sim_board->update_board(move))
            continue;

        int score = minimax(*sim_board, 2, false);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== FiveByFiveUI ==========================

FiveByFiveUI::FiveByFiveUI()
    : bgf::ConsoleUI<char> (3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FiveByFiveAIPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> FiveByFiveUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

