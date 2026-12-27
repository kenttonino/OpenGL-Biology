CXX = g++ -g -std=c++17
WARNING_FLAGS = -Wall -Wextra -Wpedantic
GL_CFLAGS := ${shell pkg-config --cflags glfw3 glew gl}
GL_LIBS := ${shell pkg-config --libs glfw3 glew gl}

# --------------------------------------- #
#                                         #
# Scripts for src_chemical_bonds program. #
#                                         #
# --------------------------------------- #
.PHONY: build-chemical-bonds chemical-bonds
build-chemical-bonds:
	${CXX} ${WARNING_FLAGS} ./src_chemical_bonds/main.cpp ${GL_CFLAGS} -o ./build/src_chemical_bonds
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
