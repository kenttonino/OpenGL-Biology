#include <cstring>
#include <iostream>

int main(int argc, char** argv) {
  if (argc == 1) {
    std::cout << "Pass --bonding flag, its required." << std::endl;
    return 1;
  }


  if (strcmp(argv[1], "--bonding=") == 0) {
    std::cout << "Pass --bonding value." << std::endl;
    return 1;
  }

  if (strcmp(argv[1], "--bonding=ionic") == 0) {
    std::cout << "Testing ionic bonding blocks." << std::endl;
  }

  return 0;
}
