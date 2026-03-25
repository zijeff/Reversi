#include "Game.h"

#include <iostream>
#include <stdexcept>
#include <utility>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#endif

namespace {
#ifdef _WIN32
enum class RuntimeCommand {
    None,
    Pause,
    Exit
};

RuntimeCommand PollRuntimeCommand() {
    while (_kbhit()) {
        const int key = _getch();

        if (key == 0 || key == 224) {
            (void)_getch();
            continue;
        }

        if (key == 27) {
            return RuntimeCommand::Exit;
        }

        if (key == ' ') {
            return RuntimeCommand::Pause;
        }
    }

    return RuntimeCommand::None;
}

bool WaitResumeOrExitFromPause() {
    std::cout << "游戏已暂停，按空格继续，按Esc返回主菜单。\n";

    while (true) {
        const int key = _getch();

        if (key == 0 || key == 224) {
            (void)_getch();
            continue;
        }

        if (key == 27) {
            return false;
        }

        if (key == ' ') {
            std::cout << "继续游戏。\n";
            return true;
        }
    }
}
#endif
}  // namespace

Game::Game(std::unique_ptr<Player> blackPlayer, std::unique_ptr<Player> whitePlayer)
    : blackPlayer_(std::move(blackPlayer)), whitePlayer_(std::move(whitePlayer)) {
    if (!blackPlayer_ || !whitePlayer_) {
        throw std::invalid_argument("Players must not be null.");
    }
}

bool Game::Run() {
    std::cout << "提示：对局中可按空格暂停，按Esc返回主菜单。\n";

    Disc current = Disc::Black;
    int consecutivePasses = 0;

    while (true) {
        PrintState(current);

        if (!HandleRuntimeControl()) {
            std::cout << "已退出当前对局，返回主菜单。\n";
            return false;
        }

        const auto validMoves = board_.GetValidMoves(current);
        if (validMoves.empty()) {
            std::cout << CurrentPlayer(current).Name() << " 无合法落子，本回合跳过。\n";
            ++consecutivePasses;
            if (consecutivePasses >= 2 || board_.IsFull()) {
                break;
            }
            current = Opponent(current);
            continue;
        }

        if (!CurrentPlayer(current).IsHuman()) {
#ifdef _WIN32
            std::cout << CurrentPlayer(current).Name()
                      << " 正在思考（可按空格暂停，Esc返回主菜单）...\n";

            // 给玩家预留一个短暂窗口，用于在AI回合触发暂停或退出
            for (int i = 0; i < 8; ++i) {
                ::Sleep(50);
                if (!HandleRuntimeControl()) {
                    std::cout << "已退出当前对局，返回主菜单。\n";
                    return false;
                }
            }
#endif
        }

        consecutivePasses = 0;
        Move move = CurrentPlayer(current).ChooseMove(board_, current);

        if (IsExitToMenuMove(move)) {
            std::cout << "已退出当前对局，返回主菜单。\n";
            return false;
        }

        if (!board_.ApplyMove(current, move)) {
            // 为保证流程健壮性，异常情况下允许重新选择
            std::cout << "落子非法，请重新选择。\n";
            continue;
        }

        current = Opponent(current);

        if (board_.IsFull()) {
            break;
        }
    }

    PrintState(current);
    PrintResult();
    return true;
}

Player& Game::CurrentPlayer(Disc disc) const {
    return (disc == Disc::Black) ? *blackPlayer_ : *whitePlayer_;
}

void Game::PrintState(Disc currentDisc) const {
    board_.Print(std::cout);
    std::cout << "当前回合："
              << ((currentDisc == Disc::Black) ? blackPlayer_->Name() : whitePlayer_->Name())
              << "（" << ((currentDisc == Disc::Black) ? "黑(B)" : "白(W)") << "）\n";
    std::cout << "当前比分：黑(B)=" << board_.Count(Disc::Black)
              << "  白(W)=" << board_.Count(Disc::White) << "\n\n";
}

void Game::PrintResult() const {
    const int blackCount = board_.Count(Disc::Black);
    const int whiteCount = board_.Count(Disc::White);

    std::cout << "===== 对局结束 =====\n";
    std::cout << "黑(B)：" << blackCount << "，白(W)：" << whiteCount << "\n";

    if (blackCount > whiteCount) {
        std::cout << "胜者：" << blackPlayer_->Name() << "\n";
    } else if (whiteCount > blackCount) {
        std::cout << "胜者：" << whitePlayer_->Name() << "\n";
    } else {
        std::cout << "结果：平局\n";
    }
}

bool Game::HandleRuntimeControl() const {
#ifdef _WIN32
    while (true) {
        const RuntimeCommand command = PollRuntimeCommand();

        if (command == RuntimeCommand::None) {
            return true;
        }

        if (command == RuntimeCommand::Exit) {
            return false;
        }

        if (!WaitResumeOrExitFromPause()) {
            return false;
        }
    }
#else
    return true;
#endif
}
