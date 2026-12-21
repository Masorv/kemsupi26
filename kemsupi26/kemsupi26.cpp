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
#include <random>
#include <stdexcept>

using namespace std;

enum blockType {
  wall,
  snakeHead,
  snakeBody,
  apple,
  emptySpace
};

void snakeBodyMovement(vector <vector<blockType>>& grid, vector <pair <int, int>>& objectCoordinates) {
  pair <int, int> temporarySwapPair = objectCoordinates[0];
  pair <int, int> temporarySwapPair1;

  for (int objectIndex = 1; objectIndex < 5; ++objectIndex) {
    swap(
      grid[objectCoordinates[objectIndex].first][objectCoordinates[objectIndex].second], 
      grid[objectCoordinates[objectIndex - 1].first][objectCoordinates[objectIndex - 1].second]
    );
  }

  for (int objectIndex = 1; objectIndex < 5; ++objectIndex) {
    temporarySwapPair1 = objectCoordinates[objectIndex];
    objectCoordinates[objectIndex] = temporarySwapPair;
    temporarySwapPair = temporarySwapPair1;
  }
}

void validateGridSize(int rows, int columns) {
  if (rows < 11 || columns < 3) {
    throw invalid_argument("The grid is too small!");
  }
}

int main() {
  int rowsNumber, columnsNumber;

  cout << "Please, input numbers of rows and columns: ";
  cin >> rowsNumber >> columnsNumber;

  try {
    validateGridSize(rowsNumber, columnsNumber);
  } catch (const exception& error) {
    cout << error.what() << '\n';
    return 1;
  }
  
  

  vector <vector<blockType>> grid (rowsNumber, vector<blockType> (columnsNumber));
  vector <pair <int, int>> objectCoordinates ((rowsNumber - 2) * (columnsNumber - 2));

  for (int row = 0; row < rowsNumber; ++row) {
    for (int column = 0; column < columnsNumber; ++column) {
      if (row == 0 || row == rowsNumber - 1 || column == 0 || column == columnsNumber - 1) {
        grid[row][column] = wall;
      } else {
        grid[row][column] = emptySpace;
      }
    }
  }

  for (int objectIndex = 0; objectIndex < 5; ++objectIndex) {
    objectCoordinates[objectIndex].first = rowsNumber / 2 + objectIndex;
    objectCoordinates[objectIndex].second = columnsNumber / 2;

    if (objectIndex == 0) {
      grid[objectCoordinates[objectIndex].first][objectCoordinates[objectIndex].second] = snakeHead;
    } else {
      grid[objectCoordinates[objectIndex].first][objectCoordinates[objectIndex].second] = snakeBody;
    }
  }

  int inputCode = 0, directionRow = -1, directionColumn = 0, newDirectionRow, newDirectionColumn, nextRow, nextColumn;
  bool isMoving = false;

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
            inputCode = 'w';
            break;
          case 80:
            inputCode = 's';
            break;
          case 75:
            inputCode = 'a';
            break;
          case 77:
            inputCode = 'd';
            break;
          default:
            inputCode = 0;
            break;
        }
      }

      if (inputCode == 27) {
        break;
      }

      newDirectionRow = 0;
      newDirectionColumn = 0;

      switch (inputCode) {
        case 'w':
          newDirectionRow = -1;
          break;
        case 's':
          newDirectionRow = 1;
          break;
        case 'a':
          newDirectionColumn = -1;
          break;
        case 'd':
          newDirectionColumn = 1;
          break;
        default:
          break;
      }

      if (newDirectionRow != 0 || newDirectionColumn != 0) {
        if (newDirectionRow != -directionRow || newDirectionColumn != -directionColumn) {

          directionRow = newDirectionRow;
          directionColumn = newDirectionColumn;
          isMoving = true;
        }
      }
    }
    
    if (isMoving) {
      nextRow = objectCoordinates[0].first + directionRow;
      nextColumn = objectCoordinates[0].second + directionColumn;

      if (grid[nextRow][nextColumn] == wall) {

        cout << "\nGame Over! Wall colision.\n";
        break;

      } else if (grid[nextRow][nextColumn] == snakeBody) {

        cout << "\nGame Over! Body colision.\n";
        break;

      } else {

        swap(
          grid[objectCoordinates[0].first][objectCoordinates[0].second],
          grid[nextRow][nextColumn]
        );

        snakeBodyMovement(grid, objectCoordinates);

        objectCoordinates[0].first = nextRow;
        objectCoordinates[0].second = nextColumn;
      }

    }
    system("cls");
  }

  return 0;
}
