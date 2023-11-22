#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <stack>
#include <vector>
#include "Tree_Classes.h"
#include "Managers.h"

class Node {
public:
	virtual ~Node() {}
	virtual double evaluate() const = 0;
	virtual void printInfix() const = 0;
};

class ForestManager {
private:
	std::map<std::string, std::shared_ptr<Node>> trees;

	ForestManager() {} 

public:
	static ForestManager& getInstance()
	{
		static ForestManager instance; 
		return instance;
	}

	std::shared_ptr<Node> getTree(const std::string& name)
	{
		auto it = trees.find(name);
		return (it != trees.end()) ? it->second : nullptr;
	}

	void setTree(const std::string& name, std::shared_ptr<Node> node)
	{
		trees[name] = node;
	}

	void deleteTree(const std::string& name) {
		auto it = trees.find(name);
		if (it != trees.end()) {
			trees.erase(it);
		}
		else {
			std::cerr << "Variable " << name << " not found!" << std::endl;
		}
	}
	void renameTree(const std::string& name, const std::string& newname)
	{
		std::shared_ptr<Node> temp = trees[name];
		deleteTree(name);
		trees[newname] = temp;
	}
};



class OperandValue : public Node {
private:
	double value;
public:
	OperandValue(const double& val) : value(val) {}

	double evaluate() const override {
		return value;
	}
	void printInfix() const override {
		std::cout << value;
	}
};

class OperandVariable : public Node {
private:
	std::string name;
public:
	OperandVariable(const std::string& varName) : name(varName) {}

	double evaluate() const override {
		std::shared_ptr<Node> var = ForestManager::getInstance().getTree(name);
		return var->evaluate();
	}
	void printInfix() const override
	{
		std::cout << name;

	}
	void set(const std::string& newname)
	{
		name = newname;
	}
};
class Operator : public Node {
private:
	char op;
	std::shared_ptr<Node> left;
	std::shared_ptr<Node> right;
public:
	Operator(const char& oper, const std::shared_ptr<Node>& l, const std::shared_ptr<Node>& r) : op(oper), left(l), right(r) {}

	double evaluate() const override {
		double a = left->evaluate();
		double b = right->evaluate();
		switch (op) {
		case '+':
			return a + b;
		case '-':
			return a - b;
		case '*':
			return a * b;
		case '/':
			return a / b;
		}
	}

	void printInfix() const override {
		std::cout << "(";
		left->printInfix();
		std::cout << op;
		right->printInfix();
		std::cout << ")";
	}
	void set_left(std::shared_ptr<Node> nleft)
	{
		left = nleft;
	}
	void set_right(std::shared_ptr<Node> nright)
	{
		left = nright;
	}
	char get_op()
	{
		return op;
	}
};


bool is_operator(const char& c)
{
	switch (c) {
	case '+':
		return true;
	case '-':
		return true;
	case '*':
		return true;
	case '/':
		return true;
	default:
		return false;
	}

}

std::string revert(const std::string& str)
{
	std::string result;
	for (int i = str.length(); i >= 0; --i)
	{
		result += str[i];
	}
	return result;
}

bool isnum(const std::string& str)
{
	for (char c : str)
	{
		if (!std::isdigit(c))
		{
			return false;
		}
	}
	return true;
}

class AllVariablesManager {
private:
	std::map<std::string, std::vector<std::shared_ptr<OperandVariable>>> allvariables;
	AllVariablesManager() {}
public:
	static AllVariablesManager& getInstance()
	{
		static AllVariablesManager instance;
		return instance;
	}

	void RenameVariables(const std::string& name, const std::string& newname)
	{
		ForestManager& varManager = ForestManager::getInstance();
		varManager.renameTree(name, newname);

		std::vector var = allvariables[name];
		for (const auto& nodePtr : var)
		{
			nodePtr->set(newname);
		}
	}

	void AddVariables(const std::string& name, std::shared_ptr<OperandVariable> node)
	{
		allvariables[name].push_back(node);
	}

	void deleteVariable(const std::string& name)
	{
		auto it = allvariables.find(name);
		if (it != allvariables.end()) {
			allvariables.erase(it);
		}
		else {
			std::cerr << "Variable " << name << " not found!" << std::endl;
		}
	}
};

std::shared_ptr<Node> add_node(std::stringstream& ss)
{
	std::stack<std::shared_ptr<Node>> stack;
	std::string token;
	ss >> token;
	while (token != "=")
	{
		if (is_operator(token[0]))
		{
			std::shared_ptr<Node> right = stack.top();
			stack.pop();
			std::shared_ptr<Node> left = stack.top();
			stack.pop();
			std::shared_ptr<Operator> node = std::make_shared<Operator>(token[0], left, right);
			stack.push(node);
		}
		else
		{
			if (isnum(token))
			{
				stack.push(std::make_shared<OperandValue>(std::stoi(token)));
			}
			else
			{
				AllVariablesManager& allvarManager = AllVariablesManager::getInstance();

				std::shared_ptr<OperandVariable> operandnode = std::make_shared<OperandVariable>(token);

				std::shared_ptr<OperandVariable> last;

				last = operandnode;
				stack.push(operandnode);
				allvarManager.AddVariables(token, last);
			}
		}
		ss >> token;
	}
	return stack.top();
}

void parser()
{
	std::string inputr = "s";
	std::string cmd;
	std::string name;
	std::string token;
	ForestManager& varManager = ForestManager::getInstance();
	AllVariablesManager& allvarManager = AllVariablesManager::getInstance();

	std::map<std::string,std::vector<std::shared_ptr<Node>>> variableLocations;

	while (inputr != "")
	{
		std::getline(std::cin, inputr);
		std::stringstream  ss2(inputr);
		ss2 >> cmd;
		ss2 >> name;
		if (cmd == "set")
		{
			std::string str = ss2.str();
			std::reverse(str.begin(), str.end());
			std::stringstream ss(str);
			std::shared_ptr<Node> Node_ptr = add_node(ss);
			varManager.setTree(name,Node_ptr);
		}
		else if (cmd == "unset")
		{
			varManager.deleteTree(name);
		}
		else if (cmd == "evaluate")
		{
			std::cout << varManager.getTree(name)->evaluate() << std::endl;
		}
		else if (cmd == "print")
		{
			varManager.getTree(name)->printInfix();
			std::cout << std::endl;
		}
		else if (cmd == "copy")
		{
			std::string name2;
			ss2 >> name2;
			varManager.setTree(name2,varManager.getTree(name));
		}
		else if (cmd == "rename")
		{
			std::string name2;
			ss2 >> name2;
			allvarManager.RenameVariables(name, name2);
		}
		name = "";
		cmd = "";
	}
}

int main()
{
	parser();
}