#include "resources.h"



Resources::Resources() = default;
	const int Resources::get_food() { return food; }
	void Resources::add_food(int add) { food += add; }
	const int Resources::get_wheat() { return wheat; }
	void Resources::add_wheat(int add) { wheat += add; }
	const int Resources::get_wood() { return wood; }
	void Resources::add_wood(int add) { wood += add; }
	const int Resources::get_stone() { return stone; }
	void Resources::add_stone(int add) { stone += add; }

	void Resources::make_bread(int add)
	{
		for (int i = 0; i < add;++i)
		{
			if (wheat >= 5)
			{
				wheat -= 5;
				food += 10;
			}
		}
	}


