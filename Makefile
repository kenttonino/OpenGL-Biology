CXX = g++ -g -std=c++17
WARNING_FLAG = -Wall -Wextra -Wpendantic
GL_CFLAGS := ${shell pkg-config --cflags glfw3 glew gl}
GL_LIBS := ${shell pkg-config --libs glfw3 glew gl}

build-src-forms-of-energy:
	${CXX} ./src_forms_of_energy/main.cpp ${GL_CFLAGS} -o ./build/src_forms_of_energy ${GL_LIBS}
src-forms-of-energy: build-src-forms-of-energy
	./build/src_forms_of_energy --example=${example}
