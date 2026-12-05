#include <cmath>
#include <stdexcept>
#include "product.hpp"

void Product::set_name(const std::string& name){
    if (name.empty()) throw std::invalid_argument("Invalid value of name");
    name_ = name;
}

void Product::set_category(const std::string& category){
    if (category.empty()) throw std::invalid_argument("Invalid value of category");
    category_ = category;
}

void Product::set_price(double price){
    if (!std::isfinite(price) || price<0) throw std::invalid_argument("Invalid value of price");
    price_ = price;
}

Product::Product(std::size_t id, const std::string& name, const std::string& category, double price): 
    id_(id)
    {
    if (id == 0) throw std::invalid_argument("Invalid value of id");
    set_name(name);
    set_price(price);
    set_category(category);
}