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