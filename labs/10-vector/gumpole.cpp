
#include <iostream>
#include <vector>
#include "gumpoleclass.hpp"



//template<typename T, size_t chunk_size> std::ostream& operator<<(std::ostream& stream, gum_pole<T, blockSize>& container) {};


int main()
{
    gum_pole<int, 3> arr;

    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    std::cout << "Index 2: " << arr[2] << std::endl;
    std::cout << "Size: " << arr.size() << std::endl;
    std::cout << "Capacity: " << arr.capacity() << std::endl;
}
