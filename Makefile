CXX = gcc -g -std=gnu11
WARNING_FLAGS = -Wall -Wextra -Wpedantic
GL_CFLAGS := ${shell pkg-config --cflags glfw3 glew gl}
GL_LIBS := ${shell pkg-config --libs glfw3 glew gl}
MATH_LIBS := -lglfw -L/usr/lib64 -lGLEW -lX11 -lGLU -lGL -lm
PWD = ${shell pwd}

HEADERS_GLOBAL = -I${PWD}/utils_glfw
SOURCE_GLOBAL = ${wildcard ./utils_glfw/*.c}

# --------------------------------------- #
#                                         #
# Scripts for src_chemical_bonds program. #
#                                         #
# --------------------------------------- #
.PHONY: build-chemical-bonds chemical-bonds
HEADERS_CHEMICAL_BONDS = -I${PWD}/src_chemical_bonds/ionic
SOURCE_CHEMICAL_BONDS = ${wildcard ./src_chemical_bonds/ionic/*.c}
build-chemical-bonds:
	${CXX} ${WARNING_FLAGS} ${HEADERS_GLOBAL} ${HEADERS_CHEMICAL_BONDS} ./src_chemical_bonds/main.c ${GL_CFLAGS} ${SOURCE_GLOBAL} ${SOURCE_CHEMICAL_BONDS} -o ./build/src_chemical_bonds ${GL_LIBS} ${MATH_LIBS}
chemical-bonds: build-chemical-bonds
	# valgrind --leak-check=full --leak-resolution=high --track-origins=yes -s ./build/src_chemical_bonds --bonding=${bonding}
	./build/src_chemical_bonds --bonding=${bonding}

# ------------------------------ #
#                                #
# Scripts for src_hello program. #
#                                #
# ------------------------------ #
.PHONY: build-hello hello
build-hello:
	${CXX} ${WARNING_FLAGS} ./src_hello/main.c ${GL_CFLAGS} -o ./build/src_hello ${GL_LIBS}
hello: build-hello
	./build/src_hello
