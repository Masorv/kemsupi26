/************************************************
 * Автор: Мыльников Александр                   *
 * Название: 2048                               *
 ***********************************************/

#include <iostream>
#include <Windows.h>
#include <random>
#include <thread>
#include <chrono>
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

short screenWidth = 80;
short screenHeight = 30;
int fieldWidth;
int fieldHeight;
int* field = nullptr;

bool canMove(int offset) {
  if (offset != 1 && offset != -1 && offset != fieldWidth && offset != -fieldWidth) {
    return false;
  }

  for (int y = 1; y < fieldHeight - 1; ++y) {
    for (int x = 1; x < fieldWidth - 1; ++x) {
      int fieldIndex = y * fieldWidth + x;
      int nextIndex = fieldIndex + offset;

      if (field[fieldIndex] != 0 && field[nextIndex] != '#') {
        if (field[nextIndex] == 0 || field[nextIndex] == field[fieldIndex]) {
          return true;
        }
      }
    }
  }
  return false;
}

long long moveTiles(int offset) {
  if (offset != 1 && offset != -1 && offset != fieldWidth && offset != -fieldWidth) {
    return 0;
  }

  vector<bool> merged(fieldWidth * fieldHeight, false);
  long long score = 0;

  int startX = offset == 1 ? fieldWidth - 2 : 1;
  int startY = offset == fieldWidth ? fieldHeight - 2 : 1;
  int stepX = offset == 1 ? -1 : 1;
  int stepY = offset == fieldWidth ? -1 : 1;
  int fieldIndex, nextIndex;

  for (int y = startY; y > 0 && y < fieldHeight - 1; y += stepY) {
    for (int x = startX; x > 0 && x < fieldWidth - 1; x += stepX) {
      fieldIndex = y * fieldWidth + x;
      if (field[fieldIndex] == 0) {
        continue;
      }

      nextIndex = fieldIndex + offset;
      while (field[nextIndex] == 0) {
        field[nextIndex] = field[fieldIndex];
        field[fieldIndex] = 0;
        fieldIndex = nextIndex;
        nextIndex += offset;
      }

      if (field[nextIndex] != '#' && field[nextIndex] == field[fieldIndex] && !merged[nextIndex]) {
        field[nextIndex] *= 2;
        field[fieldIndex] = 0;
        merged[nextIndex] = true;
        score += field[nextIndex];
      }
    }
  }
  return score;
}

void addTile(mt19937& generator) {
  vector<int> emptyCells;
  for (int i = 0; i < fieldWidth * fieldHeight; ++i) {
    if (field[i] == 0) {
      emptyCells.push_back(i);
    }
  }
  if (!emptyCells.empty()) {
    uniform_int_distribution<int> cellIndexDistribution(0, static_cast<int>(emptyCells.size()) - 1);
    field[emptyCells[cellIndexDistribution(generator)]] = 2;
  }
}



int main() {
  int target;
  cout << "Enter field height and width (1-20): ";
  while (!(cin >> fieldHeight >> fieldWidth) || fieldHeight < 1 || fieldHeight > 20 ||
    fieldWidth < 1 || fieldWidth > 20 || fieldWidth * fieldHeight < 2) {
    cout << "Invalid field size!\n";
  }

  cout << "Enter target (power of two, e.g. 128 or 2048): ";
  while (!(cin >> target) || target < 2 || target > (1 << 30) || (target & (target - 1)) != 0) {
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
  HANDLE originalConsole = GetStdHandle(STD_OUTPUT_HANDLE);
  HANDLE console = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
  SetConsoleActiveScreenBuffer(console);
  DWORD bytesWritten = 0;

  SMALL_RECT rect = { 0, 0, screenWidth - 1, screenHeight - 1 };

  SetConsoleWindowInfo(console, TRUE, &rect);
  SetConsoleScreenBufferSize(console, { screenWidth, screenHeight });

  mt19937 generator(random_device{}()), previousGenerator;
  addTile(generator);
  addTile(generator);

  bool gameOver = false, input[6] = {}, inputHold[6] = {}, canUndo = false, moved, gameWon = false;
  int screenX, screenY, tile, wallWidth, textLength, offset, screenIndex, scoreLength, targetLength;
  long long score = 0, previousScore = 0, oldScore;
  vector<int> previousField, oldField(fieldWidth * fieldHeight);

  while (!gameOver) {
    this_thread::sleep_for(50ms);

    for (int k = 0; k < 6; ++k) {                          // Up  R   L   D  Z escape
      input[k] = (0x8000 & GetAsyncKeyState((unsigned char)("\x26\x27\x25\x28Z\x1B"[k]))) != 0;
    }

    if (input[5] && !inputHold[5]) {
      break;
    } else {
      copy(field, field + fieldWidth * fieldHeight, oldField.begin());
      oldScore = score;
      moved = false;

      if (input[0] && !inputHold[0] && canMove(-fieldWidth)) {
        score += moveTiles(-fieldWidth);
        moved = true;
      }

      if (input[1] && !inputHold[1] && canMove(1)) {
        score += moveTiles(1);
        moved = true;
      }

      if (input[2] && !inputHold[2] && canMove(-1)) {
        score += moveTiles(-1);
        moved = true;
      }

      if (input[3] && !inputHold[3] && canMove(fieldWidth)) {
        score += moveTiles(fieldWidth);
        moved = true;
      }

      if (input[4] && !inputHold[4]) {
        if (canUndo) {
          for (int i = 0; i < fieldWidth * fieldHeight; ++i) {
            field[i] = previousField[i];
          }
          score = previousScore;
          generator = previousGenerator;
          canUndo = false;
        }
      }

      if (moved) {
        previousField = oldField;
        previousScore = oldScore;
        previousGenerator = generator;
        canUndo = true;
        addTile(generator);
      }
    }

    for (int k = 0; k < 6; ++k) {
      inputHold[k] = input[k];
    }

    for (int i = 0; i < fieldWidth * fieldHeight; ++i) {
      if (field[i] != '#' && field[i] >= target) {
        gameWon = true;
      }
    }

    gameOver = gameWon || !(canMove(1) || canMove(-1) || canMove(fieldWidth) || canMove(-fieldWidth));

    for (int i = 0; i < screenWidth * screenHeight; ++i) {
      screen[i] = L' ';
    }

    for (int y = 0; y < fieldHeight; ++y) {
      for (int x = 0; x < fieldWidth; ++x) {
        screenX = x == 0 ? 2 : 3 + (x - 1) * tileWidth;
        screenY = y + 2;
        tile = field[y * fieldWidth + x];

        if (tile == '#') {
          wallWidth = (x == 0 || x == fieldWidth - 1) ? 1 : tileWidth;
          for (int i = 0; i < wallWidth; ++i) {
            screen[screenY * screenWidth + screenX + i] = L'#';
          }
        } else {
          textLength = tile == 0 ? 1 : static_cast<int>(to_wstring(tile).size());
          offset = (tileWidth - textLength) / 2;
          screenIndex = screenY * screenWidth + screenX + offset;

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

    scoreLength = 7 + static_cast<int>(to_wstring(score).size());
    swprintf_s(&screen[2 * screenWidth + panelX], scoreLength + 1, L"SCORE: %lld", score);

    targetLength = 8 + static_cast<int>(to_wstring(target).size()); 
    swprintf_s(&screen[4 * screenWidth + panelX], targetLength + 1, L"TARGET: %d", target);

    swprintf_s(&screen[6 * screenWidth + panelX], 15, L"Arrows - move");
    swprintf_s(&screen[7 * screenWidth + panelX], 9, L"Z - undo");
    swprintf_s(&screen[8 * screenWidth + panelX], 11, L"Esc - quit");

    if (gameOver) {
      if (gameWon) {
        swprintf_s(&screen[10 * screenWidth + 5], 9, L"You win!");
        swprintf_s(&screen[11 * screenWidth + 5], 11, L"Press escape to exit");
      } else {
        swprintf_s(&screen[10 * screenWidth + 5], 11, L"Game over!");
        swprintf_s(&screen[11 * screenWidth + 5], 11, L"Press escape to exit");
      }
    }

    WriteConsoleOutputCharacter(console, screen, screenWidth * screenHeight, { 0,0 }, &bytesWritten);
  }

  while (gameOver && !(GetAsyncKeyState('\x1B') & 0x8000)) {
    this_thread::sleep_for(50ms);
  }

  SetConsoleActiveScreenBuffer(originalConsole);
  CloseHandle(console);
  delete[] screen;
  delete[] field;

  system("cls");

  if (gameOver) {
    cout << (gameWon ? "You win! " : "Game over! ");
  }
  cout << "Score: " << score << '\n';

  system("pause");

  return 0;
}
