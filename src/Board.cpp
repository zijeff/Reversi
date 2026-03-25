#include "Board.h"

#include <array>
#include <iomanip>
#include <ostream>

namespace {
constexpr std::array<std::pair<int, int>, 8> kDirections = {
    std::pair{-1, -1}, std::pair{-1, 0}, std::pair{-1, 1},
    std::pair{0, -1},                   std::pair{0, 1},
    std::pair{1, -1},  std::pair{1, 0}, std::pair{1, 1}
};
}

Board::Board() {
    for (auto& row : grid_) {
        row.fill(Disc::Empty);
    }

    // 黑白棋初始四子布局
    grid_[3][3] = Disc::White;
    grid_[3][4] = Disc::Black;
    grid_[4][3] = Disc::Black;
    grid_[4][4] = Disc::White;
}

bool Board::IsInside(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

Disc Board::At(int row, int col) const {
    return grid_[row][col];
}

bool Board::IsValidMove(Disc player, Move move) const {
    if (!IsInside(move.row, move.col)) {
        return false;
    }
    if (grid_[move.row][move.col] != Disc::Empty) {
        return false;
    }

    const Disc opponent = Opponent(player);

    // 检查八个方向是否存在“至少一个对手子 + 一个己方子”的夹击模式
    for (const auto& [dr, dc] : kDirections) {
        int r = move.row + dr;
        int c = move.col + dc;
        bool sawOpponent = false;

        while (IsInside(r, c) && grid_[r][c] == opponent) {
            sawOpponent = true;
            r += dr;
            c += dc;
        }

        if (sawOpponent && IsInside(r, c) && grid_[r][c] == player) {
            return true;
        }
    }

    return false;
}

std::vector<Move> Board::GetValidMoves(Disc player) const {
    std::vector<Move> moves;
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            Move move{r, c};
            if (IsValidMove(player, move)) {
                moves.push_back(move);
            }
        }
    }
    return moves;
}

bool Board::ApplyMove(Disc player, Move move) {
    if (!IsValidMove(player, move)) {
        return false;
    }

    const Disc opponent = Opponent(player);
    grid_[move.row][move.col] = player;

    // 逐方向收集需要翻转的棋子并执行翻转
    for (const auto& [dr, dc] : kDirections) {
        int r = move.row + dr;
        int c = move.col + dc;
        std::vector<std::pair<int, int>> captured;

        while (IsInside(r, c) && grid_[r][c] == opponent) {
            captured.push_back({r, c});
            r += dr;
            c += dc;
        }

        if (!captured.empty() && IsInside(r, c) && grid_[r][c] == player) {
            for (const auto& [cr, cc] : captured) {
                grid_[cr][cc] = player;
            }
        }
    }

    return true;
}

bool Board::HasAnyValidMove(Disc player) const {
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (IsValidMove(player, Move{r, c})) {
                return true;
            }
        }
    }
    return false;
}

bool Board::IsFull() const {
    for (const auto& row : grid_) {
        for (Disc cell : row) {
            if (cell == Disc::Empty) {
                return false;
            }
        }
    }
    return true;
}

int Board::Count(Disc disc) const {
    int count = 0;
    for (const auto& row : grid_) {
        for (Disc cell : row) {
            if (cell == disc) {
                ++count;
            }
        }
    }
    return count;
}

void Board::Print(std::ostream& os) const {
    os << "\n    A B C D E F G H\n";
    os << "   -----------------\n";
    for (int r = 0; r < 8; ++r) {
        os << std::setw(2) << (r + 1) << " | ";
        for (int c = 0; c < 8; ++c) {
            os << DiscToChar(grid_[r][c]);
            if (c < 7) {
                os << ' ';
            }
        }
        os << "\n";
    }
    os << "\n";
}
