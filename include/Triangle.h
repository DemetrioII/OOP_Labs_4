#include "Point.h"
#include "Figure.h"

template<scalar T>
class Triangle : public Figure<T> {

public:
	Triangle();
	Triangle(std::initializer_list<Point<T>> list);
	
	Triangle(const Triangle& triangle);
	Triangle(Triangle&& triangle);

	Triangle& operator=(const Triangle<T>& other) {
		if (this != &other) {
			std::copy(other.points.get(), other.points.get() + 3, Figure<T>::points);	
		}
		return this;
	}

	Triangle& operator=(Triangle<T>&& other) {
		if (this != &other) {
			Figure<T>::points = std::move(other.points);
			return this;
		}
	}

	explicit operator double() override {
		double s1 = Figure<T>::points[0].get_x() * Figure<T>::points[1].get_y() + Figure<T>::points[1].get_y() * Figure<T>::points[2].get_x() + Figure<T>::points[1].get_x() * Figure<T>::points[2].get_y();
		double s2 = Figure<T>::points[1].get_y() * Figure<T>::points[2].get_x() + Figure<T>::points[0].get_x() * Figure<T>::points[2].get_y() + Figure<T>::points[0].get_y() * Figure<T>::points[1].get_x();

		return std::abs(0.5 * (s1 - s2));
	}

	~Triangle() override = default;
};


template<scalar T>
Triangle<T>::Triangle() {}

template<scalar T>
Triangle<T>::Triangle(std::initializer_list<Point<T>> list) : Figure<T> (3, list) {}

template<scalar T>
Triangle<T>::Triangle(const Triangle& other) : Figure<T>::Figure(other) {}

template<scalar T>
Triangle<T>::Triangle(Triangle&& other) : Figure<T>::Figure(std::move(other)) {}
