#pragma once
#include <cstddef>
#include <string>


class Customer {
    private:
        std::size_t id_;
        std::string name_;
        int age_{1};
    
    public:
        int get_age() const noexcept {return age_;}
        const std::string& get_name() const noexcept {return name_;}
        std::size_t get_id() const noexcept {return id_;}
        void set_name(const std::string& name);
        void set_age(int age);

        Customer() = delete;
        Customer(std::size_t id, const std::string& name, int age);



};