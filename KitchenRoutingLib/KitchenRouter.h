#pragma once

#include <map>
#include <queue>
#include <mutex>

enum class KitchenArea : uint8_t {
    Fries,
    Grill,
    Salad,
    Drink,
    Desert,
};

struct Product {
    KitchenArea area;
    std::string name;

    Product(std::string _name, KitchenArea _area) : area(_area), name(_name) {};
};
    
typedef std::vector<Product> Order;

#ifdef _WIN32
#ifdef KITCHENROUTER_EXPORTS
#define KITCHENROUTER_API __declspec(dllexport)
#else
#define KITCHENROUTER_API __declspec(dllimport)
#endif
#else
#define KITCHENROUTER_API
#endif

class KITCHENROUTER_API  KitchenRouter
{
public:
    KitchenRouter();
    ~KitchenRouter();

    void receiveProducts( const Order &order );
    [[nodiscard]] std::vector<Product> getProductsFrom(const KitchenArea& area);
    const Product popProductFrom(const KitchenArea& area);

private:
    std::map<KitchenArea, std::queue<Product>> kitchen_queue;
    std::map<KitchenArea, std::mutex> kitchen_mutex;
};