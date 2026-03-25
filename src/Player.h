#pragma once

#include "Board.h"

#include <string>

class Player {
public:
    virtual ~Player() = default;
    virtual Move ChooseMove(const Board& board, Disc selfDisc) = 0;
    virtual std::string Name() const = 0;
    virtual bool IsHuman() const { return false; }
};
