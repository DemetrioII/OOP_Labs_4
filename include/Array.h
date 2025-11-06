#include <memory>

template<class T>
class Array {
	std::shared_ptr<T[]> data;
	size_t size;
	size_t capacity;

public:
	Array() : data(nullptr), size(0), capacity(0) {}

	void append(const T& t) {
		if (size >= capacity) {
			size_t new_capacity = capacity == 0 ? 1 : capacity * 2;
			std::shared_ptr<T[]> new_data = std::make_shared<T[]>(new_capacity);

			for (size_t i = 0; i < size; ++i) {
				new_data[i] = std::move(data[i]);
			}

			data = new_data;
			capacity = new_capacity;
		}
		data[size++] = t;
	}

	T& operator[](size_t index) {
		return data[index];
	}

	size_t getSize() const {
		return size;
	}

	void remove(size_t idx) {
		if (idx >= size) return;

		for (size_t i = idx; i < size - 1; ++i) {
			data[i] = data[i + 1];
		}
		--size;
	}
};
