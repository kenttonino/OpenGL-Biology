#include <cstring>
#include <iostream>
#include "./ionic/ionic.hpp"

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
    ionic();
    return 0;
  }

  return 0;
}
