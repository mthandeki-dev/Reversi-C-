#include <algorithm>
#include <cctype>
#include <iostream>

#include "Player.h"


Player::Player(std::string name, Disc colour) : name_(std::move(name)), colour_(colour) {}

HumanPlayer::HumanPlayer(std::string name, Disc colour) : Player(std::move(name), colour) {}

Move HumanPlayer::parseMove(const std::string& text) {
    std::string s;
    for (char ch : text)
        if (!std::isspace(static_cast<unsigned char>(ch)))
            s += static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));

    if (s.size() != 2) return Move();

    char letter = s[0], digit = s[1];
    if (std::isdigit(static_cast<unsigned char>(letter))) std::swap(letter, digit); // allow "3D"

    if (letter < 'A' || letter > 'H' || digit < '1' || digit > '8') return Move();
    return Move(digit - '1', letter - 'A');
}

std::optional<Move> HumanPlayer::chooseMove(const Board& board) {
    while (true) {
        std::cout << "  " << name_ << " (" << discName(colour_)
                  << "), enter your move (e.g. D3), 'moves' or 'quit': ";
        std::string line;
        if (!std::getline(std::cin, line)) return std::nullopt; // input closed

        std::string lower = line;
        std::transform(lower.begin(), lower.end(), lower.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        lower.erase(std::remove_if(lower.begin(), lower.end(),
                                   [](unsigned char c) { return std::isspace(c); }),
                    lower.end());

        if (lower == "q" || lower == "quit" || lower == "exit") return std::nullopt;

        if (lower == "moves" || lower == "m" || lower == "hint") {
            std::cout << "  Legal moves:";
            for (const Move& m : board.validMoves(colour_)) std::cout << ' ' << m.toString();
            std::cout << "\n";
            continue;
        }

        const Move move = parseMove(line);
        if (!move.isValid()) {
            std::cout << "  That isn't a square. Use a column A-H and a row 1-8, like D3.\n";
            continue;
        }
        if (board.at(move.row, move.col) != Disc::Empty) {
            std::cout << "  " << move.toString() << " is already taken.\n";
            continue;
        }
        if (!board.isValidMove(move.row, move.col, colour_)) {
            std::cout << "  " << move.toString()
                      << " doesn't flip any discs. Squares marked with a dot are legal.\n";
            continue;
        }
        return move;
    }
}
