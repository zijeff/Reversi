#include "HardAIPlayer.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <limits>
#include <utility>

namespace {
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

bool IsFrontierDisc(const Board& board, int row, int col) {
    constexpr std::array<std::pair<int, int>, 8> kDirections = {
        std::pair{-1, -1}, std::pair{-1, 0}, std::pair{-1, 1},
        std::pair{0, -1},                   std::pair{0, 1},
        std::pair{1, -1},  std::pair{1, 0}, std::pair{1, 1}
    };

    for (const auto& [dr, dc] : kDirections) {
        const int nr = row + dr;
        const int nc = col + dc;
        if (board.IsInside(nr, nc) && board.At(nr, nc) == Disc::Empty) {
            return true;
        }
    }
    return false;
}

int CountFrontierDiscs(const Board& board, Disc disc) {
    int count = 0;
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (board.At(r, c) == disc && IsFrontierDisc(board, r, c)) {
                ++count;
            }
        }
    }
    return count;
}

int MoveWeight(const Move& move) {
    return kPositionalWeights[move.row][move.col];
}
}  // namespace

HardAIPlayer::HardAIPlayer(std::string name, int searchDepth)
    : name_(std::move(name)),
      searchDepth_(searchDepth < 1 ? 1 : searchDepth),
      rng_(static_cast<std::mt19937::result_type>(
          std::chrono::high_resolution_clock::now().time_since_epoch().count())) {}

Move HardAIPlayer::ChooseMove(const Board& board, Disc selfDisc) {
    const auto moves = board.GetValidMoves(selfDisc);
    if (moves.empty()) {
        return kNoMove;
    }

    const auto orderedMoves = OrderMoves(moves, true);

    int bestValue = std::numeric_limits<int>::min();
    std::vector<Move> bestMoves;

    for (const Move move : orderedMoves) {
        Board next = board;
        next.ApplyMove(selfDisc, move);

        const int value = Minimax(
            next,
            selfDisc,
            Opponent(selfDisc),
            searchDepth_ - 1,
            std::numeric_limits<int>::min(),
            std::numeric_limits<int>::max());

        if (value > bestValue) {
            bestValue = value;
            bestMoves.clear();
            bestMoves.push_back(move);
        } else if (value == bestValue) {
            bestMoves.push_back(move);
        }
    }

    std::uniform_int_distribution<std::size_t> dist(0, bestMoves.size() - 1);
    return bestMoves[dist(rng_)];
}

std::string HardAIPlayer::Name() const {
    return name_;
}

int HardAIPlayer::EvaluateBoard(const Board& board, Disc selfDisc) {
    const Disc opponent = Opponent(selfDisc);

    const bool selfHasMove = board.HasAnyValidMove(selfDisc);
    const bool oppHasMove = board.HasAnyValidMove(opponent);
    const bool gameOver = board.IsFull() || (!selfHasMove && !oppHasMove);

    const int pieceDiff = board.Count(selfDisc) - board.Count(opponent);
    if (gameOver) {
        // 终局时以精确子数差主导评分
        return pieceDiff * 100000;
    }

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

    const int frontierScore = CountFrontierDiscs(board, opponent)
                              - CountFrontierDiscs(board, selfDisc);

    // 高级AI评分：位置 + 行动力 + 角点 + 前沿子 + 轻量子数差
    return positionalScore * 2
           + mobilityScore * 14
           + cornerScore * 120
           + frontierScore * 6
           + pieceDiff * 2;
}

std::vector<Move> HardAIPlayer::OrderMoves(const std::vector<Move>& moves, bool descending) {
    std::vector<Move> sorted = moves;
    std::sort(sorted.begin(), sorted.end(), [descending](const Move& a, const Move& b) {
        if (descending) {
            return MoveWeight(a) > MoveWeight(b);
        }
        return MoveWeight(a) < MoveWeight(b);
    });
    return sorted;
}

int HardAIPlayer::Minimax(
    const Board& board,
    Disc rootDisc,
    Disc turnDisc,
    int depth,
    int alpha,
    int beta) const {
    const Disc opponent = Opponent(turnDisc);
    const auto currentMoves = board.GetValidMoves(turnDisc);
    const auto opponentMoves = board.GetValidMoves(opponent);

    const bool gameOver = board.IsFull() || (currentMoves.empty() && opponentMoves.empty());
    if (depth <= 0 || gameOver) {
        return EvaluateBoard(board, rootDisc);
    }

    if (currentMoves.empty()) {
        // 当前方无棋可下则执行“跳过回合”
        return Minimax(board, rootDisc, opponent, depth - 1, alpha, beta);
    }

    const bool maximizing = (turnDisc == rootDisc);
    const auto ordered = OrderMoves(currentMoves, maximizing);

    if (maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const Move move : ordered) {
            Board next = board;
            next.ApplyMove(turnDisc, move);

            const int value = Minimax(next, rootDisc, opponent, depth - 1, alpha, beta);
            if (value > best) {
                best = value;
            }
            if (best > alpha) {
                alpha = best;
            }
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    }

    int best = std::numeric_limits<int>::max();
    for (const Move move : ordered) {
        Board next = board;
        next.ApplyMove(turnDisc, move);

        const int value = Minimax(next, rootDisc, opponent, depth - 1, alpha, beta);
        if (value < best) {
            best = value;
        }
        if (best < beta) {
            beta = best;
        }
        if (beta <= alpha) {
            break;
        }
    }

    return best;
}

