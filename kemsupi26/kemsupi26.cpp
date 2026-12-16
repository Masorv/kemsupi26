/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Змейка                             *
 ***********************************************/

#include <iostream>
#include <string>
#include <vector>

using namespace std;



int main() {
  vector <pair <int, int>> coordinates;
  for (int row = 0; row < 10; ++row) {
    for (int column = 0; column < 20; ++column) {
      if (row == 0 || row == 9 || column == 0 || column == 19) {
        coordinates.push_back(make_pair(column, row));
      } 
    }
  }
  bool flag;
  int startingIndex = 0;
  for (int row = 0; row < 10; ++row) {
    for (int column = 0; column < 20; ++column) {
      flag = false;
      for (int pairIndex = startingIndex; pairIndex < coordinates.size(); ++pairIndex) {
        if (coordinates[pairIndex].first == column && coordinates[pairIndex].second == row) {
          flag = true;
          ++startingIndex;
        }
      }
      cout << (flag ? '#' : ' ');
    }
    cout << '\n';
  }

  return 0;
}