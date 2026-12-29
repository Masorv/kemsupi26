/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Робот на складе                    *
 ***********************************************/

#include <iostream>
#include <Windows.h>
#include <vector>
#include <thread>
#include <chrono>
#include <string>
#include <fstream>
#include <stdexcept>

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

struct Move {
  int dx, dy;
  bool pushed;
};

vector<Move> history;

bool validLevel(const vector<string>& checkedField) {
  if (checkedField.empty() || checkedField.size() > 26 || checkedField[0].empty() || checkedField[0].size() > 22) {
    return false;
  }

  int robots = 0, boxes = 0, goals = 0;
  for (const string& row : checkedField) {
    if (row.size() != checkedField[0].size() || row.find_first_not_of(tileSymbols) != string::npos) {
      return false;
    }
    for (char tile : row) {
      if (tile == '@' || tile == '+') {
        ++robots;
      }
      if (tile == '$' || tile == '*') {
        ++boxes;
      }
      if (tile == '.' || tile == '+' || tile == '*') {
        ++goals;
      }
    }
  }
  return robots == 1 && boxes > 0 && boxes == goals;
}

bool readLevel(const string& fileName, vector<string>& staticField) {
  ifstream file(fileName);
  if (!file) {
    return false;
  }

  staticField.clear();
  string row;
  while (getline(file, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    if (staticField.empty() && row.compare(0, 3, "\xEF\xBB\xBF") == 0) {
      row.erase(0, 3);
    }
    staticField.push_back(row);
    if (staticField.size() > 26) {
      return false;
    }
  }
  return file.eof() && validLevel(staticField);
}

void loadField(const vector<string>& staticField) {
  fieldWidth = static_cast<int>(staticField[0].size());
  fieldHeight = static_cast<int>(staticField.size());
  delete[] field;
  field = new tileType[fieldWidth * fieldHeight];
  int index;

  for (int y = 0; y < fieldHeight; ++y) {
    for (int x = 0; x < fieldWidth; ++x) {
      index = y * fieldWidth + x;
      field[index] = static_cast<tileType>(tileSymbols.find(staticField[y][x]));
      if (field[index] == robot || field[index] == robotOnTarget) {
        robotIndex = index;
      }
    }
  }
}

bool isTarget(tileType tile) {
  return tile == target || tile == boxOnTarget || tile == robotOnTarget;
}

int nextCell(int index, int dx, int dy) {
  int x = index % fieldWidth + dx;
  int y = index / fieldWidth + dy;
  if (x < 0 || x >= fieldWidth || y < 0 || y >= fieldHeight) {
    return -1;
  }
  return y * fieldWidth + x;
}


bool moveRobot(int dx, int dy, bool replay = false) {
  int next = nextCell(robotIndex, dx, dy);
  if (next == -1 || field[next] == wall) {
    return false;
  }

  bool pushed = field[next] == box || field[next] == boxOnTarget;
  if (pushed) {
    int behind = nextCell(next, dx, dy);
    if (behind == -1 || (field[behind] != emptySpace && field[behind] != target)) {
      return false;
    }
    field[behind] = field[behind] == target ? boxOnTarget : box;
  }

  field[robotIndex] = isTarget(field[robotIndex]) ? target : emptySpace;
  field[next] = isTarget(field[next]) ? robotOnTarget : robot;
  robotIndex = next;
  if (!replay) {
    history.push_back({ dx, dy, pushed });
  }
  return true;
}

void undoMove() {
  if (history.empty()) {
    return;
  }
  Move last = history.back();
  history.pop_back();

  int previous = nextCell(robotIndex, -last.dx, -last.dy);
  if (last.pushed) {
    int boxIndex = nextCell(robotIndex, last.dx, last.dy);
    field[boxIndex] = isTarget(field[boxIndex]) ? target : emptySpace;
    field[robotIndex] = isTarget(field[robotIndex]) ? boxOnTarget : box;
  } else {
    field[robotIndex] = isTarget(field[robotIndex]) ? target : emptySpace;
  }
  robotIndex = previous;
  field[robotIndex] = field[robotIndex] == target ? robotOnTarget : robot;
}

bool hasWon() {
  for (int tileIndex = 0; tileIndex < fieldWidth * fieldHeight; ++tileIndex) {
    if (field[tileIndex] == box) {
      return false;
    }
  }
  return true;
}

int main() {
  vector<string> staticField = {
    "###########",
    "#    #    #",
    "#  $   .  #",
    "# @  #    #",
    "#  $   .  #",
    "#    #    #",
    "###########"
  };

  cout << "1 - Built-in level\n"
    <<"2 - Load level.txt\n"
    <<"3 - Load another file\n";

  short choice;
  string fileName;
  while (true) {
    cout << "Select level: ";
    try {
      if (!(cin >> choice)) {
        throw invalid_argument ("Invalid input");
      }
    } 
    catch (invalid_argument& error) {
      cerr << error.what() << '\n';
      return 1;
    }
    
    if (choice == 1) {
      break;
    }
    if (choice != 2 && choice != 3) {
      continue;
    }

    fileName = "level.txt";
    if (choice == 3) {
      cout << "File path: ";
      if (!getline(cin, fileName)) {
        return 0;
      }
    }
    vector<string> newRows;
    if (readLevel(fileName, newRows)) {
      staticField = newRows;
      break;
    }
    cout << "Cannot read level. Use a rectangle up to 22 columns and 26 rows.\n"
      << "Use # @ $ . + * and spaces, one robot and equal boxes and goals.\n";
  }

  loadField(staticField);

  wchar_t* screen = new wchar_t[screenWidth * screenHeight];
  for (int i = 0; i < screenWidth * screenHeight; ++i) {
    screen[i] = L' ';
  }
  HANDLE console = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
  SetConsoleActiveScreenBuffer(console);
  DWORD bytesWritten = 0;

  SMALL_RECT rect = { 0, 0, screenWidth - 1, screenHeight - 1 };

  SetConsoleWindowInfo(console, TRUE, &rect);
  SetConsoleScreenBufferSize(console, { screenWidth, screenHeight });

  bool gameOver = false, replay = false;
  int panelX = fieldWidth * 2 + 5;
  bool input[8] = {}, inputHold[8] = {};
  int replayStep = 0, replayTicks = 0;

  while (!gameOver) {
    this_thread::sleep_for(50ms);

    for (int k = 0; k < 8; ++k) {                          // Up  R   L   D   escZR spacebar
      input[k] = (0x8000 & GetAsyncKeyState((unsigned char)("\x26\x27\x25\x28\x1BZR\x20"[k]))) != 0;
    }
    if (input[4] && !inputHold[4]) {
      break;
    }
    if (replay) {
      if (++replayTicks >= 6) {
        Move step = history[replayStep];
        moveRobot(step.dx, step.dy, true);
        ++replayStep;
        replayTicks = 0;
        replay = replayStep < static_cast<int>(history.size());
      }
    } else if (input[5] && !inputHold[5]) {
      undoMove();
    } else if (input[6] && !inputHold[6] && !history.empty()) {
      loadField(staticField);
      replay = true;
      replayStep = 0;
      replayTicks = 0;
    } else if (input[7] && !inputHold[7]) {
      loadField(staticField);
      history.clear();
    } else if (!hasWon()) {
      if (input[0] && !inputHold[0]) {
        moveRobot(0, -1);
      }
      else if (input[1] && !inputHold[1]) {
        moveRobot(1, 0);
      }
      else if (input[2] && !inputHold[2]) {
        moveRobot(-1, 0);
      }
      else if (input[3] && !inputHold[3]) {
        moveRobot(0, 1);
      }
    }
    
    int moves = replay ? replayStep : static_cast<int>(history.size());
    for (int k = 0; k < 8; ++k) {
      inputHold[k] = input[k];
    }

    for (int y = 0; y < fieldHeight; ++y) {
      for (int x = 0; x < fieldWidth; ++x) {
        screen[(y + 2) * screenWidth + x * 2 + 2] = tileSymbols[field[y * fieldWidth + x]];
      }
    }

    swprintf_s(&screen[2 * screenWidth + panelX], 8 + static_cast<int>(to_wstring(moves).size()), L"MOVES: %d", moves);
    swprintf_s(&screen[8 * screenWidth + panelX], 14, L"Arrows - move");
    swprintf_s(&screen[4 * screenWidth + panelX], 29, L"@ Robot    $ Box    . Target");
    swprintf_s(&screen[5 * screenWidth + panelX], 18, L"+ Robot on target");
    swprintf_s(&screen[6 * screenWidth + panelX], 16, L"* Box on target");
    swprintf_s(&screen[9 * screenWidth + panelX], 23, L"Z - undo    R - replay");
    swprintf_s(&screen[10 * screenWidth + panelX], 16, L"Space - restart");
    swprintf_s(&screen[11 * screenWidth + panelX], 11, L"Esc - quit");
    if (replay) {
      swprintf_s(&screen[13 * screenWidth + panelX], 15 + static_cast<int>(to_wstring(moves).size())
        + static_cast<int>(history.size()), L"Replaying: %d / %d", moves, static_cast<int>(history.size()));
    }
    else if (hasWon()) {
      swprintf_s(&screen[13 * screenWidth + panelX], 16, L"Level complete!");
      swprintf_s(&screen[14 * screenWidth + panelX], 19, L"Z - undo last move");
    }

    WriteConsoleOutputCharacter(console, screen, screenWidth * screenHeight, { 0,0 }, &bytesWritten);
  }

  CloseHandle(console);
  delete[] screen;
  delete[] field;
  field = nullptr;

  return 0;
}
