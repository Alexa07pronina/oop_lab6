#include <gtest/gtest.h>
#include "services.hpp"
#include <limits>
#include <memory>
#include <stdexcept>

TEST(ProductTest, Validation) {
    EXPECT_THROW(Product(0, "Phone", "Tech", 100), std::invalid_argument);
    EXPECT_THROW(Product(1, "", "Tech", 100), std::invalid_argument);
    EXPECT_THROW(Product(1, "Phone", "", 100), std::invalid_argument);
    Product product(1, "Phone", "Tech", 100);
    EXPECT_THROW(product.set_price(-1), std::invalid_argument);
    EXPECT_THROW(product.set_price(std::numeric_limits<double>::infinity()), std::invalid_argument);
    EXPECT_DOUBLE_EQ(product.get_price(), 100);
}

TEST(CustomerTest, Validation) {
    EXPECT_THROW(Customer(0, "Alice", 20), std::invalid_argument);
    EXPECT_THROW(Customer(1, "", 20), std::invalid_argument);
    Customer customer(1, "Alice", 20);
    EXPECT_THROW(customer.set_age(0), std::invalid_argument);
    EXPECT_THROW(customer.set_age(121), std::invalid_argument);
    EXPECT_EQ(customer.get_age(), 20);
}

TEST(OrderTest, PolymorphicTotals) {
    std::unique_ptr<Order> regular = std::make_unique<RegularOrder>(1, 1, 1, 2, 100);
    std::unique_ptr<Order> discount = std::make_unique<DiscountOrder>(2, 1, 1, 2, 100, 25);
    EXPECT_DOUBLE_EQ(regular->total(), 200);
    EXPECT_DOUBLE_EQ(discount->total(), 150);
    EXPECT_DOUBLE_EQ(regular->get_discount(), 0);
    EXPECT_DOUBLE_EQ(discount->get_discount(), 25);
    EXPECT_EQ(regular->get_type(), "Regular");
    EXPECT_EQ(discount->get_type(), "Discount");
}

TEST(OrderTest, ValidationAndDiscountUpdate) {
    EXPECT_THROW(RegularOrder(1, 1, 1, 0, 100), std::invalid_argument);
    EXPECT_THROW(RegularOrder(1, 0, 1, 1, 100), std::invalid_argument);
    EXPECT_THROW(DiscountOrder(1, 1, 1, 1, 100, 101), std::invalid_argument);
    DiscountOrder order(1, 1, 1, 2, 100, 20);
    EXPECT_THROW(order.set_discount(-1), std::invalid_argument);
    EXPECT_THROW(order.set_quantity(0), std::invalid_argument);
    EXPECT_DOUBLE_EQ(order.total(), 160);
    order.set_discount(100);
    EXPECT_DOUBLE_EQ(order.total(), 0);
}

TEST(RepositoryTest, AddFindUpdateRemove) {
    MapRepository<Product> repository;
    repository.add(std::make_unique<Product>(1, "Phone", "Tech", 100));
    EXPECT_EQ(repository.size(), 1u);
    EXPECT_EQ(repository.get(1).get_name(), "Phone");
    repository.get_for_update(1).set_price(200);
    EXPECT_DOUBLE_EQ(repository.get(1).get_price(), 200);
    auto all = repository.get_all();
    ASSERT_EQ(all.size(), 1u);
    EXPECT_EQ(all[0], &repository.get(1));
    all.clear();
    repository.remove(1);
    EXPECT_EQ(repository.size(), 0u);
    EXPECT_THROW(repository.get(1), std::out_of_range);
}

TEST(RepositoryTest, RejectDuplicateNullAndMissing) {
    MapRepository<Product> repository;
    repository.add(std::make_unique<Product>(1, "Phone", "Tech", 100));
    EXPECT_THROW(repository.add(std::make_unique<Product>(1, "Book", "Books", 5)), std::invalid_argument);
    EXPECT_THROW(repository.add(nullptr), std::invalid_argument);
    EXPECT_THROW(repository.remove(99), std::out_of_range);
    EXPECT_THROW(repository.get_for_update(99), std::out_of_range);
    EXPECT_EQ(repository.size(), 1u);
    EXPECT_EQ(repository.get(1).get_name(), "Phone");
}

class ShopTest : public ::testing::Test {
protected:
    MapRepository<Product> products;
    MapRepository<Customer> customers;
    MapRepository<Order> orders;
    ProductCommandService product_commands{products, orders};
    CustomerCommandService customer_commands{orders, customers};
    OrderCommandService order_commands{orders, products, customers};
    QueryService<Product> product_queries{products};
    QueryService<Customer> customer_queries{customers};
    OrderQueryService order_queries{orders};
    RegularOrderFactory regular;
    DiscountOrderFactory discount;
    DiscountCriterion discount_criterion;
    CategoryCriterion category_criterion{products};

    void SetUp() override {
        product_commands.create("Phone", "Tech", 100);
        product_commands.create("Book", "Books", 50);
        customer_commands.create("Alice", 20);
    }

    void add_orders() {
        order_commands.create(regular, 1, 1, 2, 0);
        order_commands.create(discount, 1, 1, 1, 25);
        order_commands.create(discount, 1, 2, 2, 50);
    }
};

TEST_F(ShopTest, ProductCrudAndIds) {
    product_commands.update_name(1, "New phone");
    product_commands.update_category(1, "Electronics");
    product_commands.update_price(1, 120);
    EXPECT_EQ(product_queries.get(1).get_name(), "New phone");
    EXPECT_EQ(product_queries.get(1).get_category(), "Electronics");
    EXPECT_DOUBLE_EQ(product_queries.get(1).get_price(), 120);
    product_commands.remove(2);
    product_commands.create("Pen", "Office", 10);
    EXPECT_EQ(product_queries.get(3).get_name(), "Pen");
    EXPECT_EQ(product_queries.get_all().size(), 2u);
}

TEST_F(ShopTest, CustomerCrudAndIds) {
    customer_commands.update_name(1, "Anna");
    customer_commands.update_age(1, 21);
    EXPECT_EQ(customer_queries.get(1).get_name(), "Anna");
    EXPECT_EQ(customer_queries.get(1).get_age(), 21);
    customer_commands.remove(1);
    EXPECT_THROW(customer_queries.get(1), std::out_of_range);
    customer_commands.create("Bob", 25);
    EXPECT_EQ(customer_queries.get(2).get_name(), "Bob");
}

TEST_F(ShopTest, OrderCrudAndPriceSnapshot) {
    order_commands.create(regular, 1, 1, 2, 0);
    product_commands.update_price(1, 300);
    EXPECT_DOUBLE_EQ(order_queries.get(1).get_unit_price(), 100);
    order_commands.update_quantity(1, 3);
    EXPECT_DOUBLE_EQ(order_queries.get(1).total(), 300);
    order_commands.remove(1);
    EXPECT_THROW(order_queries.get(1), std::out_of_range);
    order_commands.create(discount, 1, 1, 1, 50);
    EXPECT_DOUBLE_EQ(order_queries.get(2).total(), 150);
}

TEST_F(ShopTest, InvalidOrderDoesNotConsumeId) {
    EXPECT_THROW(order_commands.create(regular, 99, 1, 1, 0), std::out_of_range);
    EXPECT_THROW(order_commands.create(regular, 1, 99, 1, 0), std::out_of_range);
    EXPECT_THROW(order_commands.create(discount, 1, 1, 1, 120), std::invalid_argument);
    EXPECT_THROW(order_commands.create(regular, 1, 1, 0, 0), std::invalid_argument);
    EXPECT_EQ(order_queries.size(), 0u);
    order_commands.create(regular, 1, 1, 1, 0);
    EXPECT_EQ(order_queries.get(1).get_id(), 1u);
}

TEST_F(ShopTest, ProtectReferencedRecords) {
    add_orders();
    EXPECT_THROW(product_commands.remove(1), std::logic_error);
    EXPECT_THROW(customer_commands.remove(1), std::logic_error);
    order_commands.remove(1);
    order_commands.remove(2);
    order_commands.remove(3);
    EXPECT_NO_THROW(product_commands.remove(1));
    EXPECT_NO_THROW(customer_commands.remove(1));
}

TEST_F(ShopTest, DiscountFilterAndCount) {
    add_orders();
    auto result = order_queries.filter(discount_criterion, "25");
    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result[0]->get_id(), 2u);
    EXPECT_EQ(result[1]->get_id(), 3u);
    EXPECT_EQ(order_queries.count(discount_criterion, "25"), 2u);
    EXPECT_EQ(order_queries.count(discount_criterion, "100"), 0u);
}

TEST_F(ShopTest, CategoryFilterUsesCurrentCategory) {
    add_orders();
    EXPECT_EQ(order_queries.count(category_criterion, "Tech"), 2u);
    auto result = order_queries.filter(category_criterion, "Books");
    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0]->get_id(), 3u);
    product_commands.update_category(2, "Tech");
    EXPECT_EQ(order_queries.count(category_criterion, "Tech"), 3u);
    EXPECT_TRUE(order_queries.filter(category_criterion, "Books").empty());
}

TEST_F(ShopTest, InvalidCriterionEvenWhenEmpty) {
    EXPECT_THROW(order_queries.filter(discount_criterion, "15abc"), std::invalid_argument);
    EXPECT_THROW(order_queries.count(discount_criterion, "-1"), std::invalid_argument);
    EXPECT_THROW(order_queries.count(discount_criterion, "nan"), std::invalid_argument);
    EXPECT_THROW(order_queries.filter(discount_criterion, "101"), std::invalid_argument);
    EXPECT_THROW(order_queries.filter(category_criterion, ""), std::invalid_argument);
    EXPECT_THROW(order_commands.remove_if(discount_criterion, "bad", order_queries), std::invalid_argument);
    add_orders();
    EXPECT_THROW(order_commands.remove_if(discount_criterion, "bad", order_queries), std::invalid_argument);
    EXPECT_EQ(order_queries.size(), 3u);
}

TEST_F(ShopTest, SumAverageAndEmpty) {
    EXPECT_DOUBLE_EQ(order_queries.sum(), 0);
    EXPECT_DOUBLE_EQ(order_queries.average(), 0);
    add_orders();
    EXPECT_DOUBLE_EQ(order_queries.sum(), 325);
    EXPECT_DOUBLE_EQ(order_queries.average(), 325.0 / 3);
}

TEST_F(ShopTest, TopAndBoundaries) {
    EXPECT_TRUE(order_queries.top(3).empty());
    add_orders();
    auto result = order_queries.top(2);
    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result[0]->get_id(), 1u);
    EXPECT_EQ(result[1]->get_id(), 2u);
    EXPECT_TRUE(order_queries.top(0).empty());
    EXPECT_EQ(order_queries.top(99).size(), 3u);
    EXPECT_EQ(order_queries.size(), 3u);
}

TEST_F(ShopTest, DeleteByCriteria) {
    add_orders();
    order_commands.remove_if(discount_criterion, "25", order_queries);
    EXPECT_EQ(order_queries.size(), 1u);
    EXPECT_EQ(order_queries.get(1).get_id(), 1u);
    EXPECT_THROW(order_queries.get(2), std::out_of_range);
    EXPECT_THROW(order_queries.get(3), std::out_of_range);
    order_commands.remove_if(category_criterion, "Books", order_queries);
    EXPECT_EQ(order_queries.size(), 1u);
    order_commands.remove_if(category_criterion, "Tech", order_queries);
    EXPECT_EQ(order_queries.size(), 0u);
}

namespace {
class FixedDiscountOrder : public Order {
public:
    FixedDiscountOrder(std::size_t id, std::size_t customer_id, std::size_t product_id,
                       std::size_t quantity, double unit_price)
        : Order(id, customer_id, product_id, quantity, unit_price) {}
    double total() const override { return subtotal() * 0.9; }
    double get_discount() const noexcept override { return 10; }
    std::string_view get_type() const noexcept override { return "Fixed discount"; }
};
class FixedDiscountFactory : public IOrderFactory {
public:
    std::string_view get_type() const noexcept override { return "Fixed discount"; }
    std::string_view get_parameter_name() const noexcept override { return ""; }
    std::unique_ptr<Order> create(std::size_t id, std::size_t customer_id,
        std::size_t product_id, std::size_t quantity, double unit_price, double) const override {
        return std::make_unique<FixedDiscountOrder>(id, customer_id, product_id, quantity, unit_price);
    }
};
class TypeCriterion : public IOrderCriterion {
public:
    std::string_view get_name() const noexcept override { return "Order type"; }
    bool matches(const Order& order, const std::string& parameter) const override {
        return order.get_type() == parameter;
    }
};
}

TEST_F(ShopTest, NewTypeAndCriterionWithoutServiceChanges) {
    std::vector<std::unique_ptr<IOrderFactory>> factories;
    factories.push_back(std::make_unique<FixedDiscountFactory>());
    std::vector<std::unique_ptr<IOrderCriterion>> criteria;
    criteria.push_back(std::make_unique<TypeCriterion>());
    order_commands.create(*factories[0], 1, 1, 2, 0);
    EXPECT_DOUBLE_EQ(order_queries.get(1).total(), 180);
    EXPECT_EQ(order_queries.count(*criteria[0], "Fixed discount"), 1u);
    order_commands.remove_if(*criteria[0], "Fixed discount", order_queries);
    EXPECT_EQ(order_queries.size(), 0u);
}
