#include "services.hpp"
#include <algorithm>
#include <utility>
#include <stdexcept>
#include <memory>
#include <iterator>
#include <numeric>

ProductCommandService::ProductCommandService(IRepositoryWriter<Product>& products, const IRepositoryReader<Order>& orders)
    :products_(products), orders_(orders){}
    
void ProductCommandService::create(const std::string& name, const std::string& category, double price){
    auto p = std::make_unique<Product>(next_id_, name, category, price);
    products_.add(std::move(p));
    next_id_++;
}
void ProductCommandService::remove(std::size_t id){
    std::vector<const Order*> orders = orders_.get_all();
    bool result = std::any_of(orders.begin(), orders.end(), [id](const Order* order){return order->get_product_id() == id;});
    if (result) throw std::logic_error("Cant remove product. Product_id uses in orders");
    products_.remove(id);
}


CustomerCommandService::CustomerCommandService(const IRepositoryReader<Order>& orders, IRepositoryWriter<Customer>& customers)
    :orders_(orders), customers_(customers){} 

void CustomerCommandService::create(const std::string& name, int age){
    auto c = std::make_unique<Customer>(next_id_, name, age);
    customers_.add(std::move(c));
    next_id_++;
}
void CustomerCommandService::remove(std::size_t id){
    std::vector<const Order*> orders = orders_.get_all();
    bool result = std::any_of(orders.begin(), orders.end(), [id](auto order){return order->get_customer_id() == id;});
    if (result) throw std::logic_error("Cant remove customer. Customer_id uses in orders");
    customers_.remove(id);
}


OrderCommandService::OrderCommandService(
    IRepositoryWriter<Order>& orders, 
    const IRepositoryReader<Product>& products, 
    const IRepositoryReader<Customer>& customers)
    : orders_(orders), products_(products), customers_(customers) {}

void OrderCommandService::create(
    const IOrderFactory& factory, 
    std::size_t customer_id, 
    std::size_t product_id, 
    std::size_t quantity, 
    double parameter){
        customers_.get(customer_id);
        double unit_price = products_.get(product_id).get_price();
        auto order = factory.create(next_id_, customer_id, product_id, quantity, unit_price, parameter);
        orders_.add(std::move(order));
        next_id_++;

}


std::vector<const Order*> OrderQueryService::filter(const IOrderCriterion& criterion, const std::string& parameter) const{
    criterion.validate_parameter(parameter);
    std::vector<const Order*> orders = get_all();
    std::vector<const Order*> result;
    std::copy_if(
        orders.begin(), 
        orders.end(), 
        std::back_inserter(result), 
        [&criterion, &parameter](const Order* order)
        {return criterion.matches(*order, parameter);}
    );
    return result;
}

std::size_t OrderQueryService::count(const IOrderCriterion& criterion, const std::string& parameter) const{
    criterion.validate_parameter(parameter);
    std::vector<const Order*> orders = get_all();
    std::size_t count = std::count_if(
        orders.begin(),
        orders.end(),
        [&criterion, &parameter](const Order* order) {
            return criterion.matches(*order, parameter);
        }
    );
    return count;
}

double OrderQueryService::sum() const{
    std::vector<const Order*> orders = get_all();
    double sum = std::accumulate(
        orders.begin(),
        orders.end(),
        0.0,
        [](double current_sum, auto order){return current_sum + order->total(); }
    );
    return sum;
}

std::vector<const Order*> OrderQueryService::top(std::size_t n) const{
    std::vector<const Order*> orders = get_all();
    std::sort(orders.begin(), orders.end(), [](const Order* a, const Order* b) {return a->total() > b->total();});
    if(n< orders.size()) orders.resize(n);
    return orders;
}

void OrderCommandService::remove_if(const IOrderCriterion& criterion, const std::string& parameter, const OrderQueryService& service){
    std::vector<const Order*> orders = service.filter(criterion, parameter);
    std::vector<std::size_t> vector_id;
    std::transform(
        orders.begin(),
        orders.end(),
        std::back_inserter(vector_id),
        [](auto order){return order->get_id();}
    );
    orders.clear();
    for(std::size_t id : vector_id) remove(id);
}