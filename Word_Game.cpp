#include "Word_Game.h"

#include <fstream>
#include <string>
using namespace std;

bool WordBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
    {
    return false;
    }

    if (get_cell(x, y) != '.')
    {
    return false;
    }

    board[x][y] = symbol;
    n_moves++;
    return true;

}


bool WordBoard::is_win(const bgf::Player<char>& player) const
{
    ifstream file("dic.txt");
    string dict_word;

    
    for (int i = 0; i < 3; i++)
    {
        string word;

        for (int j = 0; j < 3; j++)
        {
            word += board[i][j];
        }

        while (file >> dict_word)
        {
            if (word == dict_word)
            {
                return true;
            }
        }

        file.clear();
        file.seekg(0);
    }

    
    for (int i = 0; i < 3; i++)
    {
        string word;

        for (int j = 0; j < 3; j++)
        {
            word += board[j][i];
        }

        while (file >> dict_word)
        {
            if (word == dict_word)
            {
                return true;
            }
        }

        file.clear();
        file.seekg(0);
    }

    
    string word;

    for (int i = 0; i < 3; i++)
    {
        word += board[i][i];
    }

    while (file >> dict_word)
    {
        if (word == dict_word)
        {
            return true;
        }
    }

    file.clear();
    file.seekg(0);

    
    word = "";

    for (int i = 0; i < 3; i++)
    {
        word += board[i][2 - i];
    }

    while (file >> dict_word)
    {
        if (word == dict_word)
        {
            return true;
        }
    }

    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const
{
    return (n_moves == rows * columns && !is_win(player));
}