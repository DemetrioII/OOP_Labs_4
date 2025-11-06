#include "Figure.h"

template<scalar T>
class Square : public Figure<T> {
	double side;
public:
	Square() = default;
	Square(std::initializer_list<Point<T>> list) : Figure<T>(4, list) {}

	Square(const Square& square) : Figure<T>::Figure(square) {}
	Square(Square&& square) : Figure<T>::Figure(square) {}

	Square& operator=(const Square& other);
	Square& operator=(Square&& other);

	explicit operator double() override {
		return side * side;
	}

	~Square() override = default;
};
