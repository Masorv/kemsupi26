/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Сапёр                              *
 ***********************************************/

#include <iostream>
#include <Windows.h>
#include <vector>
#include <thread>
#include <chrono>

using namespace std;

enum tileType {
  closed,
  opened,
  flagged
};

struct Cell {
  tileType state;
  bool isMine;
  int nearbyMines;
  int mineNumber;
};

short screenWidth = 80;
short screenHeight = 30;
int fieldWidth = 9;
int fieldHeight = 8;
const int mineCount = 10;
Cell* field = nullptr;

vector<int> getNeighbors(int index) {
  vector<int> neighbors;
  int x = index % fieldWidth, y = index / fieldWidth;
  for (int dy = -1; dy <= 1; ++dy) {
    for (int dx = -1; dx <= 1; ++dx) {
      if (dx == 0 && dy == 0) continue;
      int nextX = x + dx, nextY = y + dy;
      if (nextX >= 0 && nextX < fieldWidth && nextY >= 0 && nextY < fieldHeight) {
        neighbors.push_back(nextY * fieldWidth + nextX);
      }
    }
  }
  return neighbors;
}

void placeMines() {
  int positions[mineCount] = { 2, 8, 13, 19, 25, 32, 39, 45, 59, 70 };

  for (int i = 0; i < mineCount; ++i) {
    int index = positions[i];
    field[index].isMine = true;
    field[index].mineNumber = i + 1;
  }

  for (int i = 0; i < fieldWidth * fieldHeight; ++i) {
    if (field[i].isMine) continue;
    for (int neighbor : getNeighbors(i)) {
      if (field[neighbor].isMine) {
        ++field[i].nearbyMines;
      }
    }
  }
}

void changeFlag(int index) {
  if (field[index].state == opened) return;
  field[index].state = field[index].state == flagged ? closed : flagged;
}

wchar_t getSymbol(int index) {
  if (field[index].state == flagged) return L'F';
  if (field[index].state == closed) return L'#';
  if (field[index].isMine) return L'*';
  return static_cast<wchar_t>(L'0' + field[index].nearbyMines);
}

int main() {
  field = new Cell[fieldWidth * fieldHeight];

  for (int y = 0; y < fieldHeight; ++y) {
    for (int x = 0; x < fieldWidth; ++x) {
      field[y * fieldWidth + x] = { closed, false, 0, 0 };
    }
  }
  placeMines();

  wchar_t* screen = new wchar_t[screenWidth * screenHeight];
  for (int i = 0; i < screenWidth * screenHeight; ++i) {
    screen[i] = L' ';
  }
  HANDLE console = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
  SetConsoleActiveScreenBuffer(console);

  CONSOLE_CURSOR_INFO cursor = { 1, FALSE };
  SetConsoleCursorInfo(console, &cursor);

  DWORD bytesWritten = 0;

  SMALL_RECT rect = { 0, 0, screenWidth - 1, screenHeight - 1 };

  SetConsoleWindowInfo(console, TRUE, &rect);
  SetConsoleScreenBufferSize(console, { screenWidth, screenHeight });

  bool gameOver = false, selectColumn = false;
  bool input[7] = {}, inputHold[7] = {};
  int currentX = 0, currentY = 0;

  while (!gameOver) {
    this_thread::sleep_for(50ms);

    for (int k = 0; k < 7; ++k) {                          // Up  R   L   D   esc ent F
      input[k] = (0x8000 & GetAsyncKeyState((unsigned char)("\x26\x27\x25\x28\x1B\x0D\x46"[k]))) != 0;
    }

    if (input[4]) {
      break;
    } else if (input[0] && !inputHold[0]) {
      if (currentY > 0) {
        --currentY;
      } 
      selectColumn = false;
    } else if (input[1] && !inputHold[1]) {
      if (currentX < fieldWidth - 1) {
        ++currentX;
      }
      selectColumn = false;
    } else if (input[2] && !inputHold[2]) {
      if (currentX > 0) {
        --currentX;
      }
      selectColumn = false;
    } else if (input[3] && !inputHold[3]) {
      if (currentY < fieldHeight - 1) {
        ++currentY;
      }
      selectColumn = false;
    } else if (input[6] && !inputHold[6] && !selectColumn) {
      changeFlag(currentY * fieldWidth + currentX);
    }

    for (int k = 0; k < 7; ++k) {
      inputHold[k] = input[k];
    }

    fill(screen, screen + screenWidth * screenHeight, L' ');
    for (int x = 0; x < fieldWidth; ++x) {
      screen[2 * screenWidth + 6 + x * 4] = L'1' + x;
    }
    for (int y = 0; y < fieldHeight; ++y) {
      int row = (4 + y * 2) * screenWidth;
      screen[row + 2] = L'1' + y;
      for (int x = 0; x < fieldWidth; ++x) {
        int pos = row + 6 + x * 4;
        screen[pos] = getSymbol(y * fieldWidth + x);
        if (x == currentX && y == currentY) {
          screen[pos - 1] = L'[';
          screen[pos + 1] = L']';
        }
      }
    }

    WriteConsoleOutputCharacter(console, screen, screenWidth * screenHeight, { 0,0 }, &bytesWritten);
  }

  CloseHandle(console);
  delete[] screen;
  delete[] field;
  return 0;
}
