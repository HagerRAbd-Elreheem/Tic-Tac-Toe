#pragma once

#include "BoardGame_Framework.h"

class WordBoard : public bgf::Board<char>
{



public:
    WordBoard() : bgf::Board<char>(3, 3, '.')
    {
    }
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

};

// ===================== AI PLAYER (addition) =====================
#include <array>
#include <unordered_set>
#include <string>

struct AIMove
{
    int x;
    int y;
    char symbol;
};

class WordAI
{
public:
    explicit WordAI(const std::string& dic_file = "dic.txt");
    AIMove best_move(const WordBoard& b) const;

private:
    using Grid = std::array<std::array<char, 3>, 3>;
    std::unordered_set<std::string> words;
    std::string letters;

    bool makes_word(const Grid& g, int x, int y) const;
    int negamax(Grid& g, int depth, int alpha, int beta) const;
};
