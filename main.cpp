#include "include/Figure.h"
#include "include/Octangle.h"
#include "include/Square.h"
#include "include/Triangle.h"
#include "include/Array.h"
#include <memory>
#include <iostream>

template<scalar T>
double sumS(Array<std::shared_ptr<Figure<T>>>& figures) {
	double s = 0;
	for (int i = 0; i < figures.getSize(); ++i) {
		s += static_cast<double>(*figures[i]);
	}
	return s;
}

template<scalar T>
void deleteFromArray(Array<std::shared_ptr<Figure<T>>>& figures, int idx) {
	figures.remove(idx);
}

int main() {
	Array<std::shared_ptr<Figure<double>>> figures;

	for (int i = 0; i < 10; ++i) {
		figures.append(std::make_shared<Triangle<double>>(std::initializer_list<Point<double>>{Point<double>(0, 0), Point<double>(1, 0), Point<double>(0, 1)}));
	}
	std::cout << figures[0]->get_centre() << std::endl;
	std::cout << figures[1]->get_centre() << std::endl;
	std::cout << sumS(figures) << std::endl;
	return 0;
}
