#include "FiveByFive_Game.h"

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
    if (n_moves < 24)
    {
        return false;
    }

    int x_count = count_sequences('X');
    int o_count = count_sequences('O');

    return x_count == o_count;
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
    char symbol = player.get_symbol();
    int player_count = count_sequences(symbol);
    int opponent_count = count_sequences(symbol == 'X' ? 'O' : 'X');
    if (n_moves < 24)
    {
    return false;
    }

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


