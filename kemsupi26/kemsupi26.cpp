/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Тетрис                             *
 ***********************************************/

#include <iostream>
#include <Windows.h>
#include <thread>
#include <chrono>

using namespace std;

int screenWidth = 80, screenHeight = 30;
wstring tetromino[7];
int fieldWidth = 12, fieldHeight = 18;
unsigned char *field = nullptr;

int rotateTetromino(int px, int py, int r){
  switch (r % 4) {
  case 0:
    return py * 4 + px;
  case 1:
    return 12 + py - (px * 4);
  case 2:
    return 15 - (py * 4) - px;
  case 3:
    return 3 - py + (px * 4);
  }
  return 0;
} 

bool doesPieceFit(int nTetromino, int nRotation, int nPosX, int nPosY) {
  int pi, fi;
  for (int px = 0; px < 4; ++px) {
    for (int py = 0; py < 4; ++py) {
      pi = rotateTetromino(px, py, nRotation);
      fi = (nPosY + py) * fieldWidth + (nPosX + px);

      if (nPosX + px >= 0 && nPosX + px < fieldWidth) {
        if (nPosY + py >= 0 && nPosY + py < fieldHeight) {
          if (tetromino[nTetromino][pi] == L'X' && field[fi] != 0) {
            return false;
          }
        }
      }
    }
  }

  return true;
}

int main() {
  tetromino[0].append(L"..X.");
  tetromino[0].append(L"..X.");
  tetromino[0].append(L"..X.");
  tetromino[0].append(L"..X.");

  tetromino[1].append(L"..X.");
  tetromino[1].append(L".XX.");
  tetromino[1].append(L".X..");
  tetromino[1].append(L"....");

  tetromino[2].append(L".X..");
  tetromino[2].append(L".XX.");
  tetromino[2].append(L"..X.");
  tetromino[2].append(L"....");

  tetromino[3].append(L"....");
  tetromino[3].append(L".XX.");
  tetromino[3].append(L".XX.");
  tetromino[3].append(L"....");

  tetromino[4].append(L"..X.");
  tetromino[4].append(L".XX.");
  tetromino[4].append(L"..X.");
  tetromino[4].append(L"....");

  tetromino[5].append(L"....");
  tetromino[5].append(L".XX.");
  tetromino[5].append(L"..X.");
  tetromino[5].append(L"..X.");

  tetromino[6].append(L"....");
  tetromino[6].append(L".XX.");
  tetromino[6].append(L".X..");
  tetromino[6].append(L".X..");

  field = new unsigned char[fieldWidth * fieldHeight];
  for (int x = 0; x < fieldWidth; ++x) {
    for (int y = 0; y < fieldHeight; ++y) {
      field[y * fieldWidth + x] = (x == 0 || x == fieldWidth - 1 || y == fieldHeight - 1) ? 9 : 0;
    }
  }

  wchar_t *screen = new wchar_t[screenWidth * screenHeight];
  for (int i = 0; i < screenWidth * screenHeight; ++i) {
    screen[i] = L' ';
  }
  HANDLE console = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
  SetConsoleActiveScreenBuffer(console);
  DWORD bytesWritten = 0;

  bool gameOver = false, input[4];
  int currentPiece = 0, currentRotation = 0, currentX = fieldWidth / 2, currentY = 0;

  while (!gameOver) {

    this_thread::sleep_for(50ms);

    for (int k = 0; k < 4; ++k) {                          // R   L   D Z
      input[k] = (0x8000 & GetAsyncKeyState((unsigned char)("\x27\x25\x28Z"[k]))) != 0;
    }

    if (input[1]) {
      if (doesPieceFit(currentPiece, currentRotation, currentX - 1, currentY)) {
        --currentX;
      }
    }

    if (input[0]) {
      if (doesPieceFit(currentPiece, currentRotation, currentX + 1, currentY)) {
        ++currentX;
      }
    }

    if (input[2]) {
      if (doesPieceFit(currentPiece, currentRotation, currentX , currentY + 1)) {
        ++currentY;
      }
    }

    for (int x = 0; x < fieldWidth; ++x) {
      for (int y = 0; y < fieldHeight; ++y) {
        screen[(y + 2) * screenWidth + (x + 2)] = L" ABCDEFG=#"[field[y * fieldWidth + x]];
      }
    }

    for (int px = 0; px < 4; px++) {
      for (int py = 0; py < 4; py++) {
        if (tetromino[currentPiece][rotateTetromino(px, py, currentRotation)] == L'X') {
          screen[(currentY + py + 2) * screenWidth + (currentX + px + 2)] = currentPiece + 65;
        }
      }
    }

    WriteConsoleOutputCharacter(console, screen, screenWidth * screenHeight, { 0,0 }, &bytesWritten);
  }

  return 0;
}