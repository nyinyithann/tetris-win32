#ifndef TETRIS_H
#define TETRIS_H

#include <windows.h>

const int BOARD_WIDTH = 10;
const int BOARD_HEIGHT = 20;

// Tetromino types
enum TetrominoType {
    EMPTY = 0,
    I_PIECE = 1,
    O_PIECE = 2,
    T_PIECE = 3,
    S_PIECE = 4,
    Z_PIECE = 5,
    J_PIECE = 6,
    L_PIECE = 7
};

// Tetromino structure
struct Tetromino {
    TetrominoType type;
    int blocks[4][4][2];  // [rotation][block][x/y]
};

class TetrisGame {
public:
    TetrisGame();
    ~TetrisGame();

    void MoveLeft();
    void MoveRight();
    void MoveDown();
    void Rotate();
    
    int GetCell(int x, int y) const;
    int GetScore() const { return score; }
    int GetLines() const { return linesCleared; }
    bool IsGameOver() const { return gameOver; }

    // Public for rendering
    Tetromino currentPiece;
    int currentX;
    int currentY;
    int currentRotation;

private:
    int board[BOARD_HEIGHT][BOARD_WIDTH];
    int score;
    int linesCleared;
    bool gameOver;

    void SpawnNewPiece();
    bool CheckCollision(int x, int y, int rotation);
    void LockPiece();
    void ClearLines();
    Tetromino GetRandomTetromino();
    void InitializeTetromino(Tetromino& t, TetrominoType type);
};

#endif
