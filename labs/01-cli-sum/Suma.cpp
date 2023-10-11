#include <iostream>
#include <vector>
#include <string>

void sum_and_print(const std::vector<int>& numbers)
{
    int sum=0;
    for (int i = 0; i < numbers.size(); ++i) {
        sum = sum + numbers[i];
    }
    std::cout << sum << std::endl;
}

std::vector<int> extract_numbers(const std::vector<std::string>& args)
{
    std::vector<int> numbers;
    for (int i = 1; i < args.size(); ++i) {
        std::string arg(args[i]);
        if (arg == "--range")
        {
            for (int y = std::stoi(args[i + 1]);y < std::stoi(args[i + 2])+1;++y)
            {
                numbers.push_back(y);
                std::cout << y << std::endl;
            }
            i += 2;
        }
        else {
            numbers.push_back(std::stoi(args[i]));
            std::cout << args[i] << std::endl;
        }
    }
    return numbers;
}

int main(int argc, char* argv[])
{
    const std::vector<std::string> arg(argv, argv + argc);
    sum_and_print(extract_numbers(arg));
    return 0;
}

