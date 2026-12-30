#include <iostream>
#include <map>
#include <vector>
#include <cmath>
#include <algorithm>

enum class OrderType
{
	GTC,
	FAK
};

enum class Side
{
	buy,
	sell
};

using Price = std::int32_t;
using Quantity = std::uint32_t;
using OrderID = std::uint64_t;

struct LevelInfo
{
	Price m_price;
	Quantity m_quantity;
};

class OrderBookLevelInfos
{
public:
	OrderBookLevelInfos(const std::vector<LevelInfo>& bids, const std::vector<LevelInfo>& asks)
		: m_bids(bids), m_asks(asks)
	{
	}

	const std::vector<LevelInfo>& GetBids() const
	{
		return m_bids;
	}

	const std::vector<LevelInfo>& GetAsks() const
	{
		return m_asks;
	}

private:
	std::vector<LevelInfo> m_bids;
	std::vector<LevelInfo> m_asks;
};

int main()
{



	std::cin.get();
	return 0;
}