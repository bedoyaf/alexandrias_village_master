#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <stack>
#include <string>
#include <algorithm>

struct Instruction {
    std::string command;
    std::string argument;
    int line;
};

class Automaton {
public:
    Automaton(const std::string& filePath) : instructionCounter(0) {
        loadSourceCode(filePath);
        validateSourceCode();
        if (valid) {
            execute();
        }
    }

private:
    std::vector<Instruction> instructions;
    std::unordered_map<std::string, int> sections;
    std::unordered_map<std::string, std::string> variables;
    std::stack<std::string> stack;
    int instructionCounter;
    bool valid = true;

    void loadSourceCode(const std::string& filePath) {
        std::ifstream file(filePath);
        std::string line;
        int lineNumber = 0;

        while (std::getline(file, line)) {
            lineNumber++;
            if (line.empty() || line[0] == '#') continue;

            std::istringstream iss(line);
            std::string command, argument;
            iss >> command;
            if (command == "section" || command == "goto") {
                iss >> argument;
            }
            else if (command == "const-int" || command == "const-string" ||
                command == "store" || command == "load") {
                std::getline(iss, argument);
                argument = argument.substr(1);
            }

            instructions.push_back({ command, argument, lineNumber });
        }
    }

    void validateSourceCode() {
        for (size_t i = 0; i < instructions.size(); ++i) {
            const auto& instr = instructions[i];

            if (instr.command == "section") {
                if (instr.argument.empty() || sections.count(instr.argument)) {
                    std::cout << "Invalid source code at " << instr.line << "." << std::endl;
                    valid = false;
                    return;
                }
                sections[instr.argument] = i;
            }
            else if (instr.command == "goto" || instr.command == "jump") {
                if (instr.argument.empty()) {
                    std::cout << "Invalid source code at " << instr.line << "." << std::endl;
                    valid = false;
                    return;
                }
            }
            else if (instr.command != "const-int" && instr.command != "const-string" &&
                instr.command != "pop" && instr.command != "stoi" &&
                instr.command != "add" && instr.command != "store" &&
                instr.command != "load" && instr.command != "read" &&
                instr.command != "print") {
                std::cout << "Invalid source code at " << instr.line << "." << std::endl;
                valid = false;
                return;
            }
        }
    }

    void execute() {
        while (instructionCounter < instructions.size()) {
            const auto& instr = instructions[instructionCounter];
            try {
                if (instr.command == "const-int") {
                    stack.push(instr.argument);
                }
                else if (instr.command == "const-string") {
                    stack.push(instr.argument);
                }
                else if (instr.command == "pop") {
                    stack.pop();
                }
                else if (instr.command == "stoi") {
                    int value = std::stoi(stack.top());
                    stack.top() = std::to_string(value);
                }
                else if (instr.command == "add") {
                    int a = std::stoi(stack.top()); stack.pop();
                    int b = std::stoi(stack.top()); stack.pop();
                    stack.push(std::to_string(a + b));
                }
                else if (instr.command == "store") {

                    variables[instr.argument] = stack.top();
                    stack.pop();
                }
                else if (instr.command == "load") {
                    stack.push(variables[instr.argument]);
                }
                else if (instr.command == "read") {
                    std::string input;
                    std::getline(std::cin, input);
                    stack.push(input);
                }
                else if (instr.command == "print") {
                    std::cout << stack.top() << std::endl;
                    stack.pop();
                }
                else if (instr.command == "section") {

                }
                else if (instr.command == "goto") {
                    instructionCounter = sections[instr.argument];
                    continue;
                }
                else if (instr.command == "jump") {
                    int targetLine = std::stoi(stack.top());
                    stack.pop();
                    instructionCounter = targetLine;
                    continue;
                }

                instructionCounter++;
            }
            catch (const std::exception& e) {
                std::cout << "Runtime error at " << instr.line << "." << std::endl;
                printStack();
                printVariables();
                return;
            }
        }
    }

    void printStack() {
        std::stack<std::string> tempStack = stack;
        while (!tempStack.empty()) {
            std::cout << tempStack.top() << std::endl;
            tempStack.pop();
        }
    }

    void printVariables() {
        std::vector<std::pair<std::string, std::string>> sortedVariables(variables.begin(), variables.end());
        std::sort(sortedVariables.begin(), sortedVariables.end());

        for (const auto& [name, value] : sortedVariables) {
            std::cout << name << " " << value << std::endl;
        }
    }
};

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <source-file>" << std::endl;
        return 1;
    }

    Automaton automaton(argv[1]);
    
    return 0;
}