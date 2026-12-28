/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Сапёр                              *
 ***********************************************/

#include <iostream>

using namespace std;

enum tileType {
  closed,
  opened,
  flagged
};

struct Cell {
  tileType state;
  bool isMine;
  int nearbyMines;
  int mineNumber;
};

int fieldWidth = 9;
int fieldHeight = 8;
Cell* field = nullptr;

int main() {
  field = new Cell[fieldWidth * fieldHeight];

  for (int x = 0; x < fieldWidth; ++x) {
    for (int y = 0; y < fieldHeight; ++y) {
      field[y * fieldWidth + x] = { closed, false, 0, 0 };
    }
  }

  delete[] field;
  return 0;
}
