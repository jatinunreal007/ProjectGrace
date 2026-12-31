#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <format>
#include <memory>
#include <list>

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

	const std::vector<LevelInfo>& GetBids() const {	return m_bids; }

	const std::vector<LevelInfo>& GetAsks() const {	return m_asks; }

private:
	std::vector<LevelInfo> m_bids;
	std::vector<LevelInfo> m_asks;
};

class Order
{
public:
	Order(Side side, OrderType type, OrderID orderID, Price price, Quantity quantity)
		:m_side(side), m_orderType(type), m_orderID(orderID), m_price(price), m_initialQuantity(quantity), m_remainingQuantity(quantity)
	{
	}
	
	OrderID GetOrderID() const { return m_orderID; }

	Price GetOrderPrice() const { return m_price; }

	OrderType GetOrderType() const { return m_orderType; }

	Quantity GetInitialQuantity() const { return m_initialQuantity; }
	Quantity GetRemainingQuantity() const { return m_remainingQuantity; }
	Quantity GetFilledQuantity() const { return (GetInitialQuantity() - GetRemainingQuantity()); }
	
	void Fill(Quantity quantity)
	{
		if (quantity > GetRemainingQuantity())
			throw std::logic_error(std::format("Order ({}) cannot exceed its remaining quantity." , GetOrderID()));

		m_remainingQuantity -= quantity;
	}

private:
	Side m_side;
	OrderID m_orderID;
	OrderType m_orderType;
	Price m_price;
	Quantity m_initialQuantity, m_remainingQuantity;
   

};

using OrderPointer = std::shared_ptr<Order>;
using OrderPointers = std::list<OrderPointer>;

class ModifyOrder
{
public:
	ModifyOrder(OrderID orderID, Side side, Price price, Quantity quantity)
		:m_orderID(orderID), m_side(side), m_quantity(quantity), m_price(price)
	{
	}

	OrderPointer ToOrderPointer(OrderType type)
	{
		return (std::make_shared<Order>(m_side, type, m_orderID, m_price, m_quantity));
	}


private:
	OrderID m_orderID;
	Side m_side;
	Quantity m_quantity;
	Price m_price;

};

struct TradeInfo
{
	OrderID orderID;
	Price price;
	Quantity quantity;

};

class Trade
{
	Trade(const TradeInfo& bidTrade, const TradeInfo& askTrade)
		:m_bidTrade(bidTrade), m_askTrade(askTrade) 
	{
	}

	const TradeInfo& GetBidTrade() const { return m_bidTrade; }
	const TradeInfo& GetAskTrade() const { return m_askTrade; } 
	

private:
	TradeInfo m_bidTrade;
	TradeInfo m_askTrade;

};

int main()
{



	std::cin.get();
	return 0;
}