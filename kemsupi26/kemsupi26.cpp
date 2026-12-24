/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Тетрис                             *
 ***********************************************/

#include <iostream>
#include <Windows.h>
#include <thread>
#include <chrono>
#include <random>
#include <vector>

using namespace std;

short screenWidth = 80, screenHeight = 30;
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

  SMALL_RECT rect = { 0, 0, screenWidth - 1, screenHeight - 1 };

  SetConsoleWindowInfo(console, TRUE, &rect);
  SetConsoleScreenBufferSize(console, { screenWidth, screenHeight });

  mt19937 gen(random_device{}());
  uniform_int_distribution <int> pieceIndexDistribution(0, 6);
  bool gameOver = false, input[5], rotateHold = false, forceDown = false, dropHold = false;
  int currentPiece = pieceIndexDistribution(gen), currentRotation = 0, currentX = fieldWidth / 2, currentY = 0, speed = 20, speedCount = 0, pieceCount = 0, score = 0, nextPiece = pieceIndexDistribution(gen);
  vector <int> lines;

  while (!gameOver) {

    this_thread::sleep_for(50ms);
    ++speedCount;
    forceDown = (speedCount == speed);

    for (int k = 0; k < 5; ++k) {                          // R   L   D Z  spacebar
      input[k] = (0x8000 & GetAsyncKeyState((unsigned char)("\x27\x25\x28Z\x20"[k]))) != 0;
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

    if (input[3]) {
      if (!rotateHold && doesPieceFit(currentPiece, currentRotation + 1, currentX, currentY)) {
        ++currentRotation;
        rotateHold = true;
      }
    } else {
      rotateHold = false;
    }

    if (input[4]) {
      while (!dropHold && doesPieceFit(currentPiece, currentRotation, currentX, currentY + 1)) {
        ++currentY;
      }
      dropHold = true;
    } else {
      dropHold = false;
    }

    if (forceDown) {
      if (doesPieceFit(currentPiece, currentRotation, currentX, currentY + 1)) {
        ++currentY;
      } else {

        for (int px = 0; px < 4; ++px) {
          for (int py = 0; py < 4; ++py) {
            if (tetromino[currentPiece][rotateTetromino(px, py, currentRotation)] == L'X') {
              field[(currentY + py) * fieldWidth + (currentX + px)] = currentPiece + 1;
            }
          }
        }

        ++pieceCount;
        if (pieceCount % 10 == 0) {
          if (speed >= 0) {
            --speed;
          }
        }

        for (int py = 0; py < 4; ++py) {
          if (currentY + py < fieldHeight - 1) {
            bool line = true;
            for (int px = 1; px < fieldWidth - 1; ++px) {
              line &= (field[(currentY + py) * fieldWidth + px]) != 0;
            }

            if (line) {
              for (int px = 1; px < fieldWidth - 1; ++px) {
                field[(currentY + py) * fieldWidth + px] = 8;
              }

              lines.push_back(currentY + py);
            }
          }
        }

        score += 25;
        if (!lines.empty()) {
          score += (1 << lines.size()) * 100;
        }

        currentX = fieldWidth / 2;
        currentY = 0;
        currentRotation = 0;
        currentPiece = nextPiece;
        nextPiece = pieceIndexDistribution(gen);

        gameOver = !doesPieceFit(currentPiece, currentRotation, currentX, currentY);
      }

      speedCount = 0;
    }

    for (int x = 0; x < fieldWidth; ++x) {
      for (int y = 0; y < fieldHeight; ++y) {
        screen[(y + 2) * screenWidth + (x + 2)] = L" ABCDEFG=#"[field[y * fieldWidth + x]];
      } 
    }

    for (int px = 0; px < 4; ++px) {
      for (int py = 0; py < 4; ++py) {
        if (tetromino[currentPiece][rotateTetromino(px, py, currentRotation)] == L'X') {
          screen[(currentY + py + 2) * screenWidth + (currentX + px + 2)] = currentPiece + 65;
        }
        if (tetromino[nextPiece][rotateTetromino(px, py, 0)] == L'X') {
          screen[(py + 5) * screenWidth + (fieldWidth + px + 9)] = nextPiece + 65;
        } else {
          screen[(py + 5) * screenWidth + (fieldWidth + px + 9)] = ' ';
        }
      }
    }

    swprintf_s(&screen[2 * screenWidth + fieldWidth + 6], 16, L"SCORE: %8d", score);
    swprintf_s(&screen[4 * screenWidth + fieldWidth + 6], 12, L"Next piece:");

    if (!lines.empty()) {
      WriteConsoleOutputCharacter(console, screen, screenWidth * screenHeight, { 0,0 }, &bytesWritten);
      this_thread::sleep_for(400ms);

      for (auto& v : lines) {
        for (int px = 1; px < fieldWidth - 1; ++px) {
          for (int py = v; py > 0; --py) {
            field[py * fieldWidth + px] = field[(py - 1) * fieldWidth + px];
          }
          field[px] = 0;
        }
      }
      lines.clear();
    }

    WriteConsoleOutputCharacter(console, screen, screenWidth * screenHeight, { 0,0 }, &bytesWritten);
  }

  CloseHandle(console);
  cout << "Game Over!!! Score: " << score << '\n';
  system("pause");

  return 0;
}