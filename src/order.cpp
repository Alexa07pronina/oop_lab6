#include "order.hpp"
#include <stdexcept>
#include <cmath>

void Order::set_quantity(std::size_t quantity){
    if (quantity == 0) throw std::invalid_argument("Invalid value of quantity");
    quantity_ = quantity;
}

Order::Order(std::size_t id, std::size_t customer_id, std::size_t product_id, std::size_t quantity, double unit_price):
    id_(id), customer_id_(customer_id), product_id_(product_id), unit_price_(unit_price){

        set_quantity(quantity);
        if (id == 0) throw std::invalid_argument("Invalid value of id");
        if (customer_id == 0) throw std::invalid_argument("Invalid value of customer_id");
        if (product_id == 0) throw std::invalid_argument("Invalid value of product_id");
        if (!std::isfinite(unit_price) || unit_price < 0) throw std::invalid_argument("Invalid value of unit_price");
    }

double Order::subtotal() const {
    double result = unit_price_ * quantity_;

    if (!std::isfinite(result))
        throw std::overflow_error("Order cost overflow");

    return result;
}





RegularOrder::RegularOrder(std::size_t id, std::size_t customer_id, std::size_t product_id, std::size_t quantity, double unit_price) :
    Order(id,customer_id, product_id, quantity, unit_price) {}


void DiscountOrder::set_discount(double discount){
    if (!std::isfinite(discount) || discount < 0 || discount > 100) throw std::invalid_argument("Invalid value of discount");
    discount_ = discount;
}
DiscountOrder::DiscountOrder(std::size_t id, std::size_t customer_id, std::size_t product_id, std::size_t quantity, double unit_price, double discount):
    Order(id,customer_id, product_id, quantity, unit_price) {
        set_discount(discount);
    }