/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Сапёр                              *
 ***********************************************/

#include <iostream>
#include <Windows.h>
#include <vector>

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
  DWORD bytesWritten = 0;

  SMALL_RECT rect = { 0, 0, screenWidth - 1, screenHeight - 1 };

  SetConsoleWindowInfo(console, TRUE, &rect);
  SetConsoleScreenBufferSize(console, { screenWidth, screenHeight });

  bool gameOver = false;

  while (!gameOver) {

    for (int y = 0; y < fieldHeight; ++y) {
      for (int x = 0; x < fieldWidth; ++x) {
        screen[(y + 2) * screenWidth + x * 2 + 2] = (field[y * fieldWidth + x].state == closed) ? L'#' : L' ';
      }
    }

    WriteConsoleOutputCharacter(console, screen, screenWidth * screenHeight, { 0,0 }, &bytesWritten);
  }

  delete[] field;
  return 0;
}
