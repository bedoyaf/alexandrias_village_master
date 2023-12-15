#include <vector>
#include <iostream>

#ifndef GUMPOLE
#define GUMPOLE

template<typename T, size_t blockSize> class gum_pole {
private:
	std::vector< std::unique_ptr<std::vector<T>>> storage;
	//size_t blockSize;
	size_t itemCount = 0;
public:
	class iterator;
	iterator begin() { return iterator(*this, 0); }
	iterator end() { return iterator(*this, itemCount); }
public:
	gum_pole() {}
	gum_pole(const gum_pole&& other) : storage(std::move(other.storage)){ other.itemCount = 0; }
	void operator=(const gum_pole&& other)
	{
		storage = std::move(other.storage);
		blockSize = std::move(other.blockSize);
		other.itemCount = 0;
	}
	void push_back(const T& element) {
		if (itemCount % blockSize == 0) {
			storage.emplace_back(std::make_unique<std::vector<T>>(blockSize));
		}
		size_t index = itemCount % blockSize;
		(*storage[itemCount / blockSize])[index] = element;
		itemCount++;
	}
	T operator[] (size_t index)
	{
		size_t blockIndex = index / blockSize;
		size_t elementIndex = index % blockSize;

		return (*storage[blockIndex])[elementIndex];
	}
	size_t size() const {
		return itemCount;
	}

	size_t capacity() const {
		return blockSize * storage.size();
	}
};

template<typename T, size_t blockSize> std::ostream& operator<<(std::ostream& stream, gum_pole<T, blockSize>& container) 
{
	//tady ma byt for
}; // vypisovani <<

template<typename T, size_t blockSize> class gum_pole<T, blockSize>::iterator {
private:
	int _index;
	gum_pole arr;
public:
	// constructor
	iterator(gum_pole<T, blockSize>& container, size_t index) : _index(index), arr(container) { }
	// return reference to the current value
	T& operator*() { return arr[_index]; }
	// compare two iterators
	bool operator!=(const iterator& other) const 
	{
		if (_index == other._index)
		{
			return false;
		}
		else {
			return true;
		}
	}
	// move iterator to next position
	iterator& operator++() {
		++_index;
		return *this;
	}
};
#endif
