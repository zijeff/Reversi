#pragma once

#include "Board.h"
#include "Player.h"

#include <memory>

class Game {
public:
    Game(std::unique_ptr<Player> blackPlayer, std::unique_ptr<Player> whitePlayer);
    // 返回true表示对局正常结束，返回false表示中途Esc退出到主菜单
    bool Run();

private:
    Player& CurrentPlayer(Disc disc) const;
    void PrintState(Disc currentDisc) const;
    void PrintResult() const;
    bool HandleRuntimeControl() const;

    Board board_;
    std::unique_ptr<Player> blackPlayer_;
    std::unique_ptr<Player> whitePlayer_;
};
