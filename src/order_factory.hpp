#pragma once
#include <string_view>
#include <cstddef>
#include <memory>
#include "order.hpp"

class IOrderFactory{
    public:
    virtual ~IOrderFactory() = default;
    virtual std::string_view get_type() const noexcept = 0;
    virtual std::string_view get_parameter_name() const noexcept= 0;
    virtual std::unique_ptr<Order> create(
        std::size_t id, 
        std::size_t customer_id, 
        std::size_t product_id, 
        std::size_t quantity, 
        double unit_price, 
        double parameter) const = 0;
};

class RegularOrderFactory: public IOrderFactory{
    public:
    std::string_view get_type() const noexcept override {return "Regular";}
    std::string_view get_parameter_name() const noexcept override {return "";}
    std::unique_ptr<Order> create(
        std::size_t id, 
        std::size_t customer_id, 
        std::size_t product_id, 
        std::size_t quantity, 
        double unit_price, 
        double) const override {
            return std::make_unique<RegularOrder>(id,customer_id, product_id, quantity, unit_price);
        }
};

class DiscountOrderFactory: public IOrderFactory{
    public:
    std::string_view get_type() const noexcept override {return "Discount";}
    std::string_view get_parameter_name() const noexcept override {return "discount (%)";}
    std::unique_ptr<Order> create(
        std::size_t id, 
        std::size_t customer_id, 
        std::size_t product_id, 
        std::size_t quantity, 
        double unit_price, 
        double parameter) const override {
            return std::make_unique<DiscountOrder>(id,customer_id, product_id, quantity, unit_price, parameter);
        }
};
