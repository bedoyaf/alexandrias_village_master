
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include <iterator>
#include <algorithm>
#include <sstream>
#include <set>

void find_print(const std::map<std::string, std::set<std::string>>& dictionary, const std::string& find)
{
	auto it = dictionary.find(find);
	for (auto itr = it->second.begin();itr != it->second.end(); itr++)
	{
		std::cout << *itr << " ";
	}
	std::cout << std::endl;
}

void map_delete_key(std::map<std::string, std::set<std::string>>& dictionary, const std::string& key_delete)
{
	dictionary.erase(key_delete);
}

void map_delete_key_value(std::map<std::string, std::set<std::string>>& dictionary, const std::string& key_delete, const std::string& value)
{
	auto itr = dictionary.find(key_delete);
	itr->second.erase(value);
}


bool mysort(const std::string& s1, const std::string& s2) {
	return s1.size() < s2.size() ? true :
		(s2.size() < s1.size() ? false : s1 < s2);
}



void dictionary(std::ifstream& f)
{
	std::string r, cmd, arg1, arg2;
	std::map<std::string, std::set<std::string>> dictionary;
	std::vector<std::string> args;
	for (;;)
	{
		std::getline(f, r);
		if (f.fail()) break;

		std::istringstream line(r);

		args.clear();

		std::string z;
		while (line >> z)  //insert into vector for counting
		{
			args.push_back(z);
		}
		cmd = args[0];
		arg1 = args[1];

		if (cmd == "find")
		{
			find_print(dictionary, arg1);
		}
		else if (cmd == "add")
		{
			std::cout << "add" << std::endl;
			arg2 = args[2];
			if (dictionary.find(arg1) ==dictionary.end())
			{
				dictionary.insert({ arg1,{arg2} });
			}
			else {
				dictionary[arg1].insert(arg2);
			}
		}
		else if (cmd == "del")
		{
			std::cout << "del" << std::endl;
			if (args.size() == 2)
			{
				map_delete_key(dictionary, arg1);
			}
			else if (args.size() == 3)
			{
				arg2 = args[2];
				map_delete_key_value(dictionary, arg1, arg2);
			}
		}
	}
}

int main(int argc, char* argv[])
{
	std::ifstream f(argv[1]);
	dictionary(f);
	f.close();
}
