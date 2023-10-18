#include <iostream>
#include <stack>
#include <string>
#include <vector>
#include <fstream>

void sum_and_print(const std::vector<std::string>& arg)
{
    bool stdinput = false;
    bool stdoutput = false;
    std::string line;
    int sum = 0;
    bool foundNumber = false;
    bool subtraction = false;
    std::string foundN = "";
    std::ifstream inputfile(arg[1]);
    std::ofstream outputfile(arg[2]);

    if (arg[1] == "-")
    {
        stdinput = true;
    }
    else {
        std::cout << arg[1];
        std::ifstream inputfile(arg[1]);
        if (!inputfile.is_open()) {
            std::cerr << "Failed to open the input file for writing." << std::endl;
            return;
        }
    }

    if (arg[2] == "-")
    {
        stdoutput = true;
    }
    else
    {
        std::ofstream outputfile(arg[2]);
        if (!outputfile.is_open()) {
            std::cerr << "Failed to open the output file for writing." << std::endl;
            return;
        }
    }

    for (;;) {
        if (stdinput == true) //input management
        {
            std::getline(std::cin, line);
        }
        else
        {
            if (std::getline(inputfile, line)) {}
            else {break;}
        }

        for (int i = 0;i < line.length();i++) 
        {
            if (isdigit(line[i])) 
            {
                foundNumber = true;
                foundN += line[i];
            }
            else if (foundNumber && !std::isdigit(line[i]))  //found number end
            {
                if (subtraction)
                {
                    sum -= std::stoi(foundN);
                    subtraction = false;
                }
                else
                {
                    sum += std::stoi(foundN);
                }
                foundNumber = false;
                foundN = "";
            }
            if (line[i] == '-')
            {
                subtraction = true;
            }
        }
        if (foundNumber)  //check if line didnt end with number
        {
            sum += std::stoi(foundN);
            foundNumber = false;
            foundN = "";
        }
        if (stdoutput == true)  //output
        {
            std::cout << sum << std::endl;
        }
        else
        {
            outputfile << sum << std::endl;
        }
        sum = 0;
    }
    if (!stdinput)
    {
        inputfile.close();
    }
    if (!stdoutput)
    {
        outputfile.close();
    }
}

int main(int argc, char* argv[])
{
    const std::vector<std::string> arg(argv, argv + argc);
    sum_and_print(arg);

}

