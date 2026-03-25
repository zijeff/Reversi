#pragma once

#include "Player.h"

#include <random>
#include <string>
#include <vector>

class HardAIPlayer : public Player {
public:
    explicit HardAIPlayer(std::string name = "高级AI", int searchDepth = 5);

    Move ChooseMove(const Board& board, Disc selfDisc) override;
    std::string Name() const override;

private:
    static int EvaluateBoard(const Board& board, Disc selfDisc);
    static std::vector<Move> OrderMoves(const std::vector<Move>& moves, bool descending);

    int Minimax(const Board& board, Disc rootDisc, Disc turnDisc, int depth, int alpha, int beta) const;

    std::string name_;
    int searchDepth_;
    std::mt19937 rng_;
};
