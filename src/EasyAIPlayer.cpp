#include "EasyAIPlayer.h"

#include <chrono>
#include <utility>

EasyAIPlayer::EasyAIPlayer(std::string name)
    : name_(std::move(name)),
      rng_(static_cast<std::mt19937::result_type>(
          std::chrono::high_resolution_clock::now().time_since_epoch().count())) {}

Move EasyAIPlayer::ChooseMove(const Board& board, Disc selfDisc) {
    const auto moves = board.GetValidMoves(selfDisc);
    if (moves.empty()) {
        return kNoMove;
    }

    // 简单AI策略：从所有合法落子中随机选择一个
    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
    return moves[dist(rng_)];
}

std::string EasyAIPlayer::Name() const {
    return name_;
}


