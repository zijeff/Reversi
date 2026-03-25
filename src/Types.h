#pragma once

#include <stdexcept>

enum class Disc {
    Empty,
    Black,
    White
};

struct Move {
    int row = -1;
    int col = -1;
};

// 普通“无可用落子”信号
inline constexpr Move kNoMove{-1, -1};
// 游戏中按Esc触发“返回主菜单”信号
inline constexpr Move kExitToMenuMove{-2, -2};

inline bool IsExitToMenuMove(const Move& move) {
    return move.row == kExitToMenuMove.row && move.col == kExitToMenuMove.col;
}

inline Disc Opponent(Disc disc) {
    if (disc == Disc::Black) {
        return Disc::White;
    }
    if (disc == Disc::White) {
        return Disc::Black;
    }
    throw std::runtime_error("Empty has no opponent.");
}

inline char DiscToChar(Disc disc) {
    switch (disc) {
    case Disc::Empty:
        return '.';
    case Disc::Black:
        return 'B';
    case Disc::White:
        return 'W';
    default:
        return '?';
    }
}
