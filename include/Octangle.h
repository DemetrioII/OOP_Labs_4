#include "Figure.h"

template<scalar T>
class Octangle : public Figure<T> {

public:
	Octangle() = default;
	Octangle(std::initializer_list<Point<T>> list) : Figure<T>(8, list) {}

	Octangle(const Octangle<T>& octangle) : Figure<T>::Figure(octangle) {}
	Octangle(Octangle<T>& octangle) : Figure<T>::Figure(std::move(octangle)) {}

	explicit operator double() override {
		double area = 0.0;
        
        // Используем формулу площади Гаусса (shoelace formula)
        for (int i = 0; i < 8; ++i) {
            int j = (i + 1) % 8;
            area += this->points[i].get_x() * this->points[j].get_y();
            area -= this->points[j].get_x() * this->points[i].get_y();
        }
        
        return std::abs(area) / 2.0;
	}

	~Octangle() override = default;
};
