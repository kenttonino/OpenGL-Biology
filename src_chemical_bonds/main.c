#include <string.h>
#include <stdio.h>
#include "./ionic/ionic.hpp"

int main(int argc, char** argv) {
  if (argc == 1) {
    printf("Pass --bonding flag, its required. \n");
    return 1;
  }

  if (strcmp(argv[1], "--bonding=") == 0) {
    printf("Pass --bonding value. \n");
    return 1;
  }

  if (strcmp(argv[1], "--bonding=ionic") == 0) {
    ionic();
    return 0;
  }

  return 0;
}
