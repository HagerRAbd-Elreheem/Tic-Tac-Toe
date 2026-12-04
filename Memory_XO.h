#pragma once 
#include "BoardGame_Framework.h"

class MyXOBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = '.';

public:
    MyXOBoard(); 

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::vector<std::vector<char>> get_display_matrix() const override;

////////////////////////// smart ai methods //////////////////////////////// 
std::unique_ptr<bgf::Board<char>> clone() const override ;
std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

};
    class MyXOUI : public bgf::ConsoleUI<char> {
    public:
    MyXOUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};