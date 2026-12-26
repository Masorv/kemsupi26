/************************************************
 * Автор: Мыльников Александр                   *
 * Название: 2048                               *
 ***********************************************/

#include <iostream>

using namespace std;

short screenWidth = 80;
short screenHeight = 30;
int fieldWidth;
int fieldHeight;
int* field = nullptr;

int main() {
  int target;
  cout << "Enter field height and width (1-20): ";
  while (!(cin >> fieldHeight >> fieldWidth) || fieldHeight < 1 || fieldHeight > 20 ||
    fieldWidth < 1 || fieldWidth > 20 || fieldWidth * fieldHeight < 2) {
    cout << "Invalid field size!\n";
  }

  cout << "Enter target (power of two, e.g. 128 or 2048): ";
  while (!(cin >> target) || target < 2 || target >(1 << 30) || (target & (target - 1)) != 0) {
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

  return 0;
}
