#pragma once
#include <string_view>
#include <string>
#include <cstddef>
#include <cmath>
#include <stdexcept>
#include "order.hpp"
#include "product.hpp"
#include "repository.hpp"


class IOrderCriterion {
    public:
    virtual ~IOrderCriterion() = default;
    virtual std::string_view get_name() const noexcept = 0;
    virtual bool matches(const Order& order, const std::string& parameter) const = 0;
    virtual void validate_parameter(const std::string&) const {}
};

class DiscountCriterion: public IOrderCriterion {
    private:
    static double parse_discount(const std::string& parameter) {
        std::size_t pos = 0;
        double value = std::stod(parameter, &pos);

        if (pos != parameter.size() ||
            !std::isfinite(value) ||
            value < 0 || value > 100)
            throw std::invalid_argument(
                "Discount must be a number from 0 to 100"
            );

        return value;
    }

    public:
    std::string_view get_name() const noexcept override {return "DiscountCriterion";}
    
    void validate_parameter(const std::string& parameter) const override {
        parse_discount(parameter);
    }
    bool matches(const Order& order, const std::string& parameter) const override {return order.get_discount() >= parse_discount(parameter);}
};

class CategoryCriterion : public IOrderCriterion{
    const IRepositoryReader<Product>& products_;
    public:
    explicit CategoryCriterion(const IRepositoryReader<Product>& products) : products_(products){}
    std::string_view get_name() const noexcept override {return "CategoryCriterion";}
    void validate_parameter(const std::string& parameter) const override {
        if (parameter.empty()) throw std::invalid_argument("Category cannot be empty");
    }
    bool matches(const Order& order, const std::string& parameter) const override {
        return products_.get(order.get_product_id()).get_category() == parameter;
    }

};