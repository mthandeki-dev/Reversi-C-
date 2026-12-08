#include <iostream>

#include "Renderer.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace {
// ANSI escape codes
const char* RESET     = "\033[0m";
const char* BOARD_BG  = "\033[42m";      // green felt
const char* LAST_BG   = "\033[43m";      // yellow: last move played
const char* BLACK_FG  = "\033[30m";
const char* WHITE_FG  = "\033[97m";
const char* HINT_FG   = "\033[32;1m";    // legal-move dot
const char* LINE_FG   = "\033[32m";      // dark-green grid lines
const char* BOLD      = "\033[1m";
} // namespace

Renderer::Renderer(bool useColour) : useColour_(useColour) {}

void Renderer::setupConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (out != INVALID_HANDLE_VALUE && GetConsoleMode(out, &mode))
        SetConsoleMode(out, mode | 0x0004 /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */);
#endif
}

void Renderer::clearScreen() const {
    // ANSI clear works in VS Code's terminal, Windows Terminal, macOS and Linux.
    std::cout << "\033[2J\033[H" << std::flush;
}

std::string Renderer::cell(const Board& board, int row, int col,
                           Disc toMove, const Move& lastMove) const {
    const Disc d = board.at(row, col);
    const bool isLast = lastMove.isValid() && lastMove.row == row && lastMove.col == col;
    const bool isHint = d == Disc::Empty && board.isValidMove(row, col, toMove);

    if (!useColour_) {
        std::string s = isLast ? "(" : " ";
        if (d == Disc::Black)      s += 'B';
        else if (d == Disc::White) s += 'W';
        else                       s += isHint ? '.' : ' ';
        s += isLast ? ")" : " ";
        return s;
    }

    // Each cell is a 5-wide coloured block; discs are drawn as solid blocks.
    std::string s = isLast ? LAST_BG : BOARD_BG;
    if (d == Disc::Black)      s += std::string(BLACK_FG) + " ███ ";
    else if (d == Disc::White) s += std::string(WHITE_FG) + " ███ ";
    else if (isHint)           s += std::string(HINT_FG) + "  ·  ";
    else                       s += "     ";
    s += RESET;
    return s;
}

void Renderer::draw(const Board& board, Disc toMove, const Move& lastMove,
                    const std::string& blackName, const std::string& whiteName,
                    const std::string& status) const {
    clearScreen();
    const int black = board.count(Disc::Black);
    const int white = board.count(Disc::White);

    std::cout << "\n  " << (useColour_ ? BOLD : "") << "R E V E R S I" << (useColour_ ? RESET : "") << "\n\n";

    if (useColour_) {
        std::cout << "  " << BOARD_BG << BLACK_FG << " ███ " << RESET << " " << blackName
                  << " (Black): " << black << "    "
                  << BOARD_BG << WHITE_FG << " ███ " << RESET << " " << whiteName
                  << " (White): " << white << "\n\n";
    } else {
        std::cout << "  B = " << blackName << " (Black): " << black
                  << "    W = " << whiteName << " (White): " << white << "\n\n";
    }

    const int width = useColour_ ? 5 : 3;

    // Column letters
    std::cout << "    ";
    for (int c = 0; c < Board::SIZE; ++c) {
        std::string label(width, ' ');
        label[width / 2] = static_cast<char>('A' + c);
        std::cout << label << ' ';
    }
    std::cout << "\n";

    auto separator = [&](const char* left, const char* mid, const char* right) {
        std::cout << "   " << (useColour_ ? LINE_FG : "") << left;
        for (int c = 0; c < Board::SIZE; ++c) {
            for (int i = 0; i < width; ++i) std::cout << (useColour_ ? "─" : "-");
            std::cout << (c == Board::SIZE - 1 ? right : mid);
        }
        std::cout << (useColour_ ? RESET : "") << "\n";
    };

    const char* vbar = useColour_ ? "│" : "|";
    for (int r = 0; r < Board::SIZE; ++r) {
        if (useColour_) separator(r == 0 ? "┌" : "├", r == 0 ? "┬" : "┼", r == 0 ? "┐" : "┤");
        else            separator("+", "+", "+");

        std::cout << ' ' << (r + 1) << ' ';
        for (int c = 0; c < Board::SIZE; ++c) {
            std::cout << (useColour_ ? LINE_FG : "") << vbar << (useColour_ ? RESET : "");
            std::cout << cell(board, r, c, toMove, lastMove);
        }
        std::cout << (useColour_ ? LINE_FG : "") << vbar << (useColour_ ? RESET : "")
                  << ' ' << (r + 1) << "\n";
    }
    if (useColour_) separator("└", "┴", "┘");
    else            separator("+", "+", "+");

    std::cout << "\n  " << (useColour_ ? "·" : ".") << " = legal move    ";
    std::cout << (useColour_ ? "yellow square" : "( )") << " = last move\n";
    if (!status.empty()) std::cout << "\n  " << status << "\n";
    std::cout << std::endl;
}
