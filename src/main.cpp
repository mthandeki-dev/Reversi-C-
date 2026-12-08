// Reversi - two-player / player-vs-bot terminal game
// Entry point: shows the main menu and sets up each match.

#include <iostream>
#include <limits>
#include <memory>
#include <string>

#include "Game.h"
#include "Player.h"
#include "Renderer.h"

namespace {

// Reads a whole line; returns false if input has closed.
bool readLine(std::string& out) {
    if (!std::getline(std::cin, out)) return false;
    // Trim whitespace
    const auto first = out.find_first_not_of(" \t\r\n");
    const auto last = out.find_last_not_of(" \t\r\n");
    out = (first == std::string::npos) ? "" : out.substr(first, last - first + 1);
    return true;
}

// Asks until the user enters a number in [low, high]. Returns -1 if input closed.
int askChoice(const std::string& prompt, int low, int high) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!readLine(line)) return -1;
        try {
            std::size_t used = 0;
            const int value = std::stoi(line, &used);
            if (used == line.size() && value >= low && value <= high) return value;
        } catch (...) {
        }
        std::cout << "  Please enter a number from " << low << " to " << high << ".\n";
    }
}

std::string askName(const std::string& prompt, const std::string& fallback) {
    std::cout << prompt << " [" << fallback << "]: ";
    std::string line;
    if (!readLine(line) || line.empty()) return fallback;
    return line.substr(0, 20);
}

void showRules(const Renderer& renderer) {
    renderer.clearScreen();
    std::cout << R"(
  HOW TO PLAY REVERSI

  * The board is 8x8. Black always moves first.
  * Place a disc so that one or more straight lines of your opponent's
    discs (horizontal, vertical or diagonal) are trapped between the new
    disc and another of your own discs. All trapped discs flip to your colour.
  * A move must flip at least one disc. Legal squares are marked with a dot.
  * If you have no legal move, your turn is passed automatically.
  * The game ends when neither player can move. Most discs wins.

  ENTERING MOVES
  * Type the column letter and row number, e.g.  D3  (or d3, or 3d).
  * Type  moves  to list your legal moves, or  quit  to return to the menu.

  TIPS
  * Corners can never be flipped - grab them when you can.
  * Avoid the squares diagonally next to an empty corner.
  * Having more moves available than your opponent matters more than
    having more discs early on.

  Press Enter to return to the menu...)";
    std::string dummy;
    std::getline(std::cin, dummy);
}

void waitForEnter() {
    std::cout << "  Press Enter to return to the menu...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

} // namespace

int main() {
    Renderer::setupConsole();
    Renderer renderer(true);

    while (true) {
        renderer.clearScreen();
        std::cout << "\n  ==============================\n"
                  << "           R E V E R S I\n"
                  << "  ==============================\n\n"
                  << "  1. Player vs Bot\n"
                  << "  2. Player vs Player\n"
                  << "  3. How to play\n"
                  << "  4. Display style: " << (renderer.usesColour() ? "Colour blocks" : "Plain ASCII")
                  << "  (select to switch)\n"
                  << "  5. Quit\n\n";

        const int choice = askChoice("  Choose an option (1-5): ", 1, 5);
        if (choice == -1 || choice == 5) break;

        if (choice == 3) { showRules(renderer); continue; }
        if (choice == 4) { renderer.setColour(!renderer.usesColour()); continue; }

        std::unique_ptr<Player> black;
        std::unique_ptr<Player> white;

        if (choice == 1) {
            std::cout << "\n  Bot difficulty:\n"
                      << "    1. Easy\n    2. Medium\n    3. Hard (recommended)\n";
            const int level = askChoice("  Choose (1-3): ", 1, 3);
            if (level == -1) break;
            const Difficulty difficulty =
                level == 1 ? Difficulty::Easy : level == 2 ? Difficulty::Medium : Difficulty::Hard;

            std::cout << "\n  Play as:\n    1. Black (move first)\n    2. White\n";
            const int side = askChoice("  Choose (1-2): ", 1, 2);
            if (side == -1) break;

            const std::string name = askName("\n  Your name", "Player");
            const std::string botName = "Bot (" + difficultyName(difficulty) + ")";

            if (side == 1) {
                black = std::make_unique<HumanPlayer>(name, Disc::Black);
                white = std::make_unique<AIPlayer>(botName, Disc::White, difficulty);
            } else {
                black = std::make_unique<AIPlayer>(botName, Disc::Black, difficulty);
                white = std::make_unique<HumanPlayer>(name, Disc::White);
            }
        } else {
            const std::string p1 = askName("\n  Name for Black (moves first)", "Player 1");
            const std::string p2 = askName("  Name for White", "Player 2");
            black = std::make_unique<HumanPlayer>(p1, Disc::Black);
            white = std::make_unique<HumanPlayer>(p2, Disc::White);
        }

        Game game(std::move(black), std::move(white), renderer);
        const bool finished = game.play();
        if (!std::cin) break;
        if (!finished) std::cout << "\n  Game abandoned.\n";
        waitForEnter();
        if (!std::cin) break;
    }

    std::cout << "\n  Thanks for playing!\n";
    return 0;
}
