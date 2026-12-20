/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Змейка                             *
 ***********************************************/

#include <iostream>
#include <string>
#include <vector>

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

  for (int row = 0; row < 10; ++row) {
    for (int column = 0; column < 10; ++column) {
      if (row == 0 || row == 9 || column == 0 || column == 9) {
        grid[row][column] = wall;
      } else {
        grid[row][column] = emptySpace;
      }
    }
  }

  grid[4][5] = snakeHead;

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

  return 0;
}