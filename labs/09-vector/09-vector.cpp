#include <iostream>
#include <vector>
#include "gum_pole.hpp"

int main()
{
    // Example usage
    gum_pole<int> arr(2);

    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    std::cout << "Index 2: " << arr[2] << std::endl;
    std::cout << "Size: " << arr.size() << std::endl; 
    std::cout << "Capacity: " << arr.capacity() << std::endl; 
}

