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

// ===================== AI PLAYER (addition) =====================
#include <set>
#include <algorithm>

WordAI::WordAI(const string& dic_file)
{
    ifstream file(dic_file);
    string w;
    set<char> used;
    while (file >> w)
    {
        if (w.size() == 3)
        {
            words.insert(w);
            for (char c : w) used.insert(c);
        }
    }
    letters.assign(used.begin(), used.end());
    if (letters.empty()) letters = "A";
}


bool WordAI::makes_word(const Grid& g, int x, int y) const
{
    auto check = [&](char a, char b, char c)
    {
        if (a == '.' || b == '.' || c == '.') return false;
        return words.count(string{a, b, c}) > 0;
    };

    if (check(g[x][0], g[x][1], g[x][2])) return true;
    if (check(g[0][y], g[1][y], g[2][y])) return true;
    if (x == y && check(g[0][0], g[1][1], g[2][2])) return true;
    if (x + y == 2 && check(g[0][2], g[1][1], g[2][0])) return true;
    return false;
}


int WordAI::negamax(Grid& g, int depth, int alpha, int beta) const
{
    bool any_move = false;
    int best = -1000;

    for (int x = 0; x < 3; x++)
    {
        for (int y = 0; y < 3; y++)
        {
            if (g[x][y] != '.') continue;
            any_move = true;

            for (char c : letters)
            {
                g[x][y] = c;
                int score;
                if (makes_word(g, x, y))
                    score = 100 + depth;               
                else if (depth > 1)
                    score = -negamax(g, depth - 1, -beta, -alpha);
                else
                    score = 0;
                g[x][y] = '.';

                best = max(best, score);
                alpha = max(alpha, score);
                if (alpha >= beta) return best;
            }
        }
    }
    return any_move ? best : 0;   
}

AIMove WordAI::best_move(const WordBoard& b) const
{
    Grid g;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            g[i][j] = b.get_cell(i, j);

    AIMove best{-1, -1, letters[0]};
    int best_score = -100000;

    for (int x = 0; x < 3; x++)
    {
        for (int y = 0; y < 3; y++)
        {
            if (g[x][y] != '.') continue;
            if (best.x == -1) best = {x, y, letters[0]};   

            for (char c : letters)
            {
                g[x][y] = c;
                int score;
                if (makes_word(g, x, y))
                    score = 1000;                              
                else
                    score = -negamax(g, 3, -100000, 100000);   
                g[x][y] = '.';

                if (score > best_score)
                {
                    best_score = score;
                    best = {x, y, c};
                }
            }
        }
    }
    return best;
}
