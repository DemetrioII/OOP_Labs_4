#pragma once
#include <vector>
#include <memory>
#include "Point.h"
#include <sstream>

template<scalar T>
class Figure {
	friend std::ostream& operator<<(std::ostream& out, const Figure& figure) {
		for (int i = 0; i < figure.n; ++i) {
			out << figure.points[i] << std::endl;
		}

		return out;
	}
protected:
	int n;
	std::unique_ptr<Point<T>[]> points;
public:
	Figure();
	Figure(int _n, std::initializer_list<Point<T>> list);
	Figure(int _n);

	Figure(const Figure& figure);
	Figure(Figure&& figure) noexcept;

	Figure& operator=(const Figure& other);
	Figure& operator=(Figure&& other) noexcept;

	explicit virtual operator double() {
		return 0.0;
	}

	Point<T> get_centre() {
		Point<T> c;
		for (int i = 0; i < n; ++i) {
			c += points[i];
		}
		return c / n;
	}

	virtual ~Figure() = default;
};


template<scalar T>
Figure<T>::Figure() {}

template<scalar T>
Figure<T>::Figure(int _n, std::initializer_list<Point<T>> list) {
	n = _n;
	points = std::make_unique<Point<T>[]>(n);
	std::copy(list.begin(), list.end(), points.get());
}

template<scalar T>
Figure<T>::Figure(int _n) {
	n = _n;
	points = std::make_unique<Point<T>[]>(n);
}

template<scalar T>
Figure<T>::Figure(const Figure<T>& figure) : n(figure.n), points(std::make_unique<Point<T>[]>(n)) {
	std::copy(figure.points.get(), figure.points.get() + n, points.get());
}

template<scalar T>
Figure<T>::Figure(Figure&& figure) noexcept {
	n = figure.n;
	points = std::move(figure.points);
}

template<scalar T>
Figure<T>& Figure<T>::operator=(const Figure<T>& other) {
	if (this != &other) {
		if (n != other.n) {
			n = other.n;
			points = std::make_unique<Point<T>[]>(n);
		}
		std::copy(other.points.get(), other.points.get() + n, points.get());
	}

	return *this;
}

template<scalar T>
Figure<T>& Figure<T>::operator=(Figure<T>&& other) noexcept {
	if (this != &other) {
		n = other.n;
		points = std::move(other.points);
		other.n = 0;
	}
	
	return *this;
}

