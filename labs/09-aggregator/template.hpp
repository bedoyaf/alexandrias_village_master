#ifndef AGGREGATOR
#define AGGREGATOR
template<typename T> class Aggregator
{
private:
	T val = {};
public:
	T value()
	{
		return val;
	}
	void operator+=(const T& mval)
	{
		val += mval;
	};
};
#endif