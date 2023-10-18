#include <iostream>
#include <stack>
#include <string>
#include <vector>
#include <fstream>

std::istream* get_input(std::string path,std::ifstream& inputfile)
{
    if (path == "-")
    {
        return &std::cin;
    }
    else 
    {
        inputfile.open(path);
        if (!inputfile.is_open()) {
            std::cerr << "Failed to open the input file for writing." << std::endl;
            return nullptr;
        }
        else
        {
            return &inputfile;
        }
    }
}

std::ostream* get_output(std::string path, std::ofstream& outputfile)
{
    if (path == "-")
    {
        return &std::cout;
    }
    else
    {
        outputfile.open(path);
        if (!outputfile.is_open()) {
            std::cerr << "Failed to open the input file for writing." << std::endl;
            return nullptr;
        }
        else
        {

            return &outputfile;
        }
    }
}

int find_and_sum_line(std::string line)
{
    std::string foundN;
    int sum = 0;
    bool foundNumber = false;
    bool subtraction = false;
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
    return sum;
}

void sum_and_print(const std::vector<std::string>& arg)
{
    std::string line;
    int sum = 0;
    bool foundNumber = false;
    bool subtraction = false;
    std::string foundN = "";
    std::ifstream inputfile;
    std::ofstream outputfile;
    std::istream *input=get_input(arg[1],inputfile);
    std::ostream* output = get_output(arg[2],outputfile);

    while (std::getline(*input, line)) {

        (*output) << find_and_sum_line(line) << std::endl;
    }
    if (inputfile.is_open())
    {
        inputfile.close();
    }
    if (outputfile.is_open())
    {
        outputfile.close();
    }
}

int main(int argc, char* argv[])
{
    const std::vector<std::string> arg(argv, argv + argc);
    sum_and_print(arg);

}

