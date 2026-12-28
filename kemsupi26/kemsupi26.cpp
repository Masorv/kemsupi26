/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Сапёр                              *
 ***********************************************/

#include <iostream>
#include <Windows.h>
#include <chrono>
#include <thread>
#include <algorithm>
#include <queue>
#include <vector>
#include <random>

using namespace std;

enum tileType {
  closed,
  opened,
  flagged
};

union CellContent {
  int nearbyMines;
  int mineNumber;
};

struct Cell {
  tileType state;
  bool isMine;
  CellContent content;
};

short screenWidth = 80;
short screenHeight = 30;
int fieldWidth = 9;
int fieldHeight = 8;
int mineCount = 10;
Cell* field = nullptr;

vector<int> getNeighbors(int index) {
  vector<int> neighbors;
  int x = index % fieldWidth, y = index / fieldWidth, nextX, nextY;
  for (int dy = -1; dy <= 1; ++dy) {
    for (int dx = -1; dx <= 1; ++dx) {
      if (dx == 0 && dy == 0) continue;
      nextX = x + dx;
      nextY = y + dy;
      if (nextX >= 0 && nextX < fieldWidth && nextY >= 0 && nextY < fieldHeight) {
        neighbors.push_back(nextY * fieldWidth + nextX);
      }
    }
  }
  return neighbors;
}

int main() {
  mt19937 generator(random_device{}());

  field = new Cell[fieldWidth * fieldHeight];

  for (int y = 0; y < fieldHeight; ++y) {
    for (int x = 0; x < fieldWidth; ++x) {
      field[y * fieldWidth + x] = { closed, false,{ 0 } };
    }
  }

  wchar_t* screen = new wchar_t[screenWidth * screenHeight];
  for (int i = 0; i < screenWidth * screenHeight; ++i) {
    screen[i] = L' ';
  }
  HANDLE console = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
  SetConsoleActiveScreenBuffer(console);

  CONSOLE_CURSOR_INFO cursor = { 1, FALSE };
  SetConsoleCursorInfo(console, &cursor);

  DWORD bytesWritten = 0;

  SMALL_RECT rect = { 0, 0, static_cast<short>(screenWidth - 1), static_cast<short>(screenHeight - 1) };

  SetConsoleWindowInfo(console, TRUE, &rect);
  SetConsoleScreenBufferSize(console, { screenWidth, screenHeight });

  bool gameOver = false, gameWon = false, minesPlaced = false;
  bool input[7] = {}, inputHold[7] = {};
  int currentX = 0, currentY = 0, index, openedCount = 0, mineIndex, current, row, position;
  vector<int> positions;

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
    } else if (input[1] && !inputHold[1]) {
      if (currentX < fieldWidth - 1) {
        ++currentX;
      }
    } else if (input[2] && !inputHold[2]) {
      if (currentX > 0) {
        --currentX;
      }
    } else if (input[3] && !inputHold[3]) {
      if (currentY < fieldHeight - 1) {
        ++currentY;
      }
    } else if (input[6] && !inputHold[6]) {
      index = currentY * fieldWidth + currentX;
      if (field[index].state != opened) {
        field[index].state = field[index].state == flagged ? closed : flagged;
      }
    } else if (input[5] && !inputHold[5]) {
      index = currentY * fieldWidth + currentX;

      if (field[index].state == closed) {
        if (!minesPlaced) {
          for (int i = 0; i < fieldWidth * fieldHeight; ++i) {
            if (i != index) {
              positions.push_back(i);
            }
          }

          shuffle(positions.begin(), positions.end(), generator);

          for (int i = 0; i < mineCount; ++i) {
            mineIndex = positions[i];
            field[mineIndex].isMine = true;
            field[mineIndex].content.mineNumber = i + 1;
          }

          for (int i = 0; i < fieldWidth * fieldHeight; ++i) {
            if (field[i].isMine) continue;
            for (int neighbor : getNeighbors(i)) {
              if (field[neighbor].isMine) {
                ++field[i].content.nearbyMines;
              }
            }
          }

          minesPlaced = true;
        }

        field[index].state = opened;
        if (field[index].isMine) {
          gameOver = true;
        } else {
          queue<int> cells;
          cells.push(index);

          while (!cells.empty()) {
            current = cells.front();
            cells.pop();
            ++openedCount;

            if (field[current].content.nearbyMines != 0) {
              continue;
            }

            for (int neighbor : getNeighbors(current)) {
              if (field[neighbor].state == closed && !field[neighbor].isMine) {
                field[neighbor].state = opened;
                cells.push(neighbor);
              }
            }
          }

          gameWon = openedCount == fieldWidth * fieldHeight - mineCount;
          gameOver = gameWon;
        }
      }
    }

    for (int k = 0; k < 7; ++k) {
      inputHold[k] = input[k];
    }

    fill(screen, screen + screenWidth * screenHeight, L' ');
    for (int y = 0; y < fieldHeight; ++y) {
      row = (4 + y * 2) * screenWidth;
      for (int x = 0; x < fieldWidth; ++x) {
        position = row + 6 + x * 4;
        index = y * fieldWidth + x;
        if (gameOver && field[index].isMine) {
          screen[position] = L'*';
        } else if (field[index].state == flagged) {
          screen[position] = L'F';
        } else if (field[index].state == closed) {
          screen[position] = L'#';
        } else if (field[index].isMine) {
          screen[position] = L'*';
        } else {
          screen[position] = static_cast<wchar_t>(L'0' + field[index].content.nearbyMines);
        }
        if (x == currentX && y == currentY) {
          screen[position - 1] = L'[';
          screen[position + 1] = L']';
        }
      }
    }

    WriteConsoleOutputCharacterW(console, screen, screenWidth * screenHeight, { 0, 0 }, &bytesWritten);
  }

  while (gameOver && !(GetAsyncKeyState(VK_ESCAPE) & 0x8000)) {
    this_thread::sleep_for(50ms);
  }

  CloseHandle(console);
  delete[] screen;
  delete[] field;
  return 0;
}
