
#include <stdexcept>
#include "customer.hpp"


void Customer::set_name(const std::string& name){
    if (name.empty()) throw std::invalid_argument("Invalid value of name");
    name_ = name;    
}
void Customer::set_age(int age){
    if (age>120 || age <= 0) throw std::invalid_argument("Invalid value of age");
    age_ = age;
}

Customer::Customer(std::size_t id, const std::string& name, int age):
    id_(id) 
    {
    if (id == 0) throw std::invalid_argument("Invalid value of id");
    set_name(name);
    set_age(age);
}