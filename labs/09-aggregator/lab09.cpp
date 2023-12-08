#include <iostream>
#include "template.hpp"
int main()
{
    Aggregator<int> numbers;
    numbers += 1;
    numbers += 2;
    std::cout << numbers.value() << std::endl; // 3

    Aggregator<std::string> strings;
    strings += "a";
    strings += "b";
    std::cout << strings.value() << std::endl; // ab
}
