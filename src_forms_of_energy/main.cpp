#include <cstdio>
#include <cstring>
#include <iostream>
using namespace std;

int main(int argc, char** argv) {
  if (argc == 1) {
    cout << "Pass the --example flag, its required." << endl;
    return 1;
  }

  if (strcmp(argv[1], "--example=") == 0) {
    cout << "Pass the --example value." << endl;
    return 1;
  }

  cout << argv[1] << endl;

  return 0;
}
