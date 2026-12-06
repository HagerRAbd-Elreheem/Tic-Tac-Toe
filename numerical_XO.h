#pragma once
#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include<set>
class NumericalXO :public
bgf::Board<int> {
    private:
        static constexpr int BLANK = 0;
    public:
    NumericalXO(); 
     bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int player_id) const override;
      bool is_number_used(int num) const;
};
   class NumericalAIMinimaxPlayer : public bgf::Player<int> {
private:
    int opponent_symbol() const;
    int minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const;
    public:
    NumericalAIMinimaxPlayer(std::string name, int player_id);

    std::optional<bgf::Move<int>> choose_move() override;
};
class NumericalXOConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalXOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};



