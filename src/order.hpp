#pragma once
#include <cstddef>
#include <string_view>

class Order{
    private:
        std::size_t id_;
        std::size_t customer_id_;
        std::size_t product_id_;
        std::size_t quantity_;
        double unit_price_{0.0};
    protected:
        Order(std::size_t id, std::size_t customer_id, std::size_t product_id, std::size_t quantity, double unit_price);
        double subtotal() const;
    public:
        virtual ~Order() = default;
        std::size_t get_id() const noexcept {return id_;}
        std::size_t get_customer_id() const noexcept {return customer_id_;}
        std::size_t get_product_id() const noexcept {return product_id_;}
        std::size_t get_quantity() const noexcept {return quantity_;}
        double get_unit_price() const noexcept {return unit_price_;}

        void set_quantity(std::size_t quantity);
        virtual double total() const = 0;
        virtual double get_discount() const noexcept = 0;
        virtual std::string_view get_type() const noexcept = 0;

};

class RegularOrder : public Order {
    public:
    RegularOrder(std::size_t id, std::size_t customer_id, std::size_t product_id, std::size_t quantity, double unit_price);
    double total() const override {return subtotal();}
    double get_discount() const noexcept override {return 0.0;}
    std::string_view get_type() const noexcept override {return "Regular";}

};

class DiscountOrder : public Order{
    private:
    double discount_{0.0};
    public:
    DiscountOrder(std::size_t id, std::size_t customer_id, std::size_t product_id, std::size_t quantity, double unit_price, double discount);
    double total() const override {return subtotal() * (1.0 - discount_/100);}
    double get_discount() const noexcept override {return discount_;}
    std::string_view get_type() const noexcept override {return "Discount";}

    void set_discount(double discount);

};