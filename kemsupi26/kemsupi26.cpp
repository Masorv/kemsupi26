/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Змейка                             *
 ***********************************************/

#include <iostream>
#include <string>
#include <vector>
#include <conio.h>
#include <thread>
#include <chrono>
#include <random>
#include <stdexcept>

using namespace std;

enum tileType {
  wall,
  snakeHead,
  snakeBody,
  apple,
  emptySpace
};

void moveSnake(vector <vector<tileType>>& grid, vector <pair <int, int>>& objectCoordinates, int& nextRow, int& nextColumn, int& snakeLength) {
  swap(
    grid[objectCoordinates[0].first][objectCoordinates[0].second],
    grid[nextRow][nextColumn]
  );

  pair <int, int> temporarySwapPair = objectCoordinates[0];
  pair <int, int> temporarySwapPair1;

  for (int objectIndex = 1; objectIndex < snakeLength; ++objectIndex) {
    swap(
      grid[objectCoordinates[objectIndex].first][objectCoordinates[objectIndex].second],
      grid[objectCoordinates[objectIndex - 1].first][objectCoordinates[objectIndex - 1].second]
    );
  }

  for (int objectIndex = 1; objectIndex < snakeLength; ++objectIndex) {
    temporarySwapPair1 = objectCoordinates[objectIndex];
    objectCoordinates[objectIndex] = temporarySwapPair;
    temporarySwapPair = temporarySwapPair1;
  }

  objectCoordinates[0].first = nextRow;
  objectCoordinates[0].second = nextColumn;
}

pair <int, int> generateRandomBlock(vector <vector<tileType>>& grid, int& rowsNumber, int& columnsNumber, tileType objectType) {

  vector <pair <int, int>> emptyCells;

  for (int row = 1; row < rowsNumber; ++row) {
    for (int column = 1; column < columnsNumber; ++column) {
      if (grid[row][column] == emptySpace) {
        emptyCells.push_back({ row, column });
      }
    }
  }

  if (emptyCells.empty()) {
    return { -1, -1 };
  }

  mt19937 gen(random_device{}());

  uniform_int_distribution <int> cellDistribution(0, emptyCells.size() - 1);

  pair<int, int> coordinates = emptyCells[cellDistribution(gen)];

  grid[coordinates.first][coordinates.second] = objectType;

  return coordinates;
}

bool generateApple(vector <vector<tileType>>& grid, vector <pair <int, int>>& objectCoordinates, int& rowsNumber, int& columnsNumber) {
  objectCoordinates.back() = generateRandomBlock(grid, rowsNumber, columnsNumber, apple);

  return objectCoordinates.back().first != -1;
}

bool generateWall(vector <vector<tileType>>& grid, int& rowsNumber, int& columnsNumber) {
  pair <int, int> wallCoordinates = generateRandomBlock(grid, rowsNumber, columnsNumber, wall);

  return wallCoordinates.first != -1;
}

int main() {
  int rowsNumber, columnsNumber, snakeLength = 5, movedCells = 0;
  bool wallMode = false, wrapMode = false, rotationMode = false;

  cout << "Please, input numbers of rows and columns (min rows = 11, min columns = 3): ";
  cin >> rowsNumber >> columnsNumber;

  cout << "\nSelect game modes (0 - disabled, 1 - enabled):\n";

  cout << "Wall mode: ";
  cin >> wallMode;

  cout << "Wrap mode: ";
  cin >> wrapMode;

  cout << "Rotation mode: ";
  cin >> rotationMode;

  try {
    if (!cin) {
      throw invalid_argument("Invalid mode selection");
    }
  } catch (const invalid_argument& error) {
    cout << error.what() << '\n';
    return 2;
  }

  while (rowsNumber < 11 || columnsNumber < 3) {
    cout << ("The grid is too small!");
    cout << "Please, input numbers of rows and columns: ";
    cin >> rowsNumber >> columnsNumber;
  }

  vector <vector<tileType>> grid (rowsNumber, vector<tileType> (columnsNumber));
  vector <pair <int, int>> objectCoordinates (rowsNumber * columnsNumber);

  for (int row = 0; row < rowsNumber; ++row) {
    for (int column = 0; column < columnsNumber; ++column) {
      if (!wrapMode && (row == 0 || row == rowsNumber - 1 || column == 0 || column == columnsNumber - 1)) {
        grid[row][column] = wall;
      } else {
        grid[row][column] = emptySpace;
      }
    }
  }

  for (int objectIndex = 0; objectIndex < snakeLength; ++objectIndex) {
    objectCoordinates[objectIndex].first = rowsNumber / 2 + objectIndex;
    objectCoordinates[objectIndex].second = columnsNumber / 2;

    if (objectIndex == 0) {
      grid[objectCoordinates[objectIndex].first][objectCoordinates[objectIndex].second] = snakeHead;
    } else {
      grid[objectCoordinates[objectIndex].first][objectCoordinates[objectIndex].second] = snakeBody;
    }
  }

  generateApple(grid, objectCoordinates, rowsNumber, columnsNumber);

  int inputCode = 0, directionRow = -1, directionColumn = 0, newDirectionRow, newDirectionColumn, nextRow, nextColumn, score = 0;
  bool isMoving = false;
  pair<int, int> tailCoordinates;

  while ((true)) {

    cout << "\nYour score is " << score << '\n'
      << "Snake length is " << snakeLength << '\n';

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

    std::this_thread::sleep_for(std::chrono::milliseconds(500));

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

      if (wrapMode) {
        nextRow = (nextRow + rowsNumber) % rowsNumber;
        nextColumn = (nextColumn + columnsNumber) % columnsNumber;
      }

      if (grid[nextRow][nextColumn] == wall) {

        cout << "\nGame Over! Wall colision.\n";
        break;

      } else if (grid[nextRow][nextColumn] == snakeBody) {

        cout << "\nGame Over! Body colision.\n";
        break;

      } else if (grid[nextRow][nextColumn] == apple) {

        score += 5;

        if (!generateApple(grid, objectCoordinates, rowsNumber, columnsNumber)) {
          cout << "\nYou win! No empty cells left.\n";
          break;
        }

        grid[nextRow][nextColumn] = emptySpace;

        tailCoordinates = objectCoordinates[snakeLength - 1];

        moveSnake(grid, objectCoordinates, nextRow, nextColumn, snakeLength);

        if (score % 5 == 0) {
          objectCoordinates[snakeLength] = tailCoordinates;

          grid[tailCoordinates.first][tailCoordinates.second] = snakeBody;

          ++snakeLength;

          if (wallMode) {
            if (!generateWall(grid, rowsNumber, columnsNumber)) {
              cout << "\nYou win! No empty cells left.\n";
              break;
            }
          } 
          if (rotationMode && (score % 10 == 0)) {

            vector<vector<tileType>> rotatedGrid(columnsNumber, vector<tileType>(rowsNumber));

            for (int row = 0; row < rowsNumber; ++row) {
              for (int column = 0; column < columnsNumber; ++column) {
                rotatedGrid[column][rowsNumber - 1 - row] = grid[row][column];
              }
            }

            for (int objectIndex = 0; objectIndex < snakeLength; ++objectIndex) {
              int oldRow = objectCoordinates[objectIndex].first;
              int oldColumn = objectCoordinates[objectIndex].second;

              objectCoordinates[objectIndex].first = oldColumn;
              objectCoordinates[objectIndex].second = rowsNumber - 1 - oldRow;
            }

            int oldAppleRow = objectCoordinates.back().first;
            int oldAppleColumn = objectCoordinates.back().second;

            objectCoordinates.back().first = oldAppleColumn;
            objectCoordinates.back().second = rowsNumber - 1 - oldAppleRow;

            int oldDirectionRow = directionRow;

            directionRow = directionColumn;
            directionColumn = -oldDirectionRow;

            grid.swap(rotatedGrid);

            swap(rowsNumber, columnsNumber);

          }
        }

      } else {

        moveSnake(grid, objectCoordinates, nextRow, nextColumn, snakeLength);

      }

    }
    system("cls");
  }

  return 0;
}
