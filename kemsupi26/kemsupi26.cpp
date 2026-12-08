/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Исключения, тестирование и отладка *
 * Вариант: 17                                  *
 ***********************************************/

#include <iostream>
#include <stdexcept>
#include <math.h>
#include <string>

using namespace std;

int main() {
  string input;
  int number;
  double result;
  size_t position;

  try {
    cout << "Enter an integer from 0 to 10000: ";
    cin >> input;

    number = stoi(input, &position);

    if (position != input.length()) {
      throw invalid_argument("Invalid number format!");
    }

    if (number < 0 || number > 10000) {
      throw out_of_range("Number is out of range!");
    }

    result = sqrt(number);

    cout << "Square root: " << result << '\n';

    if (result == static_cast<int>(result)) {
      cout << "The number is a perfect square." << '\n';
    } else {
      cout << "The number is not a perfect square." << '\n';
    }

  } catch (const invalid_argument& error) {
    cerr << "Error: " << error.what() << '\n';
    return 1;
  } catch (const out_of_range& error) {
    cerr << "Error: " << error.what() << '\n';
    return 2;
  }

  return 0;
}

