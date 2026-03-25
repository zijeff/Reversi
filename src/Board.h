#pragma once

#include "Types.h"

#include <array>
#include <iosfwd>
#include <vector>

class Board {
public:
    Board();

    bool IsInside(int row, int col) const;
    Disc At(int row, int col) const;

    bool IsValidMove(Disc player, Move move) const;
    std::vector<Move> GetValidMoves(Disc player) const;
    bool ApplyMove(Disc player, Move move);

    bool HasAnyValidMove(Disc player) const;
    bool IsFull() const;

    int Count(Disc disc) const;
    void Print(std::ostream& os) const;

private:
    std::array<std::array<Disc, 8>, 8> grid_{};
};
