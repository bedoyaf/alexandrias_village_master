#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <stack>
#include <vector>




class exception {
public:
    // Prepare message in a ctor.
    exception();
    // Return message.
    virtual const char* what() const;
};

class ConvertException : public std::exception
{
public:
    ConvertException(const std::string& value) :std::exception("Could not convert unconvertable string to int") {};
};

void convert_to_int(const std::string& str)
{
    try {
        if (str == "5")
        {
            throw ConvertException("5 wrong");
        }
        int num = std::stoi(str);
        std::cout << "num: " << num<<std::endl;
        //throw ConvertException();
    }
    catch (ConvertException exception)
    {
        std::cout<<exception.what();
    }
    catch (std::invalid_argument ex)
    {
        std::cout << ex.what() << std::endl;
    }
    catch (std::out_of_range ex)
    {
        std::cout << ex.what() << std::endl;
    }
}

int main()
{
    std::string num;
    for (;;)
    {
        std::cin >> num;
        convert_to_int(num);
    }
}

