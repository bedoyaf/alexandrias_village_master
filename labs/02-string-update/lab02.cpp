#include <iostream>
#include <string>
#include <ctype.h> 

std::string magic(const std::string& str)
{
    std::string result;
    int n;
    for (int i = 0; i <str.length(); ++i)
    {
        if (isalpha(str[i]))
        {
            result += std::toupper(str[i]);
        }
        else if (isdigit(str[i]))
        {
            std::string temp = std::string(1,str[i]);
            n = std::stoi(temp)+1;
            result += std::to_string(n);
        }
    }
    return result;
}


int main()
{
    std::string original = "m3ssage92";
    std::string modified = magic(original);

    std::cout << "Expected value 'M4SSAGE103'" << std::endl;
    std::cout << "Actual value   '" << modified << "'" << std::endl;
}

