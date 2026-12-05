#pragma once
#include <string_view>
#include <string>
#include <cstddef>
#include "order.hpp"
#include "product.hpp"
#include "repository.hpp"


class IOrderCriterion {
    public:
    virtual ~IOrderCriterion() = default;
    virtual std::string_view get_name() const noexcept = 0;
    virtual bool matches(const Order& order, const std::string& parameter) const = 0;
};

class DiscountCriterion: public IOrderCriterion {
    public:
    std::string_view get_name() const noexcept override {return "DiscountCriterion";}
    bool matches(const Order& order, const std::string& parameter) const override {return order.get_discount() >= std::stod(parameter);}
};

class CategoryCriterion : public IOrderCriterion{
    const IRepositoryReader<Product>& products_;
    public:
    explicit CategoryCriterion(const IRepositoryReader<Product>& products) : products_(products){}
    std::string_view get_name() const noexcept override {return "CategoryCriterion";}
    bool matches(const Order& order, const std::string& parameter) const override {
        return products_.get(order.get_product_id()).get_category() == parameter;
    }

};