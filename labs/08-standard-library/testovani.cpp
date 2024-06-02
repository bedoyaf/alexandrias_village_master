#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <format>

struct Position {
	int x;
	int y;
};

struct Person {
	std::string name;
	int money;
	Position position;
	bool active = true;
};

std::vector<Person> generate_people() {
	return {
		{"Ailish", 10000, {0, 0}},
		{"Larcel", -12, {0, 0}, false},
		{"Nicolas", -1, {12, 17}, false},
		{"Brut", 12, {12, 18}},
	};
}


int main()
{
	auto people = generate_people();

	// Count number of people with negative money.
	size_t count = std::count_if(people.begin(), people.end(), [](const Person& p) {return p.money < 0;});
	std::cout << "People with negative money (2): " << count << std::endl;

	// Find person with positive money after someone with negative money.
	auto negative_it = std::find_if(people.begin(), people.end(), [](const Person& p) {
		return p.money < 0;
		});

	auto result = people.end();
	if (negative_it != people.end()) {
		result = std::find_if(negative_it + 1, people.end(), [](const Person& p) {
			return p.money > 0;
			});
	}
	if (result != people.end()) {
		std::cout << "Person found (Brut): " << result->name << std::endl;
	}
	// Copy people with more then 1000 money to vip list.
	std::vector<Person> vip;
	std::copy_if(people.begin(), people.end(), std::back_inserter(vip), [](const Person& p) {
		return p.money > 1000;
		});
	std::cout << "VIP count (1): " << vip.size() << std::endl;


	// Sort people by money.
	std::sort(people.begin(), people.end(), [](const Person& a, const Person& b) {
		return a.money < b.money;
		});
	// print sorted people
	std::cout << "People (sorted by money):" << std::endl;
	std::for_each(people.begin(), people.end(), [](const Person& p) {
		std::cout << p.name << std::endl;
		});

	auto new_end = std::remove_if(people.begin(), people.end(), [](const Person& p) {
		return !p.active;
		});
	people.erase(new_end, people.end());

	// Print all remaining people.
	std::cout << "Active people (Ailish, Brut):" << std::endl;
	std::for_each(people.begin(), people.end(), [](const Person& p) {
		std::cout << "  " << p.name << std::endl;
		});

	std::vector<Position> positions;
	std::transform(people.begin(), people.end(), std::back_inserter(positions), [](const Person& p) {
		return p.position;
		});

	// Print positions.
	std::cout << "Positions (0:0, 12:18):" << std::endl;
	for (auto&& position : positions) {
		std::cout << std::format("  {}:{}", position.x, position.y) << std::endl;
	}

}