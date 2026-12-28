/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Сапёр                              *
 ***********************************************/

#include <iostream>
#include <Windows.h>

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
int mineCount = 10;
Cell* field = nullptr;

void placeMines() {
  int positions[10] = { 2, 8, 13, 19, 25, 32, 39, 45, 59, 70 };
  int index;

  for (int i = 0; i < mineCount; ++i) {
    index = positions[i];
    field[index].isMine = true;
    field[index].mineNumber = i + 1;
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
