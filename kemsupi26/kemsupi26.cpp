/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Тетрис                             *
 ***********************************************/

#include <iostream>
#include <Windows.h>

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

  bool gameOver = false;

  while (!gameOver) {

    for (int x = 0; x < fieldWidth; ++x) {
      for (int y = 0; y < fieldHeight; ++y) {
        screen[(y + 2) * screenWidth + (x + 2)] = L" ABCDEFG=#"[field[y * fieldWidth + x]];
      }
    }

    WriteConsoleOutputCharacter(console, screen, screenWidth * screenHeight, { 0,0 }, &bytesWritten);
  }

  return 0;
}