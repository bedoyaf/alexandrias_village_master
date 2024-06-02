#include <iostream>
#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <memory>

enum class ObjectType {
	Regular, Uniq
};

struct RegularItem {
	std::string name;
	ObjectType type;
	RegularItem(const std::string& name_) : name(name_), type(ObjectType::Regular) {

	}
	virtual ~RegularItem() {}
};

using ItemPointer = std::shared_ptr<RegularItem>;

struct UniqItem : public RegularItem {
	int price;
	UniqItem(const std::string& name_, int price_) : RegularItem(name_), price(price_) {
		type = ObjectType::Uniq;
	}
};

int main()
{
	// Items.
	std::vector<ItemPointer> items;
	items.emplace_back(std::make_shared<RegularItem>("Sword"));
	items.emplace_back(std::make_shared<UniqItem>("Fork of Truth", 12));
	items.emplace_back(std::make_shared<RegularItem>("Shield"));

	// Print name and price of all uniq items. Use with caution!!    
	std::cout << "Uniq items (Fork of Truth:12):" << std::endl;
	for (auto&& item : items) {
		// Use dynamic_cast to safely cast to UniqItem
		if (auto uniqItem = std::dynamic_pointer_cast<UniqItem>(item)) {
			std::cout << "  " << uniqItem->name << ":" << uniqItem->price << std::endl;
		}
	}

}
