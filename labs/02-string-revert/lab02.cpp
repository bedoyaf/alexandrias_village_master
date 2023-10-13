#include <iostream>
#include <string>

std::string revert(const std::string& str)
{
    std::string result;
    for (int i = str.length(); i >=0; --i)
    {
        result += str[i];
    }
    return result;
}

void revertInPlace(std::string& str)
{
    std::string result;
    for (int i = str.length(); i >= 0; --i)
    {
        result += str[i];
    }
    str = result;
}

int main()
{

    std::string original = "123456789";
    auto reverted = revert(original);
    auto reverted_twice = revert(reverted);

    revertInPlace(original);

    std::cout << "Reverted original (987654321): " << original << std::endl
        << "Reverted (987654321): " << reverted << std::endl
        << "Reverted twice (123456789): " << reverted_twice << std::endl;
}

