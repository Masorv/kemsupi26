/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Исключения, тестирование и отладка *
 * Вариант: 17                                  *
 ***********************************************/

#include <iostream>
#include <stdexcept>
#include <math.h>

using namespace std;

int main() {
  int number;
  try {
    cout << "Please input the number from which the square root will be extracted: ";
    cin >> number;

    cout << sqrt(number);

  } catch (const invalid_argument& error) {
    cerr << "Incorrect number format";
    return 1;
  } catch (const exception& error){
    cerr << "The operation could not be completed: "
      << error.what() << '\n';
    return 2;
  }

  return 0;
}


