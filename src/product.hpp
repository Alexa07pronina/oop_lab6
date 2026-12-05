#pragma once
#include <cstddef>
#include <string>

class Product{
    private:
        std::size_t id_;
        std::string name_;
        std::string category_;
        double price_{0.0};
    
    public:
        std::size_t get_id() const noexcept {return id_;}
        double get_price() const noexcept {return price_;}
        const std::string& get_name() const noexcept {return name_;}
        const std::string& get_category() const noexcept {return category_;}
        void set_name(const std::string& name);
        void set_category(const std::string& category);
        void set_price(double price);

        Product() = delete;
        Product(std::size_t id, const std::string& name, const std::string& category, double price);


};