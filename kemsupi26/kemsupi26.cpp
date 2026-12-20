/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Змейка                             *
 ***********************************************/

#include <iostream>
#include <string>
#include <vector>
#include <conio.h>

using namespace std;

enum blockType {
  wall,
  snakeHead,
  snakeBody,
  apple,
  emptySpace
};

int main() {
  vector <vector<blockType>> grid (10, vector<blockType> (10));
  vector <pair <int, int>> objectCoordinates (64);

  objectCoordinates[0].first = 4;
  objectCoordinates[0].second = 5;

  for (int row = 0; row < 10; ++row) {
    for (int column = 0; column < 10; ++column) {
      if (row == 0 || row == 9 || column == 0 || column == 9) {
        grid[row][column] = wall;
      } else {
        grid[row][column] = emptySpace;
      }
    }
  }

  grid[objectCoordinates[0].first][objectCoordinates[0].second] = snakeHead;

  int inputCode;

  while ((true)) {
    for (int row = 0; row < 10; ++row) {
      for (int column = 0; column < 10; ++column) {
        switch (grid[row][column]) {
          case wall:
            cout << '#';
            break;
          case snakeHead:
            cout << 'O';
            break;
          case snakeBody:
            cout << 'o';
            break;
          case apple:
            cout << '*';
            break;
          case emptySpace:
            cout << ' ';
            break;
          default:
            cout << 'e';
            break;
        }
      }
      cout << '\n';
    }

    inputCode = _getch();

    if (inputCode == 224 || inputCode == 0) {
      inputCode = _getch();
      switch (inputCode) {
        case 72:
          swap(grid[objectCoordinates[0].first][objectCoordinates[0].second], grid[objectCoordinates[0].first - 1][objectCoordinates[0].second]);
          --objectCoordinates[0].first;
          break;
        case 80:
          swap(grid[objectCoordinates[0].first][objectCoordinates[0].second], grid[objectCoordinates[0].first + 1][objectCoordinates[0].second]);
          ++objectCoordinates[0].first;
          break;
        case 75:
          swap(grid[objectCoordinates[0].first][objectCoordinates[0].second], grid[objectCoordinates[0].first][objectCoordinates[0].second - 1]);
          --objectCoordinates[0].second;
          break;
        case 77:
          swap(grid[objectCoordinates[0].first][objectCoordinates[0].second], grid[objectCoordinates[0].first][objectCoordinates[0].second + 1]);
          ++objectCoordinates[0].second;
          break;
      }
    } else {
      switch (inputCode) {
      case 'w':
        swap(grid[objectCoordinates[0].first][objectCoordinates[0].second], grid[objectCoordinates[0].first - 1][objectCoordinates[0].second]);
        --objectCoordinates[0].first;
        break;
      case 's':
        swap(grid[objectCoordinates[0].first][objectCoordinates[0].second], grid[objectCoordinates[0].first + 1][objectCoordinates[0].second]);
        ++objectCoordinates[0].first;
        break;
      case 'a':
        swap(grid[objectCoordinates[0].first][objectCoordinates[0].second], grid[objectCoordinates[0].first][objectCoordinates[0].second - 1]);
        --objectCoordinates[0].second;
        break;
      case 'd':
        swap(grid[objectCoordinates[0].first][objectCoordinates[0].second], grid[objectCoordinates[0].first][objectCoordinates[0].second + 1]);
        ++objectCoordinates[0].second;
        break;
      }
    }
  }

  return 0;
}