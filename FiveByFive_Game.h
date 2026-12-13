#pragma once
#include "BoardGame_Framework.h"

class FiveByFiveBoard : public bgf::Board<char>
{
private:
    int empty_cells = 25;
    
    public:
    int count_sequences(char symbol) const;

    FiveByFiveBoard() : bgf::Board<char>(5, 5, '.') {}
    
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    
    std::unique_ptr<bgf::Board<char>> clone() const override; 
};

class FiveByFiveAIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    FiveByFiveAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FiveByFiveUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};