#pragma once

#include "Player.h"

#include <string>

class HumanPlayer : public Player {
public:
    explicit HumanPlayer(std::string name);

    Move ChooseMove(const Board& board, Disc selfDisc) override;
    std::string Name() const override;
    bool IsHuman() const override;

private:
    static bool TryParseMove(const std::string& text, Move& outMove);

    std::string name_;
};
