#ifndef REVERSI_RENDERER_H
#define REVERSI_RENDERER_H

#include <string>

#include "Board.h"

// Draws the board as a block grid in the terminal.
// Colour mode uses ANSI colours and Unicode blocks; ASCII mode works in any console.
class Renderer {
public:
    explicit Renderer(bool useColour = true);

    // Call once at start-up: on Windows this switches the console to UTF-8
    // and turns on ANSI colour support.
    static void setupConsole();

    void setColour(bool useColour) { useColour_ = useColour; }
    bool usesColour() const { return useColour_; }

    void clearScreen() const;

    // Draws the full screen: title, scores, grid and a status line.
    // Legal moves for `toMove` are marked; `lastMove` is highlighted.
    void draw(const Board& board, Disc toMove, const Move& lastMove,
              const std::string& blackName, const std::string& whiteName,
              const std::string& status) const;

private:
    bool useColour_;

    std::string cell(const Board& board, int row, int col, Disc toMove, const Move& lastMove) const;
};

#endif
