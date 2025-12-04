#include "tetris.h"
#include <stdlib.h>
#include <time.h>
#include <string.h>

TetrisGame::TetrisGame() {
    // Initialize board
    memset(board, 0, sizeof(board));
    score = 0;
    linesCleared = 0;
    gameOver = false;
    currentX = 0;
    currentY = 0;
    currentRotation = 0;
    
    // Seed random number generator
    srand((unsigned int)time(NULL));
    
    SpawnNewPiece();
}

TetrisGame::~TetrisGame() {
}

void TetrisGame::InitializeTetromino(Tetromino& t, TetrominoType type) {
    t.type = type;
    memset(t.blocks, 0, sizeof(t.blocks));
    
    switch (type) {
        case I_PIECE:
            // I piece - horizontal line
            t.blocks[0][0][0] = 0; t.blocks[0][0][1] = 1;
            t.blocks[0][1][0] = 1; t.blocks[0][1][1] = 1;
            t.blocks[0][2][0] = 2; t.blocks[0][2][1] = 1;
            t.blocks[0][3][0] = 3; t.blocks[0][3][1] = 1;
            // Rotation 1 - vertical line
            t.blocks[1][0][0] = 2; t.blocks[1][0][1] = 0;
            t.blocks[1][1][0] = 2; t.blocks[1][1][1] = 1;
            t.blocks[1][2][0] = 2; t.blocks[1][2][1] = 2;
            t.blocks[1][3][0] = 2; t.blocks[1][3][1] = 3;
            // Rotation 2 - same as 0
            memcpy(t.blocks[2], t.blocks[0], sizeof(t.blocks[0]));
            // Rotation 3 - same as 1
            memcpy(t.blocks[3], t.blocks[1], sizeof(t.blocks[1]));
            break;
            
        case O_PIECE:
            // O piece - square (all rotations the same)
            for (int i = 0; i < 4; i++) {
                t.blocks[i][0][0] = 0; t.blocks[i][0][1] = 0;
                t.blocks[i][1][0] = 1; t.blocks[i][1][1] = 0;
                t.blocks[i][2][0] = 0; t.blocks[i][2][1] = 1;
                t.blocks[i][3][0] = 1; t.blocks[i][3][1] = 1;
            }
            break;
            
        case T_PIECE:
            // T piece - rotation 0
            t.blocks[0][0][0] = 1; t.blocks[0][0][1] = 0;
            t.blocks[0][1][0] = 0; t.blocks[0][1][1] = 1;
            t.blocks[0][2][0] = 1; t.blocks[0][2][1] = 1;
            t.blocks[0][3][0] = 2; t.blocks[0][3][1] = 1;
            // Rotation 1
            t.blocks[1][0][0] = 1; t.blocks[1][0][1] = 0;
            t.blocks[1][1][0] = 1; t.blocks[1][1][1] = 1;
            t.blocks[1][2][0] = 2; t.blocks[1][2][1] = 1;
            t.blocks[1][3][0] = 1; t.blocks[1][3][1] = 2;
            // Rotation 2
            t.blocks[2][0][0] = 0; t.blocks[2][0][1] = 1;
            t.blocks[2][1][0] = 1; t.blocks[2][1][1] = 1;
            t.blocks[2][2][0] = 2; t.blocks[2][2][1] = 1;
            t.blocks[2][3][0] = 1; t.blocks[2][3][1] = 2;
            // Rotation 3
            t.blocks[3][0][0] = 1; t.blocks[3][0][1] = 0;
            t.blocks[3][1][0] = 0; t.blocks[3][1][1] = 1;
            t.blocks[3][2][0] = 1; t.blocks[3][2][1] = 1;
            t.blocks[3][3][0] = 1; t.blocks[3][3][1] = 2;
            break;
            
        case S_PIECE:
            // S piece - rotation 0
            t.blocks[0][0][0] = 1; t.blocks[0][0][1] = 0;
            t.blocks[0][1][0] = 2; t.blocks[0][1][1] = 0;
            t.blocks[0][2][0] = 0; t.blocks[0][2][1] = 1;
            t.blocks[0][3][0] = 1; t.blocks[0][3][1] = 1;
            // Rotation 1
            t.blocks[1][0][0] = 1; t.blocks[1][0][1] = 0;
            t.blocks[1][1][0] = 1; t.blocks[1][1][1] = 1;
            t.blocks[1][2][0] = 2; t.blocks[1][2][1] = 1;
            t.blocks[1][3][0] = 2; t.blocks[1][3][1] = 2;
            // Rotation 2 - same as 0
            memcpy(t.blocks[2], t.blocks[0], sizeof(t.blocks[0]));
            // Rotation 3 - same as 1
            memcpy(t.blocks[3], t.blocks[1], sizeof(t.blocks[1]));
            break;
            
        case Z_PIECE:
            // Z piece - rotation 0
            t.blocks[0][0][0] = 0; t.blocks[0][0][1] = 0;
            t.blocks[0][1][0] = 1; t.blocks[0][1][1] = 0;
            t.blocks[0][2][0] = 1; t.blocks[0][2][1] = 1;
            t.blocks[0][3][0] = 2; t.blocks[0][3][1] = 1;
            // Rotation 1
            t.blocks[1][0][0] = 2; t.blocks[1][0][1] = 0;
            t.blocks[1][1][0] = 1; t.blocks[1][1][1] = 1;
            t.blocks[1][2][0] = 2; t.blocks[1][2][1] = 1;
            t.blocks[1][3][0] = 1; t.blocks[1][3][1] = 2;
            // Rotation 2 - same as 0
            memcpy(t.blocks[2], t.blocks[0], sizeof(t.blocks[0]));
            // Rotation 3 - same as 1
            memcpy(t.blocks[3], t.blocks[1], sizeof(t.blocks[1]));
            break;
            
        case J_PIECE:
            // J piece - rotation 0
            t.blocks[0][0][0] = 0; t.blocks[0][0][1] = 0;
            t.blocks[0][1][0] = 0; t.blocks[0][1][1] = 1;
            t.blocks[0][2][0] = 1; t.blocks[0][2][1] = 1;
            t.blocks[0][3][0] = 2; t.blocks[0][3][1] = 1;
            // Rotation 1
            t.blocks[1][0][0] = 1; t.blocks[1][0][1] = 0;
            t.blocks[1][1][0] = 2; t.blocks[1][1][1] = 0;
            t.blocks[1][2][0] = 1; t.blocks[1][2][1] = 1;
            t.blocks[1][3][0] = 1; t.blocks[1][3][1] = 2;
            // Rotation 2
            t.blocks[2][0][0] = 0; t.blocks[2][0][1] = 1;
            t.blocks[2][1][0] = 1; t.blocks[2][1][1] = 1;
            t.blocks[2][2][0] = 2; t.blocks[2][2][1] = 1;
            t.blocks[2][3][0] = 2; t.blocks[2][3][1] = 2;
            // Rotation 3
            t.blocks[3][0][0] = 1; t.blocks[3][0][1] = 0;
            t.blocks[3][1][0] = 1; t.blocks[3][1][1] = 1;
            t.blocks[3][2][0] = 0; t.blocks[3][2][1] = 2;
            t.blocks[3][3][0] = 1; t.blocks[3][3][1] = 2;
            break;
            
        case L_PIECE:
            // L piece - rotation 0
            t.blocks[0][0][0] = 2; t.blocks[0][0][1] = 0;
            t.blocks[0][1][0] = 0; t.blocks[0][1][1] = 1;
            t.blocks[0][2][0] = 1; t.blocks[0][2][1] = 1;
            t.blocks[0][3][0] = 2; t.blocks[0][3][1] = 1;
            // Rotation 1
            t.blocks[1][0][0] = 1; t.blocks[1][0][1] = 0;
            t.blocks[1][1][0] = 1; t.blocks[1][1][1] = 1;
            t.blocks[1][2][0] = 1; t.blocks[1][2][1] = 2;
            t.blocks[1][3][0] = 2; t.blocks[1][3][1] = 2;
            // Rotation 2
            t.blocks[2][0][0] = 0; t.blocks[2][0][1] = 1;
            t.blocks[2][1][0] = 1; t.blocks[2][1][1] = 1;
            t.blocks[2][2][0] = 2; t.blocks[2][2][1] = 1;
            t.blocks[2][3][0] = 0; t.blocks[2][3][1] = 2;
            // Rotation 3
            t.blocks[3][0][0] = 0; t.blocks[3][0][1] = 0;
            t.blocks[3][1][0] = 1; t.blocks[3][1][1] = 0;
            t.blocks[3][2][0] = 1; t.blocks[3][2][1] = 1;
            t.blocks[3][3][0] = 1; t.blocks[3][3][1] = 2;
            break;
            
        default:
            break;
    }
}

Tetromino TetrisGame::GetRandomTetromino() {
    Tetromino t;
    TetrominoType type = (TetrominoType)(rand() % 7 + 1);
    InitializeTetromino(t, type);
    return t;
}

void TetrisGame::SpawnNewPiece() {
    currentPiece = GetRandomTetromino();
    currentX = BOARD_WIDTH / 2 - 1;
    currentY = 0;
    currentRotation = 0;
    
    if (CheckCollision(currentX, currentY, currentRotation)) {
        gameOver = true;
    }
}

bool TetrisGame::CheckCollision(int x, int y, int rotation) {
    for (int i = 0; i < 4; i++) {
        int blockX = x + currentPiece.blocks[rotation][i][0];
        int blockY = y + currentPiece.blocks[rotation][i][1];
        
        // Check boundaries
        if (blockX < 0 || blockX >= BOARD_WIDTH || blockY >= BOARD_HEIGHT) {
            return true;
        }
        
        // Check collision with existing blocks (but allow negative Y during spawn)
        if (blockY >= 0 && board[blockY][blockX] != 0) {
            return true;
        }
    }
    return false;
}

void TetrisGame::MoveLeft() {
    if (!CheckCollision(currentX - 1, currentY, currentRotation)) {
        currentX--;
    }
}

void TetrisGame::MoveRight() {
    if (!CheckCollision(currentX + 1, currentY, currentRotation)) {
        currentX++;
    }
}

void TetrisGame::MoveDown() {
    if (!CheckCollision(currentX, currentY + 1, currentRotation)) {
        currentY++;
    } else {
        LockPiece();
        ClearLines();
        SpawnNewPiece();
    }
}

void TetrisGame::Rotate() {
    int newRotation = (currentRotation + 1) % 4;
    if (!CheckCollision(currentX, currentY, newRotation)) {
        currentRotation = newRotation;
    }
}

void TetrisGame::LockPiece() {
    for (int i = 0; i < 4; i++) {
        int blockX = currentX + currentPiece.blocks[currentRotation][i][0];
        int blockY = currentY + currentPiece.blocks[currentRotation][i][1];
        
        if (blockY >= 0 && blockY < BOARD_HEIGHT && blockX >= 0 && blockX < BOARD_WIDTH) {
            board[blockY][blockX] = currentPiece.type;
        }
    }
}

void TetrisGame::ClearLines() {
    int linesCleared = 0;
    
    for (int y = BOARD_HEIGHT - 1; y >= 0; y--) {
        bool lineFull = true;
        for (int x = 0; x < BOARD_WIDTH; x++) {
            if (board[y][x] == 0) {
                lineFull = false;
                break;
            }
        }
        
        if (lineFull) {
            linesCleared++;
            
            // Move all lines above down
            for (int moveY = y; moveY > 0; moveY--) {
                for (int x = 0; x < BOARD_WIDTH; x++) {
                    board[moveY][x] = board[moveY - 1][x];
                }
            }
            
            // Clear top line
            for (int x = 0; x < BOARD_WIDTH; x++) {
                board[0][x] = 0;
            }
            
            // Check the same line again
            y++;
        }
    }
    
    if (linesCleared > 0) {
        this->linesCleared += linesCleared;
        // Score: 100 for 1 line, 300 for 2, 500 for 3, 800 for 4
        int points[] = {0, 100, 300, 500, 800};
        score += points[linesCleared];
    }
}

int TetrisGame::GetCell(int x, int y) const {
    if (x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT) {
        return 0;
    }
    return board[y][x];
}
