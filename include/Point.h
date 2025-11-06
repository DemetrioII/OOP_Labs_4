#pragma once
#include <vector>
#include <sstream>
#include <concepts>
#include <functional>
#include <type_traits>
#include <cstddef>

template<typename T>
concept scalar = std::is_scalar_v<T>;

template<scalar T>
class Point {
protected:
	T x, y;
private:
	friend std::istream& operator>>(std::istream& in, Point& p);
	friend std::ostream& operator<<(std::ostream& out, const Point& p) {
		out << p.x << ' ' << p.y;

		return out;
	}
public:
	Point();
	Point(double _x, double _y) : x(_x), y(_y) {}

	Point(const Point& p);
	Point(Point&& p);

	Point& operator=(const Point& p);
	Point& operator=(Point&& p);

	Point& operator+=(const Point& other) {
		x += other.x;
		y += other.y;

		return *this;
	}

	friend Point<T> operator/(Point<T> lhs,
							const T& rhs) {
		lhs.x /= rhs;
		lhs.y /= rhs;
		return lhs;
	}

	T get_x() { return x; }
	T get_y() { return y; }

	~Point() = default;
};

template<scalar T>
Point<T>::Point() : x(0), y(0) {}

template<class T>
std::istream& operator>>(std::istream& in, Point<T>& p) {
	in >> p.x >> p.y;

	return in;
}

template<class T>
std::ostream& operator<<(std::ostream& out, const Point<T>& p) {
	out << p.x << p.y;

	return out;
}

template<scalar T>
Point<T>::Point(const Point<T>& p) {
	x = p.x;
	y = p.y;
}

template<scalar T>
Point<T>::Point(Point<T>&& p) {
	x = p.x;
	y = p.y;
}

template<scalar T>
Point<T>& Point<T>::operator=(const Point<T>& p) {
	if (this != &p) {
		x = p.x;
		y = p.y;
	}
	return *this;
}

template<scalar T>
Point<T>& Point<T>::operator=(Point&& p) {
	if (this != &p) {
		x = std::move(p.x);
		y = std::move(p.y);
	}
	return *this;
}
