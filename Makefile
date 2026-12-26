CXX = g++ -g -std=c++17

build-src-forms-of-energy:
	${CXX} ./src_forms_of_energy/main.cpp -o ./build/src_forms_of_energy
src-forms-of-energy: build-src-forms-of-energy
	./build/src_forms_of_energy --example=${example}
