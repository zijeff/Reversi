#include "MediumAIPlayer.h"

#include <array>
#include <chrono>
#include <limits>
#include <utility>
#include <vector>

namespace {
// 棋盘位置权重：角点高分，邻角位置低分
constexpr std::array<std::array<int, 8>, 8> kPositionalWeights = {{
    {{120, -20, 20, 5, 5, 20, -20, 120}},
    {{-20, -40, -5, -5, -5, -5, -40, -20}},
    {{20, -5, 15, 3, 3, 15, -5, 20}},
    {{5, -5, 3, 3, 3, 3, -5, 5}},
    {{5, -5, 3, 3, 3, 3, -5, 5}},
    {{20, -5, 15, 3, 3, 15, -5, 20}},
    {{-20, -40, -5, -5, -5, -5, -40, -20}},
    {{120, -20, 20, 5, 5, 20, -20, 120}}
}};

int CountCornerControl(const Board& board, Disc disc) {
    constexpr std::array<Move, 4> kCorners = {{{0, 0}, {0, 7}, {7, 0}, {7, 7}}};
    int count = 0;
    for (const Move corner : kCorners) {
        if (board.At(corner.row, corner.col) == disc) {
            ++count;
        }
    }
    return count;
}
}  // namespace

MediumAIPlayer::MediumAIPlayer(std::string name)
    : name_(std::move(name)),
      rng_(static_cast<std::mt19937::result_type>(
          std::chrono::high_resolution_clock::now().time_since_epoch().count())) {}

Move MediumAIPlayer::ChooseMove(const Board& board, Disc selfDisc) {
    const auto moves = board.GetValidMoves(selfDisc);
    if (moves.empty()) {
        return kNoMove;
    }

    int bestScore = std::numeric_limits<int>::min();
    std::vector<Move> bestMoves;

    for (const Move move : moves) {
        Board next = board;
        next.ApplyMove(selfDisc, move);

        // 一层贪心：基于落子后局面评估并附加落点权重
        const int score = EvaluateBoard(next, selfDisc) + kPositionalWeights[move.row][move.col] * 3;

        if (score > bestScore) {
            bestScore = score;
            bestMoves.clear();
            bestMoves.push_back(move);
        } else if (score == bestScore) {
            bestMoves.push_back(move);
        }
    }

    std::uniform_int_distribution<std::size_t> dist(0, bestMoves.size() - 1);
    return bestMoves[dist(rng_)];
}

std::string MediumAIPlayer::Name() const {
    return name_;
}

int MediumAIPlayer::EvaluateBoard(const Board& board, Disc selfDisc) {
    const Disc opponent = Opponent(selfDisc);

    int positionalScore = 0;
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            const Disc cell = board.At(r, c);
            if (cell == selfDisc) {
                positionalScore += kPositionalWeights[r][c];
            } else if (cell == opponent) {
                positionalScore -= kPositionalWeights[r][c];
            }
        }
    }

    const int mobilityScore = static_cast<int>(board.GetValidMoves(selfDisc).size())
                              - static_cast<int>(board.GetValidMoves(opponent).size());

    const int cornerScore = CountCornerControl(board, selfDisc) - CountCornerControl(board, opponent);
    const int pieceDiff = board.Count(selfDisc) - board.Count(opponent);

    // 中级AI评分：位置 + 行动力 + 角点 + 轻量子数差
    return positionalScore * 2 + mobilityScore * 8 + cornerScore * 80 + pieceDiff;
}

