#include "EasyAIPlayer.h"
#include "Game.h"
#include "HardAIPlayer.h"
#include "HumanPlayer.h"
#include "MediumAIPlayer.h"

#include <clocale>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {
int ReadChoiceInRange(int minValue, int maxValue) {
    while (true) {
        std::string line;
        if (!std::getline(std::cin, line)) {
            return 0;
        }

        std::istringstream iss(line);
        int value = -1;
        char extra = '\0';
        if ((iss >> value) && !(iss >> extra) && value >= minValue && value <= maxValue) {
            return value;
        }

        std::cout << "输入无效，请重新选择。\n\n";
    }
}

int ReadMainMenuChoice() {
    std::cout << "请选择：\n";
    std::cout << "1. 开始游戏\n";
    std::cout << "0. 退出游戏\n";
    std::cout << "输入选项：";
    return ReadChoiceInRange(0, 1);
}

int ReadGameModeChoice() {
    std::cout << "\n请选择游戏模式：\n";
    std::cout << "1. PvP（人人对战）\n";
    std::cout << "2. PvE（人机对战）\n";
    std::cout << "0. 返回主菜单\n";
    std::cout << "输入选项：";
    return ReadChoiceInRange(0, 2);
}

int ReadDifficultyChoice() {
    std::cout << "\n请选择AI难度：\n";
    std::cout << "1. 简单\n";
    std::cout << "2. 中级\n";
    std::cout << "3. 高级\n";
    std::cout << "0. 返回模式菜单\n";
    std::cout << "输入选项：";
    return ReadChoiceInRange(0, 3);
}

int ReadColorChoiceForPlayer1() {
    std::cout << "\n请选择玩家1的棋子颜色：\n";
    std::cout << "1. 黑棋（先手）\n";
    std::cout << "2. 白棋（后手）\n";
    std::cout << "0. 返回模式菜单\n";
    std::cout << "输入选项：";
    return ReadChoiceInRange(0, 2);
}

int ReadColorChoiceForHuman() {
    std::cout << "\n请选择你的棋子颜色：\n";
    std::cout << "1. 黑棋（先手）\n";
    std::cout << "2. 白棋（后手）\n";
    std::cout << "0. 返回难度菜单\n";
    std::cout << "输入选项：";
    return ReadChoiceInRange(0, 2);
}

std::unique_ptr<Player> CreateAiPlayer(int difficulty) {
    if (difficulty == 1) {
        return std::make_unique<EasyAIPlayer>("简单AI");
    }
    if (difficulty == 2) {
        return std::make_unique<MediumAIPlayer>("中级AI");
    }
    // 高级AI使用Minimax+Alpha-Beta，默认搜索深度为5
    return std::make_unique<HardAIPlayer>("高级AI", 5);
}
}  // namespace

int main() {
#ifdef _WIN32
    // 对当前进程控制台直接设置UTF-8输入/输出编码，避免中文乱码
    ::SetConsoleOutputCP(CP_UTF8);
    ::SetConsoleCP(CP_UTF8);
    std::setlocale(LC_ALL, ".UTF-8");
#endif

    std::cout << "===== 黑白棋（控制台版）=====\n";

    while (true) {
        const int mainChoice = ReadMainMenuChoice();

        if (mainChoice == 0) {
            std::cout << "程序已退出。\n";
            break;
        }

        bool backToMainMenuFromGame = false;

        while (true) {
            const int modeChoice = ReadGameModeChoice();
            if (modeChoice == 0) {
                std::cout << "\n返回主菜单。\n\n";
                break;
            }

            if (modeChoice == 1) {
                const int colorChoice = ReadColorChoiceForPlayer1();
                if (colorChoice == 0) {
                    continue;
                }

                std::unique_ptr<Player> black;
                std::unique_ptr<Player> white;
                if (colorChoice == 1) {
                    black = std::make_unique<HumanPlayer>("玩家1");
                    white = std::make_unique<HumanPlayer>("玩家2");
                    std::cout << "对局配置：玩家1执黑，玩家2执白。\n";
                } else {
                    black = std::make_unique<HumanPlayer>("玩家2");
                    white = std::make_unique<HumanPlayer>("玩家1");
                    std::cout << "对局配置：玩家1执白，玩家2执黑。\n";
                }

                Game game(std::move(black), std::move(white));
                if (!game.Run()) {
                    backToMainMenuFromGame = true;
                    break;
                }
                continue;
            }

            while (true) {
                const int difficultyChoice = ReadDifficultyChoice();
                if (difficultyChoice == 0) {
                    break;
                }

                const int colorChoice = ReadColorChoiceForHuman();
                if (colorChoice == 0) {
                    continue;
                }

                std::unique_ptr<Player> black;
                std::unique_ptr<Player> white;
                if (colorChoice == 1) {
                    black = std::make_unique<HumanPlayer>("你");
                    white = CreateAiPlayer(difficultyChoice);
                    std::cout << "对局配置：你执黑，AI执白。\n";
                } else {
                    black = CreateAiPlayer(difficultyChoice);
                    white = std::make_unique<HumanPlayer>("你");
                    std::cout << "对局配置：你执白，AI执黑。\n";
                }

                Game game(std::move(black), std::move(white));
                if (!game.Run()) {
                    backToMainMenuFromGame = true;
                    break;
                }
            }

            if (backToMainMenuFromGame) {
                break;
            }
        }

        if (backToMainMenuFromGame) {
            std::cout << "\n已返回主菜单。\n\n";
        }
    }

    return 0;
}
