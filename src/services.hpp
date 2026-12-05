#pragma once
#include <cstddef>
#include <vector>
#include <string>

#include "repository.hpp"
#include "product.hpp"
#include "customer.hpp"
#include "order.hpp"
#include "order_factory.hpp"
#include "criterion.hpp"

template <typename T>
class QueryService{
    private:
    const IRepositoryReader<T>& repository_;

    public:
    explicit QueryService(const IRepositoryReader<T>& repository):repository_(repository){}
    const T& get(std::size_t id) const {return repository_.get(id);}
    std::vector<const T*> get_all() const {return repository_.get_all();}
    std::size_t size() const noexcept{return repository_.size();}

};


class OrderQueryService : public QueryService<Order>{
    public:
    explicit OrderQueryService(const IRepositoryReader<Order>& repository) : QueryService(repository) {}
    std::vector<const Order*> filter(const IOrderCriterion& criterion, const std::string& parameter) const;
    std::size_t count(const IOrderCriterion& criterion, const std::string& parameter) const;
    double sum() const;
    double average() const { if (size()) return sum()/size(); return 0.0;}
    std::vector<const Order*> top(std::size_t n) const;


};

class ProductCommandService{
    private:
    IRepositoryWriter<Product>& products_;
    const IRepositoryReader<Order>& orders_;
    std::size_t next_id_{1};

    public:
    ProductCommandService(IRepositoryWriter<Product>& products, const IRepositoryReader<Order>& orders);
    
    void create(const std::string& name, const std::string& category, double price);

    void update_name(std::size_t id, const std::string& name){
        products_.get_for_update(id).set_name(name);
    }
    void update_category(std::size_t id, const std::string& category){
        products_.get_for_update(id).set_category(category);
    }
    void update_price(std::size_t id, double price){
        products_.get_for_update(id).set_price(price);
    }
    void remove(std::size_t id);

};

class CustomerCommandService{
    private:
    const IRepositoryReader<Order>& orders_;
    IRepositoryWriter<Customer>& customers_;
    std::size_t next_id_{1};

    public:
    CustomerCommandService(const IRepositoryReader<Order>& orders, IRepositoryWriter<Customer>& customers);

    void create(const std::string& name, int age);
    void update_name(std::size_t id, const std::string& name){
        customers_.get_for_update(id).set_name(name);
    }
    void update_age(std::size_t id, int age){
        customers_.get_for_update(id).set_age(age);
    }
    void remove(std::size_t id);
};

class OrderCommandService{
    IRepositoryWriter<Order>& orders_;
    const IRepositoryReader<Product>& products_;
    const IRepositoryReader<Customer>& customers_;
    std::size_t next_id_{1};

    public:
    OrderCommandService(IRepositoryWriter<Order>& orders, const IRepositoryReader<Product>& products, const IRepositoryReader<Customer>& customers);
    void create(const IOrderFactory& factory, std::size_t customer_id, std::size_t product_id, std::size_t quantity, double parameter);
    void update_quantity(std::size_t id, std::size_t quantity) { orders_.get_for_update(id).set_quantity(quantity);}
    void remove(std::size_t id) {orders_.remove(id);}
    void remove_if(const IOrderCriterion& criterion, const std::string& parameter, const OrderQueryService& service);

};

