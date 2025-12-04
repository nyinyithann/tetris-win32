#include <windows.h>
#include <windowsx.h>
#include "tetris.h"

// Global variables
HINSTANCE g_hInstance;
HWND g_hwnd;
TetrisGame* g_game = nullptr;
HBRUSH g_brushes[8];

// Colors for each tetromino type
COLORREF g_colors[8] = {
    RGB(0, 0, 0),       // Empty
    RGB(0, 255, 255),   // I - Cyan
    RGB(255, 255, 0),   // O - Yellow
    RGB(128, 0, 128),   // T - Purple
    RGB(0, 255, 0),     // S - Green
    RGB(255, 0, 0),     // Z - Red
    RGB(0, 0, 255),     // J - Blue
    RGB(255, 165, 0)    // L - Orange
};

// Forward declarations
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void OnPaint(HWND hwnd);
void OnTimer(HWND hwnd);
void OnKeyDown(HWND hwnd, WPARAM wParam);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    g_hInstance = hInstance;

    // Register window class
    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"TetrisWindowClass";

    if (!RegisterClassEx(&wc)) {
        MessageBox(NULL, L"Window Registration Failed!", L"Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    // Create window
    int windowWidth = 400;
    int windowHeight = 600;
    g_hwnd = CreateWindowEx(
        0,
        L"TetrisWindowClass",
        L"Tetris - Win32",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT,
        windowWidth, windowHeight,
        NULL, NULL, hInstance, NULL
    );

    if (g_hwnd == NULL) {
        MessageBox(NULL, L"Window Creation Failed!", L"Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    // Create brushes for drawing
    for (int i = 0; i < 8; i++) {
        g_brushes[i] = CreateSolidBrush(g_colors[i]);
    }

    // Initialize game
    g_game = new TetrisGame();

    ShowWindow(g_hwnd, nCmdShow);
    UpdateWindow(g_hwnd);

    // Set timer for game updates (500ms initially)
    SetTimer(g_hwnd, 1, 500, NULL);

    // Message loop
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    // Cleanup
    KillTimer(g_hwnd, 1);
    delete g_game;
    for (int i = 0; i < 8; i++) {
        DeleteObject(g_brushes[i]);
    }

    return (int)msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_PAINT:
            OnPaint(hwnd);
            return 0;

        case WM_TIMER:
            OnTimer(hwnd);
            return 0;

        case WM_KEYDOWN:
            OnKeyDown(hwnd, wParam);
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
}

void OnPaint(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);

    RECT clientRect;
    GetClientRect(hwnd, &clientRect);

    int blockSize = 25;
    int boardOffsetX = 50;
    int boardOffsetY = 50;

    // Draw board background
    HBRUSH bgBrush = CreateSolidBrush(RGB(20, 20, 20));
    RECT boardRect = {
        boardOffsetX - 2,
        boardOffsetY - 2,
        boardOffsetX + BOARD_WIDTH * blockSize + 2,
        boardOffsetY + BOARD_HEIGHT * blockSize + 2
    };
    FillRect(hdc, &boardRect, bgBrush);
    DeleteObject(bgBrush);

    // Draw game board
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            int cellValue = g_game->GetCell(x, y);
            RECT rect = {
                boardOffsetX + x * blockSize,
                boardOffsetY + y * blockSize,
                boardOffsetX + (x + 1) * blockSize - 1,
                boardOffsetY + (y + 1) * blockSize - 1
            };
            FillRect(hdc, &rect, g_brushes[cellValue]);

            // Draw grid lines
            if (cellValue == 0) {
                HPEN gridPen = CreatePen(PS_SOLID, 1, RGB(40, 40, 40));
                HPEN oldPen = (HPEN)SelectObject(hdc, gridPen);
                MoveToEx(hdc, rect.left, rect.top, NULL);
                LineTo(hdc, rect.right, rect.top);
                LineTo(hdc, rect.right, rect.bottom);
                LineTo(hdc, rect.left, rect.bottom);
                LineTo(hdc, rect.left, rect.top);
                SelectObject(hdc, oldPen);
                DeleteObject(gridPen);
            }
        }
    }

    // Draw current piece
    if (!g_game->IsGameOver()) {
        for (int i = 0; i < 4; i++) {
            int x = g_game->currentX + g_game->currentPiece.blocks[g_game->currentRotation][i][0];
            int y = g_game->currentY + g_game->currentPiece.blocks[g_game->currentRotation][i][1];
            if (y >= 0) {
                RECT rect = {
                    boardOffsetX + x * blockSize,
                    boardOffsetY + y * blockSize,
                    boardOffsetX + (x + 1) * blockSize - 1,
                    boardOffsetY + (y + 1) * blockSize - 1
                };
                FillRect(hdc, &rect, g_brushes[g_game->currentPiece.type]);
            }
        }
    }

    // Draw score and game over text
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));
    
    wchar_t scoreText[50];
    wsprintf(scoreText, L"Score: %d", g_game->GetScore());
    TextOut(hdc, boardOffsetX + BOARD_WIDTH * blockSize + 20, boardOffsetY, scoreText, lstrlen(scoreText));

    wsprintf(scoreText, L"Lines: %d", g_game->GetLines());
    TextOut(hdc, boardOffsetX + BOARD_WIDTH * blockSize + 20, boardOffsetY + 30, scoreText, lstrlen(scoreText));

    if (g_game->IsGameOver()) {
        SetTextColor(hdc, RGB(255, 0, 0));
        HFONT hFont = CreateFont(30, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
        HFONT oldFont = (HFONT)SelectObject(hdc, hFont);
        TextOut(hdc, boardOffsetX + 20, boardOffsetY + BOARD_HEIGHT * blockSize / 2, L"GAME OVER", 9);
        TextOut(hdc, boardOffsetX + 10, boardOffsetY + BOARD_HEIGHT * blockSize / 2 + 40, L"Press R to Restart", 18);
        SelectObject(hdc, oldFont);
        DeleteObject(hFont);
    }

    EndPaint(hwnd, &ps);
}

void OnTimer(HWND hwnd) {
    if (!g_game->IsGameOver()) {
        g_game->MoveDown();
        InvalidateRect(hwnd, NULL, FALSE);
        
        // Speed up game as score increases
        int level = g_game->GetScore() / 1000;
        int newInterval = max(100, 500 - level * 50);
        SetTimer(hwnd, 1, newInterval, NULL);
    }
}

void OnKeyDown(HWND hwnd, WPARAM wParam) {
    if (g_game->IsGameOver()) {
        if (wParam == 'R') {
            delete g_game;
            g_game = new TetrisGame();
            SetTimer(hwnd, 1, 500, NULL);
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return;
    }

    switch (wParam) {
        case VK_LEFT:
            g_game->MoveLeft();
            break;
        case VK_RIGHT:
            g_game->MoveRight();
            break;
        case VK_DOWN:
            g_game->MoveDown();
            break;
        case VK_UP:
        case VK_SPACE:
            g_game->Rotate();
            break;
    }
    InvalidateRect(hwnd, NULL, FALSE);
}
