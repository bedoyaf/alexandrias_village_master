#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <unordered_map>
#include <stack>
#include <vector>
#include <stdexcept> 
#include <memory>

//class AllVariablesManager;
class Node;
class OperandVariable;
class OperandValue;
class Operator;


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
public:
	std::unordered_map<std::string, std::shared_ptr<Node>> trees;
	std::unordered_map<std::string, std::vector<std::shared_ptr<OperandVariable>>> allvariables;
	AllVariablesManager() {}
public:
	static AllVariablesManager& getInstance()
	{
		static AllVariablesManager instance;
		return instance;
	}

	/*	void RenameVariables(const std::string& name, const std::string& newname)
		{
			//AllVariablesManager& varManager = AllVariablesManager::getInstance();
			renameTree(name, newname);

			std::vector var = allvariables[name];
			for (const auto& nodePtr : var)
			{
				nodePtr->set(newname);
			}
		}
		*/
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
		else
		{
			std::cerr << "Variable " << name << " not found!" << std::endl;
		}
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


class Node {
public:
	virtual ~Node() {}
	virtual double evaluate() const = 0;
	virtual void printInfix() const = 0;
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
	std::string key;
	AllVariablesManager& manager;
public:
	OperandVariable(const std::string& varName, const std::string& nkey, AllVariablesManager& nmanager) : name(varName), manager(nmanager), key(nkey) {}

	double evaluate() const override {
		std::shared_ptr<Node> var = manager.getTree(key);
		return var->evaluate();
	}
	void printInfix() const override
	{
		if (manager.getTree(key) == NULL)
		{
			std::cout << name;
		}
		else {
			manager.getTree(key)->printInfix();
		}

	}
	void set(const std::string& newname, const std::string& nkey)
	{
		name = newname;
		key = nkey;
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

std::shared_ptr<Node> add_node(std::stringstream& ss, const std::string& currentNamespace)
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

				std::shared_ptr<OperandVariable> operandnode = std::make_shared<OperandVariable>(token, currentNamespace + "." + token, allvarManager);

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

void RenameVariables(const std::string& name, const std::string& newname, const std::string& newkey, AllVariablesManager& manager)
{
	manager.renameTree(name, newkey);

	std::vector var = manager.allvariables[name];
	for (const auto& nodePtr : var)
	{
		nodePtr->set(newname, newkey);
	}
}

bool startsWithPrefix(const std::string& input, const std::vector<std::string>& prefixes) {
	for (const std::string& prefix : prefixes) {
		if (input.compare(0, prefix.length(), prefix) == 0) {
			// Found a matching prefix
			return true;
		}
	}
	// No matching prefix found
	return false;
}

std::string extractWithoutPrefix(const std::string& input, const std::vector<std::string>& prefixes) {
	for (const std::string& prefix : prefixes) {
		if (input.compare(0, prefix.length(), prefix) == 0) {
			return input.substr(prefix.length());
		}
	}
	// If no prefix from the vector matches the start of the input, return the original input string
	return input;
}


class Namespaces {
public:
	std::unordered_map<std::string, AllVariablesManager&> namespaces;
};

void parser()
{
	std::string inputr = "s";
	std::string cmd;
	std::string name;
	std::string token;
	AllVariablesManager& varManager = AllVariablesManager::getInstance();

	std::map<std::string, std::vector<std::shared_ptr<Node>>> variableLocations;

	std::string currentNamespace = "default";

	std::vector<std::string> namespaces = { "default" };

	while (inputr != "")
	{
		std::getline(std::cin, inputr);
		std::stringstream  ss2(inputr);
		ss2 >> cmd;
		if (ss2.eof()) {
			std::cerr << "Operation failed." << std::endl;
		}
		else if (cmd == "namespace")
		{
			ss2 >> cmd;
			if (cmd == "use")
			{
				ss2 >> name;
				currentNamespace = name;
			}
			else if (cmd == "create")
			{
				ss2 >> name;
				namespaces.push_back(name);
			}
			else if (cmd == "list")
			{
				for (int i = 0;i < namespaces.size();++i)
				{
					std::cout << namespaces[i]<<std::endl;
				}
				
			}
		}
		else
		{
			ss2 >> name;
	        if (cmd == "set")
			{
				if (!startsWithPrefix(name, namespaces))
				{
					name = currentNamespace + "." + name;
				}
				std::string str = ss2.str();
				std::reverse(str.begin(), str.end());
				std::stringstream ss(str);
				std::shared_ptr<Node> Node_ptr = add_node(ss, currentNamespace);
				varManager.setTree(name, Node_ptr);
			}
			else if (cmd == "unset")
			{
				if (!startsWithPrefix(name, namespaces))
				{
					name = currentNamespace + "." + name;
				}
				varManager.deleteTree(name);
			}
			else if (cmd == "evaluate")
			{
				if (!startsWithPrefix(name, namespaces))
				{
					name = currentNamespace + "." + name;
				}
				try {
					std::cout << varManager.getTree(name)->evaluate() << std::endl;
				}
				catch (const std::out_of_range& e) {
					std::cerr << "Operation failed." << std::endl;
				}
				
			}
			else if (cmd == "print")
			{
				if (!startsWithPrefix(name, namespaces))
				{
					name = currentNamespace + "." + name;
				}
				try {
					varManager.getTree(name)->printInfix();
				 }
				catch (const std::out_of_range& e) {
					std::cerr << "Operation failed." << std::endl;
				}
				std::cout << std::endl;
			}
			else if (cmd == "copy")
			{
				if (!startsWithPrefix(name, namespaces))
				{
					name = currentNamespace + "." + name;
				}
				std::string name2;
				ss2 >> name2;
				if (!startsWithPrefix(name2, namespaces))
				{
					name2 = currentNamespace + "." + name2;
				}
				try
				{
					if (varManager.getTree(name) == NULL)
					{
						throw std::out_of_range("Index out of range");
					}
					varManager.setTree(name2, varManager.getTree(name));
				}
				catch (const std::out_of_range& e) {
					std::cerr << "Operation failed." << std::endl;
				}
			}
			else if (cmd == "rename")
			{
				std::string key;
				if (!startsWithPrefix(name, namespaces))
				{
					name = currentNamespace + "." + name;
				}
				std::string name2;
				ss2 >> name2;
				if (!startsWithPrefix(name2, namespaces))
				{
					key = currentNamespace + "." + name2;
				}
				else {
					key = name2;
					name = extractWithoutPrefix(name2, namespaces);
				}
				try {
					if (varManager.getTree(name) == NULL)
					{
						throw std::out_of_range("Index out of range");
					}
					RenameVariables(name, name2, key, varManager);
				}
				catch (const std::out_of_range& e) {
					std::cerr << "Operation failed." << std::endl;
				}
			}
			else
			{
				std::cerr << "Operation failed." << std::endl;
			}
		}
		name = "";
		cmd = "";
	}
}

int main()
{
	parser();
}