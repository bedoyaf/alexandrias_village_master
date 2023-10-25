#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include <iterator>

#include <sstream>

void find_print(const std::multimap<std::string, std::string>& dictionary,const std::string& find)
{
	for (auto it = dictionary.begin(); it != dictionary.end(); ++it) {
		const std::string& key = it->first;
		const std::string& value = it->second;
		if (key == find)
		{
			std::cout << value + " ";
		}
	}
	std::cout << std::endl;
}

void map_delete_key(std::multimap<std::string, std::string>& dictionary, const std::string& key_delete)
{
	const auto range = dictionary.equal_range(key_delete);
	dictionary.erase(range.first, range.second);
}

void map_delete_key_value(std::multimap<std::string, std::string>& dictionary,const std::string& key_delete,const std::string& value)
{
	const auto range = dictionary.equal_range(key_delete);
	for (auto it = range.first; it != range.second; ++it)
	{
		if (it->second == value)
		{
			dictionary.erase(it);
			break;
		}
	}
}

void dictionary(std::ifstream& f)
{
	std::string r, cmd, arg1, arg2;
	std::multimap<std::string, std::string> dictionary;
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
			arg2 = args[2];
			dictionary.insert({ arg1,arg2 });
		}
		else if (cmd == "del")
		{
			if (args.size()==2)
			{
				map_delete_key(dictionary, arg1);
			}
			else if(args.size() == 3)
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