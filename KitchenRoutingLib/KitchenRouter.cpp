#include "pch.h"
#include "KitchenRouter.h"

#include <iostream>

KitchenRouter::KitchenRouter()
{
    for (const auto& area : { KitchenArea::Grill, KitchenArea::Fries, KitchenArea::Drink, KitchenArea::Desert, KitchenArea::Salad })
    {
        kitchen_queue[area] = {};
        kitchen_mutex[area];
    }
}
KitchenRouter::~KitchenRouter() {}

void KitchenRouter::receiveProducts(const Order& order)
{
    for (const auto& product : order )
    {
        std::lock_guard<std::mutex> thread_locker(kitchen_mutex[product.area]);

        kitchen_queue[product.area].push(product);
    }
}

const Product KitchenRouter::popProductFrom(const KitchenArea& area)
{
    std::lock_guard<std::mutex> thread_locker(kitchen_mutex[area]);

    if (kitchen_queue[area].empty())
        throw std::runtime_error( std::string("ERROR: ") +__FUNCTION__ + " - pop empty queue.");

    Product firstItem = kitchen_queue[area].front();
    kitchen_queue[area].pop();

    return firstItem;
}

std::vector<Product> KitchenRouter::getProductsFrom(const KitchenArea& area)
{
    if (kitchen_queue.find(area) == kitchen_queue.end())
        throw std::runtime_error( std::string("ERROR: ") + __FUNCTION__ + " - attempt to access out-of-bound enumerator.");

    std::lock_guard<std::mutex> thread_locker(kitchen_mutex[area]);

    std::vector<Product> temp {};
    const auto& queueRef = kitchen_queue[area];
    std::queue<Product> temp_copy(queueRef);
    while (!temp_copy.empty())
    {
        temp.push_back(temp_copy.front());
        temp_copy.pop();
    }

    return temp;
}