/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Робот на складе                    *
 ***********************************************/

#include <iostream>
#include <Windows.h>
#include <vector>

using namespace std;

enum tileType {
  wall,
  robot,
  box,
  target,
  boxOnTarget,
  robotOnTarget,
  emptySpace
};

short screenWidth = 80;
short screenHeight = 30;
int fieldWidth, fieldHeight, robotIndex;
tileType* field = nullptr;
string tileSymbols = "#@$.*+ ";

int main() {
  vector<string> rows = {
    "###########",
    "#    #    #",
    "#  $   .  #",
    "# @  #    #",
    "#  $   .  #",
    "#    #    #",
    "###########"
  };

  fieldWidth = static_cast<int>(rows[0].size());
  fieldHeight = static_cast<int>(rows.size());
  delete[] field;
  field = new tileType[fieldWidth * fieldHeight];

  for (int y = 0; y < fieldHeight; ++y) {
    for (int x = 0; x < fieldWidth; ++x) {
      int index = y * fieldWidth + x;
      field[index] = static_cast<tileType>(tileSymbols.find(rows[y][x]));
      if (field[index] == robot || field[index] == robotOnTarget) {
        robotIndex = index;
      }
    }
  }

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
        screen[(y + 2) * screenWidth + x * 2 + 2] = tileSymbols[field[y * fieldWidth + x]];
      }
    }

    WriteConsoleOutputCharacter(console, screen, screenWidth * screenHeight, { 0,0 }, &bytesWritten);
  }

  return 0;
}
