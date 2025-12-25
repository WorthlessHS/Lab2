#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

const int MAX_CHEFS = 50;
const int MAX_DISHES = 1000;
const int MAX_KITCHENS = 10;
const int MAX_DISHES_PER_CHEF = 25;
const double MAX_DISH_PRICE = 500.0;

class Dish {
private:
    int id;
    string name;
    double price;

public:
    Dish(int id, const string& name, double price)
        : id(id), name(name), price(price) {
        if (price > MAX_DISH_PRICE)
            throw runtime_error("Error: Dish '" + name + "' exceeds maximum allowed price!");
    }

    int getId() const { return id; }
    string getName() const { return name; }
    double getPrice() const { return price; }

    void showInfo() const {
        cout << "Dish ID: " << id
            << " | Name: " << name
            << " | Price: $" << price << endl;
    }
};

class Chef {
private:
    int id;
    string name;
    int dishesPrepared;

public:
    Chef(int id, const string& name, int dishesPrepared)
        : id(id), name(name), dishesPrepared(dishesPrepared) {
        if (dishesPrepared > MAX_DISHES_PER_CHEF)
            throw runtime_error("Error: Chef '" + name + "' prepared more dishes than allowed!");
    }

    int getId() const { return id; }
    string getName() const { return name; }
    int getDishesPrepared() const { return dishesPrepared; }

    void showInfo() const {
        cout << "Chef ID: " << id
            << " | Name: " << name
            << " | Dishes prepared: " << dishesPrepared << endl;
    }
};

class Kitchen {
private:
    int id;
    string name;

public:
    Kitchen(int id, const string& name)
        : id(id), name(name) {}

    void showInfo() const {
        cout << "Kitchen ID: " << id
            << " | Name: " << name << endl;
    }
};

class Restaurant {
private:
    string name;
    bool nameSet = false;  
    vector<Chef> chefs;
    vector<Dish> dishes;
    vector<Kitchen> kitchens;

    Restaurant() = default;

    Restaurant(const Restaurant&) = delete;
    Restaurant& operator=(const Restaurant&) = delete;

public:
    static Restaurant& getInstance() {
        static Restaurant instance;
        return instance;
    }

    void setName(const string& newName) {
        if (nameSet) {
            throw runtime_error("Error: Restaurant name has already been set!");
        }
        name = newName;
        nameSet = true;
    }

    const string& getName() const {
        if (!nameSet) {
            throw runtime_error("Error: Restaurant name has not been set yet!");
        }
        return name;
    }

    void addChef(const Chef& chef) {
        if (chefs.size() >= MAX_CHEFS)
            throw runtime_error("Error: Maximum number of chefs exceeded!");
        chefs.push_back(chef);
    }

    void addDish(const Dish& dish) {
        if (dishes.size() >= MAX_DISHES)
            throw runtime_error("Error: Maximum number of dishes exceeded!");
        dishes.push_back(dish);
    }

    void addKitchen(const Kitchen& kitchen) {
        if (kitchens.size() >= MAX_KITCHENS)
            throw runtime_error("Error: Maximum number of kitchens exceeded!");
        kitchens.push_back(kitchen);
    }

    void showInfo() const {
        if (!nameSet) {
            cout << "\n=== Restaurant: [UNNAMED] ===" << endl;
        }
        else {
            cout << "\n=== Restaurant: " << name << " ===" << endl;
        }
        cout << "Chefs: " << chefs.size() << endl;
        cout << "Dishes: " << dishes.size() << endl;
        cout << "Kitchens: " << kitchens.size() << endl;
    }

    void showChefs() const {
        cout << "\n--- Chefs ---" << endl;
        for (const auto& c : chefs)
            c.showInfo();
    }

    void showDishes() const {
        cout << "\n--- Dishes ---" << endl;
        for (const auto& d : dishes)
            d.showInfo();
    }

    void showKitchens() const {
        cout << "\n--- Kitchens ---" << endl;
        for (const auto& k : kitchens)
            k.showInfo();
    }
};

int main() {
    try {
        Restaurant& restaurant = Restaurant::getInstance();

        restaurant.setName("Elite Dine");

        //Restaurant& restoran2 = Restaurant::getInstance();
        Restaurant r2 ;

        restaurant.addChef(Chef(1, "John", 10));
        restaurant.addChef(Chef(2, "Emma", 20));
        restaurant.addDish(Dish(1, "Beef Steak", 50));
        restaurant.addKitchen(Kitchen(1, "Main Kitchen"));

        restaurant.showInfo();
        //restoran2.showInfo();  
        //r2.showInfo();
        restaurant.showChefs();
        restaurant.showDishes();
        restaurant.showKitchens();


    }
    catch (const exception& e) {
        cerr << e.what() << endl;
    }

    return 0;
}