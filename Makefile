CXX = g++ -g -std=c++17
WARNING_FLAGS = -Wall -Wextra -Wpedantic
GL_CFLAGS := ${shell pkg-config --cflags glfw3 glew gl}
GL_LIBS := ${shell pkg-config --libs glfw3 glew gl}
PWD = ${shell pwd}

HEADERS_GLOBAL = -I${PWD}/utils_glfw
SOURCE_GLOBAL = ${wildcard ./utils_glfw/*.cpp}

# --------------------------------------- #
#                                         #
# Scripts for src_chemical_bonds program. #
#                                         #
# --------------------------------------- #
.PHONY: build-chemical-bonds chemical-bonds
HEADERS_CHEMICAL_BONDS = -I${PWD}/src_chemical_bonds/ionic
SOURCE_CHEMICAL_BONDS = ${wildcard ./src_chemical_bonds/ionic/*.cpp}
build-chemical-bonds:
	${CXX} ${WARNING_FLAGS} ${HEADERS_GLOBAL} ${HEADERS_CHEMICAL_BONDS} ./src_chemical_bonds/main.cpp ${GL_CFLAGS} ${SOURCE_GLOBAL} ${SOURCE_CHEMICAL_BONDS} -o ./build/src_chemical_bonds ${GL_LIBS}
chemical-bonds: build-chemical-bonds
	./build/src_chemical_bonds --bonding=${bonding}

# ------------------------------ #
#                                #
# Scripts for src_hello program. #
#                                #
# ------------------------------ #
.PHONY: build-hello hello
build-hello:
	${CXX} ${WARNING_FLAGS} ./src_hello/main.cpp ${GL_CFLAGS} -o ./build/src_hello ${GL_LIBS}
hello: build-hello
	./build/src_hello
