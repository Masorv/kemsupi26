/************************************************
 * Автор: Мыльников Александр                   *
 * Название: 2048                               *
 ***********************************************/

#include <iostream>
#include <Windows.h>
#include <random>
#include <algorithm>
#include <string>

using namespace std;

short screenWidth = 80;
short screenHeight = 30;
int fieldWidth;
int fieldHeight;
int* field = nullptr;

int main() {
  int target;
  cout << "Enter field height and width (1-20): ";
  while (!(cin >> fieldHeight >> fieldWidth) || fieldHeight < 1 || fieldHeight > 20 ||
    fieldWidth < 1 || fieldWidth > 20 || fieldWidth * fieldHeight < 2) {
    cout << "Invalid field size!\n";
  }

  cout << "Enter target (power of two, e.g. 128 or 2048): ";
  while (!(cin >> target) || target < 2 || target >(1 << 30) || (target & (target - 1)) != 0) {
    cout << "Invalid target!\n";
  }

  fieldWidth += 2;
  fieldHeight += 2;
  field = new int[fieldWidth * fieldHeight];

  for (int x = 0; x < fieldWidth; ++x) {
    for (int y = 0; y < fieldHeight; ++y) {
      field[y * fieldWidth + x] = (x == 0 || x == fieldWidth - 1 ||
        y == 0 || y == fieldHeight - 1) ? '#' : 0;
    }
  }

  int tileWidth = max(6, static_cast<int>(to_wstring(target).size()) + 2);
  int boardWidth = (fieldWidth - 2) * tileWidth + 2;
  int panelX = boardWidth + 5;

  wchar_t* screen = new wchar_t[screenWidth * screenHeight];
  for (int i = 0; i < screenWidth * screenHeight; ++i) {
    screen[i] = L' ';
  }
  HANDLE console = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
  SetConsoleActiveScreenBuffer(console);
  DWORD bytesWritten = 0;

  bool gameOver = false;

  while (!gameOver) {

    for (int y = 0; y < fieldHeight; ++y) {
      for (int x = 0; x < fieldWidth; ++x) {
        int screenX = x == 0 ? 2 : 3 + (x - 1) * tileWidth;
        int screenY = y + 2;
        int tile = field[y * fieldWidth + x];

        if (tile == '#') {
          int wallWidth = (x == 0 || x == fieldWidth - 1) ? 1 : tileWidth;
          for (int i = 0; i < wallWidth; ++i) {
            screen[screenY * screenWidth + screenX + i] = L'#';
          }
        } else {
          int textLength = tile == 0 ? 1 : static_cast<int>(to_wstring(tile).size());
          int offset = (tileWidth - textLength) / 2;
          int screenIndex = screenY * screenWidth + screenX + offset;

          if (tile == 0) {
            swprintf_s(&screen[screenIndex], textLength + 1, L".");
          }
          else {
            swprintf_s(&screen[screenIndex], textLength + 1, L"%d", tile);
          }

          screen[screenIndex + textLength] = L' ';
        }
      }
    }

    WriteConsoleOutputCharacter(console, screen, screenWidth * screenHeight, { 0,0 }, &bytesWritten);
  }


  return 0;
}
