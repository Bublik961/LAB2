#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
  string line;
  int lineNumber = 0;
  int errorsCount = 0;
  size_t level = 0;
  string filename = "Lab2.cpp";
  if (argc > 1) {
    filename = argv[1];
  }

  ifstream file(filename);
  if (!file.is_open()) {
    cout << "cannot open file: " << filename << endl;
    return 0;
  }

  while (getline(file, line)) {
    lineNumber++;
    size_t firstChar = line.find_first_not_of(" \t\r\n");
    if (firstChar == string::npos) {
      continue;
    }

  if (line[firstChar] == '}' && level > 0) {
    level--;
  }

  if (line.find('\t') < firstChar) {
    cout << filename << "(" << lineNumber << "): error: using tabulation instead of spaces\n";
    errorsCount++;
  }
  else if (firstChar != level * 2) {
    cout << filename << "(" << lineNumber << "): error: expected " << level * 2 << " spaces\n";
    errorsCount++;
  }

  if (line.find('{') != string::npos) {
    level++;
  }

  string trimmed = line.substr(firstChar);
  if (trimmed.find("//") != 0 && line.find("while(") != string::npos) {
    cout << filename << "(" << lineNumber << "): error: space is missing between while and (\n";
    errorsCount++;
  }
}

if (errorsCount > 0) {
  cout << "\nErrors found: " << errorsCount << ". Build stopped.\n";
  return 1;
}
cout << "Style check completed.\n";

return 0;
}