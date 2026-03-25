#include "HumanPlayer.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <utility>

#ifdef _WIN32
#include <conio.h>
#endif

namespace {
#ifdef _WIN32
bool WaitResumeOrExit() {
    std::cout << "\n游戏已暂停，按空格继续，按Esc返回主菜单。\n";
    while (true) {
        const int key = _getch();
        if (key == 0 || key == 224) {
            (void)_getch();
            continue;
        }
        if (key == 27) {
            std::cout << "\n";
            return false;
        }
        if (key == ' ') {
            std::cout << "继续游戏。\n";
            return true;
        }
    }
}

bool ReadLineWithHotkeysWindows(std::string& outLine) {
    outLine.clear();

    while (true) {
        const int key = _getch();

        if (key == 0 || key == 224) {
            (void)_getch();
            continue;
        }

        if (key == 27) {
            std::cout << "\n";
            return false;
        }

        // 仅当输入缓冲为空时，空格用于暂停；否则按普通字符处理
        if (key == ' ' && outLine.empty()) {
            if (!WaitResumeOrExit()) {
                return false;
            }
            continue;
        }

        if (key == '\r') {
            std::cout << "\n";
            return true;
        }

        if (key == '\b') {
            if (!outLine.empty()) {
                outLine.pop_back();
                std::cout << "\b \b" << std::flush;
            }
            continue;
        }

        const char ch = static_cast<char>(key);
        if (std::isprint(static_cast<unsigned char>(ch))) {
            outLine.push_back(ch);
            std::cout << ch << std::flush;
        }
    }
}
#else
bool EqualsIgnoreCase(const std::string& value, const std::string& expected) {
    if (value.size() != expected.size()) {
        return false;
    }

    for (std::size_t i = 0; i < value.size(); ++i) {
        if (std::tolower(static_cast<unsigned char>(value[i]))
            != std::tolower(static_cast<unsigned char>(expected[i]))) {
            return false;
        }
    }

    return true;
}
#endif
}  // namespace

HumanPlayer::HumanPlayer(std::string name) : name_(std::move(name)) {}

Move HumanPlayer::ChooseMove(const Board& board, Disc selfDisc) {
    while (true) {
        std::cout << Name() << " 请输入落子位置（例如 D3 或 3 4，空格暂停，Esc返回主菜单）：" << std::flush;

        std::string line;
#ifdef _WIN32
        if (!ReadLineWithHotkeysWindows(line)) {
            return kExitToMenuMove;
        }
#else
        if (!std::getline(std::cin, line)) {
            return kExitToMenuMove;
        }

        if (line == " ") {
            std::cout << "游戏已暂停，按回车继续，输入 ESC 返回主菜单：";
            std::string pauseLine;
            if (!std::getline(std::cin, pauseLine)) {
                return kExitToMenuMove;
            }
            if (EqualsIgnoreCase(pauseLine, "esc")) {
                return kExitToMenuMove;
            }
            continue;
        }

        if (EqualsIgnoreCase(line, "esc")) {
            return kExitToMenuMove;
        }
#endif

        Move move;
        if (!TryParseMove(line, move)) {
            std::cout << "输入格式无效，请重试。\n";
            continue;
        }

        if (!board.IsValidMove(selfDisc, move)) {
            std::cout << "该位置不能落子，请重新输入。\n";
            continue;
        }

        return move;
    }
}

std::string HumanPlayer::Name() const {
    return name_;
}

bool HumanPlayer::IsHuman() const {
    return true;
}

bool HumanPlayer::TryParseMove(const std::string& text, Move& outMove) {
    // 先尝试解析“行 列”数字格式，如“3 4”
    {
        std::istringstream iss(text);
        int row = 0;
        int col = 0;
        if (iss >> row >> col) {
            if (row >= 1 && row <= 8 && col >= 1 && col <= 8) {
                outMove = {row - 1, col - 1};
                return true;
            }
        }
    }

    // 再尝试解析字母+数字格式，如“D3”
    std::string compact;
    compact.reserve(text.size());
    for (char ch : text) {
        if (!std::isspace(static_cast<unsigned char>(ch))) {
            compact.push_back(ch);
        }
    }

    if (compact.size() < 2) {
        return false;
    }

    const char colChar = static_cast<char>(std::toupper(static_cast<unsigned char>(compact[0])));
    if (colChar < 'A' || colChar > 'H') {
        return false;
    }

    int row = 0;
    try {
        row = std::stoi(compact.substr(1));
    } catch (...) {
        return false;
    }

    if (row < 1 || row > 8) {
        return false;
    }

    outMove = {row - 1, colChar - 'A'};
    return true;
}
