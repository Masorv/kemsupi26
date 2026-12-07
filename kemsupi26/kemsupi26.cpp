///************************************************
// * Автор: Мыльников Александр                   *
// * Название: Исключения, тестирование и отладка *
// * Вариант: 17                                  *
// ***********************************************/
//
//#include <iostream>
//#include <stdexcept>
//#include <math.h>
//
//using namespace std;
//
//int main() {
//  try {
//    int number;
//
//    cout << "Please input the number from which the square root will be extracted: ";
//    cin >> number;
//
//  } catch (const invalid_argument& error) {
//    cerr << "Incorrect number format";
//    return 1;
//  } catch (const exception& error){
//    cerr << "The operation could not be completed: "
//      << error.what() << '\n';
//    return 2;
//  }
//
//  cout << sqrt(number);
//
//  return 0;
//}



#include <iostream>

using namespace std;

int main() {
  double firstNumber, secondNumber;
  char operation;

  cout << "Enter the first number: ";
  cin >> firstNumber;

  cout << "Enter the second number: ";
  cin >> secondNumber;

  cout << "Enter an operation (+, -, *, /): ";
  cin >> operation;

  if (operation == '+') {
    cout << "Result: " << firstNumber + secondNumber << endl;
  }
  else if (operation == '-') {
    cout << "Result: " << firstNumber - secondNumber << endl;
  }
  else if (operation == '*') {
    cout << "Result: " << firstNumber * secondNumber << endl;
  }
  else if (operation == '/') {
    if (secondNumber == 0) {
      cout << "Error: division by zero!" << endl;
    }
    else {
      cout << "Result: " << firstNumber / secondNumber << endl;
    }
  }
  else {
    cout << "Error: unknown operation!" << endl;
  }

  return 0;
}