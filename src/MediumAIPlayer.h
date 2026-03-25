#pragma once

#include "Player.h"

#include <random>
#include <string>

class MediumAIPlayer : public Player {
public:
    explicit MediumAIPlayer(std::string name = "中级AI");

    Move ChooseMove(const Board& board, Disc selfDisc) override;
    std::string Name() const override;

private:
    static int EvaluateBoard(const Board& board, Disc selfDisc);

    std::string name_;
    std::mt19937 rng_;
};
