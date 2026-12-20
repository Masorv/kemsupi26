/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Змейка                             *
 ***********************************************/

#include <iostream>
#include <string>
#include <vector>
#include <conio.h>
#include <windows.h>
#include <thread>
#include <chrono>

using namespace std;

enum blockType {
  wall,
  snakeHead,
  snakeBody,
  apple,
  emptySpace
};

int main() {
  int rowsNumber, columnsNumber;

  cout << "Please, input numbers of rows and columns: ";
  cin >> rowsNumber >> columnsNumber;

  vector <vector<blockType>> grid (rowsNumber, vector<blockType> (columnsNumber));
  vector <pair <int, int>> objectCoordinates ((rowsNumber - 2) * (columnsNumber - 2));

  objectCoordinates[0].first = rowsNumber / 2;
  objectCoordinates[0].second = columnsNumber / 2;

  for (int row = 0; row < rowsNumber; ++row) {
    for (int column = 0; column < columnsNumber; ++column) {
      if (row == 0 || row == rowsNumber - 1 || column == 0 || column == columnsNumber - 1) {
        grid[row][column] = wall;
      } else {
        grid[row][column] = emptySpace;
      }
    }
  }

  grid[objectCoordinates[0].first][objectCoordinates[0].second] = snakeHead;

  int inputCode = 10000;

  while ((true)) {
    for (int row = 0; row < rowsNumber; ++row) {
      for (int column = 0; column < columnsNumber; ++column) {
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

    std::this_thread::sleep_for(std::chrono::seconds(1));
    if (_kbhit()) {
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
          default:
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
          default:
            break;
        }
      }
    } else {
      switch (inputCode) {
        case 72:
        case 'w':
          swap(grid[objectCoordinates[0].first][objectCoordinates[0].second], grid[objectCoordinates[0].first - 1][objectCoordinates[0].second]);
          --objectCoordinates[0].first;
          break;
        case 80:
        case 's':
          swap(grid[objectCoordinates[0].first][objectCoordinates[0].second], grid[objectCoordinates[0].first + 1][objectCoordinates[0].second]);
          ++objectCoordinates[0].first;
          break;
        case 75:
        case 'a':
          swap(grid[objectCoordinates[0].first][objectCoordinates[0].second], grid[objectCoordinates[0].first][objectCoordinates[0].second - 1]);
          --objectCoordinates[0].second;
          break;
        case 77:
        case 'd':
          swap(grid[objectCoordinates[0].first][objectCoordinates[0].second], grid[objectCoordinates[0].first][objectCoordinates[0].second + 1]);
          ++objectCoordinates[0].second;
          break;
        default:
          break;
      }
    }
    system("cls");
  }

  return 0;
}