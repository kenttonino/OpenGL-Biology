CXX = g++ -g -std=c++17
WARNING_FLAGS = -Wall -Wextra -Wpedantic
GL_CFLAGS := ${shell pkg-config --cflags glfw3 glew gl}
GL_LIBS := ${shell pkg-config --libs glfw3 glew gl}

.PHONY: build-src-forms-of-energy src-forms-of-energy
build-src-forms-of-energy:
	${CXX} ${WARNING_FLAGS} ./src_forms_of_energy/main.cpp ${GL_CFLAGS} -o ./build/src_forms_of_energy ${GL_LIBS}
src-forms-of-energy: build-src-forms-of-energy
	./build/src_forms_of_energy --example=${example}

build-src-hello:
	${CXX} ${WARNING_FLAGS} ./src_hello/main.cpp ${GL_CFLAGS} -o ./build/src_hello ${GL_LIBS}
src-hello: build-src-hello
	./build/src_hello
