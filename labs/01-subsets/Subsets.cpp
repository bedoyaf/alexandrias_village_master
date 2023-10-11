#include <iostream>
#include <stack>
#include <string>
#include <vector>

class subset_and_index
{
public:
    std::string subset; 
    int index;
};
void subset(const std::vector<std::string>& arg)
{
    std::stack<subset_and_index> myStack;
    subset_and_index current;
    current.index = 0;
    current.subset = "";
    myStack.push(current);
    while (!myStack.empty()) {
        current = myStack.top();
        myStack.pop();
        if (current.index == arg.size()-1)   //Print result
        {
            std::cout << current.subset << std::endl;
        }
        else
        {
            current.index++;
            myStack.push(current);
            current.subset = current.subset + " " + arg[current.index];
            myStack.push(current);
        }
    }
}

int main(int argc, char* argv[])
{
    const std::vector<std::string> arg(argv, argv + argc);
    subset(arg);
}

