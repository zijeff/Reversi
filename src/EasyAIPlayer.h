#pragma once

#include "Player.h"

#include <random>
#include <string>

class EasyAIPlayer : public Player {
public:
    explicit EasyAIPlayer(std::string name = "简单AI");

    Move ChooseMove(const Board& board, Disc selfDisc) override;
    std::string Name() const override;

private:
    std::string name_;
    std::mt19937 rng_;
};
