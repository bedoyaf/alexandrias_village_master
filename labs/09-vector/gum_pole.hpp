#include <vector>
#include <iostream>

#ifndef GUMPOLE
#define GUMPOLE

template<typename T> class gum_pole {
private:
	using Block = std::vector<T>;
	using BlockPtr = std::unique_ptr<Block>;
	std::vector<BlockPtr> storage;
	size_t blockSize;
	size_t itemCount = 0;
public:
	gum_pole(const int nblockSize): blockSize(nblockSize) {}

	void push_back(const T& element) {
		if (itemCount % blockSize == 0) {
			storage.emplace_back(std::make_unique<Block>(blockSize));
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
#endif
