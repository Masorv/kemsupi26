/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Робот на складе                    *
 ***********************************************/

#include <iostream>
#include <vector>

using namespace std;

enum tileType {
  wall,
  robot,
  box,
  target,
  boxOnTarget,
  robotOnTarget,
  emptySpace
};

short screenWidth = 80;
short screenHeight = 30;
int fieldWidth, fieldHeight, robotIndex;
tileType* field = nullptr;
string tileSymbols = "#@$.*+ ";

int main() {
  vector<string> rows = {
    "###########",
    "#    #    #",
    "#  $   .  #",
    "# @  #    #",
    "#  $   .  #",
    "#    #    #",
    "###########"
  };

  fieldWidth = static_cast<int>(rows[0].size());
  fieldHeight = static_cast<int>(rows.size());
  delete[] field;
  field = new tileType[fieldWidth * fieldHeight];

  for (int y = 0; y < fieldHeight; ++y) {
    for (int x = 0; x < fieldWidth; ++x) {
      int index = y * fieldWidth + x;
      field[index] = static_cast<tileType>(tileSymbols.find(rows[y][x]));
      if (field[index] == robot || field[index] == robotOnTarget) {
        robotIndex = index;
      }
    }
  }

  return 0;
}
