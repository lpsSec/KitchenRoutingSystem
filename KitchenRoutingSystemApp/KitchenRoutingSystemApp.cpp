#include <iostream>
#include <random>

#include "KitchenRouter.h"

// Start dataset
std::vector<Product> friesProducts = {
    { "Small Fries", KitchenArea::Fries },
    { "Medium Fries", KitchenArea::Fries },
    { "Large Fries", KitchenArea::Fries },
    { "Rustic Fries", KitchenArea::Fries },
    { "Fries with Cheddar and Bacon", KitchenArea::Fries },
    { "Fries with Barbecue Sauce", KitchenArea::Fries },
    { "Fries with Ranch Sauce", KitchenArea::Fries },
    { "Fries with Tartar Sauce", KitchenArea::Fries },
    { "Onion Rings", KitchenArea::Fries },
    { "Hash Brown", KitchenArea::Fries }
};
std::vector<Product> grillProducts = {
    { "Big Mac", KitchenArea::Grill },
    { "Quarter Pounder with Cheese", KitchenArea::Grill },
    { "McChicken", KitchenArea::Grill },
    { "McNuggets", KitchenArea::Grill },
    { "Cheddar McMelt", KitchenArea::Grill },
    { "Double Cheeseburger", KitchenArea::Grill },
    { "Triple Cheeseburger", KitchenArea::Grill },
    { "McPicanha Burger", KitchenArea::Grill },
    { "McVeggie", KitchenArea::Grill },
    { "Chicken Legend", KitchenArea::Grill }
};
std::vector<Product> saladProducts = {
    { "Caesar Salad with Grilled Chicken", KitchenArea::Salad },
    { "Caesar Salad with McChicken", KitchenArea::Salad },
    { "Side Salad", KitchenArea::Salad },
    { "Green Salad with Tomato", KitchenArea::Salad },
    { "Garden Salad", KitchenArea::Salad },
    { "Salad with Croutons", KitchenArea::Salad },
    { "Mixed Leaf Salad", KitchenArea::Salad },
    { "Salad with Italian Dressing", KitchenArea::Salad },
    { "Salad with Caesar Dressing", KitchenArea::Salad },
    { "Vegetable Wrap", KitchenArea::Salad }
};
std::vector<Product> drinkProducts = {
    { "Coca-Cola", KitchenArea::Drink },
    { "Coca-Cola Zero", KitchenArea::Drink },
    { "Guarana Soda", KitchenArea::Drink },
    { "Sprite", KitchenArea::Drink },
    { "Fanta Orange", KitchenArea::Drink },
    { "Bottled Water", KitchenArea::Drink },
    { "Orange Juice", KitchenArea::Drink },
    { "Espresso Coffee", KitchenArea::Drink },
    { "Milk Coffee", KitchenArea::Drink },
    { "Hot Chocolate", KitchenArea::Drink }
};
std::vector<Product> desertProducts = {
    { "Chocolate Sundae", KitchenArea::Desert },
    { "Caramel Sundae", KitchenArea::Desert },
    { "Strawberry Sundae", KitchenArea::Desert },
    { "McFlurry Oreo", KitchenArea::Desert },
    { "McFlurry M&M's", KitchenArea::Desert },
    { "McFlurry KitKat", KitchenArea::Desert },
    { "Apple Pie", KitchenArea::Desert },
    { "Banana Pie", KitchenArea::Desert },
    { "Vanilla Soft Serve Cone", KitchenArea::Desert },
    { "Brownie with Ice Cream", KitchenArea::Desert }
};
// End dataset

Order generateOrder()
{
    // This generates random numbers in different threads.
    auto genRandomNum = []() -> int {
        static std::random_device deivce;
        static std::mt19937 generator(deivce());
        static std::uniform_int_distribution<> distribution(0, 9);

        return distribution(generator);
     };
    // Chooses random product for given kitchenArea
    auto chooseRandomProduct = [=](std::vector<Product>& products) -> Product {
        if (products.empty())
            return { "", KitchenArea::Fries };
        
        int index = genRandomNum();
        return products[index];
     };

    Order order;
    order.push_back(chooseRandomProduct(friesProducts));
    order.push_back(chooseRandomProduct(grillProducts));
    order.push_back(chooseRandomProduct(saladProducts));
    order.push_back(chooseRandomProduct(drinkProducts));
    order.push_back(chooseRandomProduct(desertProducts));

    return order;
}

void printProducts(const std::vector<Product>& vector)
{
    for (const auto& p : vector)
        std::cout << "  " << p.name << "\n";
}

int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    KitchenRouter kitchen_routing_system;

    // threads_num is the number of orders
    int threads_num = 5;
    std::vector<std::thread> threads;

    // Craete Order threads
    for (int i = 0; i < threads_num; i++)
    {
        threads.emplace_back([&kitchen_routing_system]() {
            kitchen_routing_system.receiveProducts(generateOrder());
        });
    }
    // Launch threads
    for (auto& t : threads)
        t.join();

    // Print out items from each KitchenArea
    std::cout << "========= KitchenRouter::getProductsFrom =========" << std::endl;
    std::cout << "Grill: " << std::endl;
    printProducts(kitchen_routing_system.getProductsFrom(KitchenArea::Grill));
    std::cout << std::endl;
    std::cout << "Fries: " << std::endl;
    printProducts(kitchen_routing_system.getProductsFrom(KitchenArea::Fries));
    std::cout << std::endl;
    std::cout << "Drink: " << std::endl;
    printProducts(kitchen_routing_system.getProductsFrom(KitchenArea::Drink));
    std::cout << std::endl;
    std::cout << "Desert: " << std::endl;
    printProducts(kitchen_routing_system.getProductsFrom(KitchenArea::Desert));
    std::cout << std::endl;
    std::cout << "Salad: " << std::endl;
    printProducts(kitchen_routing_system.getProductsFrom(KitchenArea::Salad));
    std::cout << std::endl;
    
    std::cout << "\n========= KitchenRouter::popProductFrom =========" << std::endl;
    auto item = kitchen_routing_system.popProductFrom(KitchenArea::Grill);
    std::cout << "Pop from Grill - Front element: " << item.name << std::endl;
    std::cout << "Grill orders: " << std::endl;
    printProducts(kitchen_routing_system.getProductsFrom(KitchenArea::Grill));

    return 0;
}