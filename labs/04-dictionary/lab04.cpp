#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include <iterator>
#include <algorithm>
#include <sstream>
#include <set>
#include <unordered_map>

struct Translation {
	std::string s;
	bool operator<(const Translation& y) const {
		return (s.length() < y.s.length()) || (s.length() == y.s.length() && s < y.s);
	}
};

struct UpperLowerCaseManage {
	bool operator() (const std::string& a, const std::string& b) const {
		return std::lexicographical_compare(
			a.begin(), a.end(),
			b.begin(), b.end(),
			[](char a, char b) {
				return std::tolower(a) < std::tolower(b);
			}
		);
	}
};

class TrieNode {
public:
	std::unordered_map<char, TrieNode*> children;
	bool isEndOfWord;

	TrieNode() : isEndOfWord(false) {}
};

void find_print(const std::map<std::string, std::set<Translation>>& dictionary, const std::string& find)
{

	auto it = dictionary.find(find);
	if (it != dictionary.end())
	{
		for (auto itr = it->second.begin();itr != it->second.end(); itr++)
		{
			std::cout << itr->s << " ";
		}
		std::cout << std::endl;
	}
	else {
		std::cout << "Could not find" << std::endl;
	}
}

void map_delete_key(std::map<std::string, std::set<Translation>>& dictionary, const std::string& key_delete)
{
	dictionary.erase(key_delete);
}

void map_delete_key_value(std::map<std::string, std::set<Translation>>& dictionary, const std::string& key_delete, const std::string& value)
{
	auto itr = dictionary.find(key_delete);
	Translation t = { value };
	itr->second.erase(t);
}




std::vector<std::string> find_key_with_same_prefix(const std::string& prefix, const std::set<std::string, UpperLowerCaseManage>& keyWords)
{
	std::vector<std::string> keys;
	auto itstart = keyWords.lower_bound(prefix);
	std::string prefixEnd = prefix;
	if (!prefixEnd.empty()) {
		char lastChar = prefixEnd.back();
		lastChar++;
		prefixEnd.back() = lastChar;
	}
	auto itend = keyWords.upper_bound(prefixEnd);
	for (auto it = itstart; it != itend;++it)
	{
		keys.push_back(*it);
	}
	return keys;
}


void print_same_prefix_words(const std::map<std::string, std::set<Translation>>& dictionary, const std::set<std::string, UpperLowerCaseManage>& keyWords, const std::string& prefix)
{
	std::vector<std::string> keys = find_key_with_same_prefix(prefix, keyWords);
	for (int i = 0;i < keys.size();++i)
	{
		std::cout << keys[i] + ": ";
		find_print(dictionary, keys[i]);
	}
}


void dictionary(std::ifstream& f)
{
	std::string r, cmd, arg1, arg2;
	std::map<std::string, std::set<Translation>> dictionary;
	std::vector<std::string> args;
	std::set<std::string, UpperLowerCaseManage> keyWords;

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
			if (dictionary.find(arg1) == dictionary.end())
			{
				dictionary.insert({ arg1,{{arg2}} });
				keyWords.insert( arg1);
			}
			else {
				dictionary[arg1].insert({ arg2 });
			}
		}
		else if (cmd == "del")
		{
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
		else if (cmd == "prefix")
		{
			print_same_prefix_words(dictionary, keyWords, arg1);
		}
	}
}

int main(int argc, char* argv[])
{
	std::ifstream f(argv[1]);
	dictionary(f);
	f.close();
}
