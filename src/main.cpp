#include "services.hpp"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

std::string read_line(std::string_view prompt) {
    std::cout << prompt;
    std::string value;
    if (!std::getline(std::cin, value)) throw std::runtime_error("End of input");
    return value;
}

template <typename T>
T read_number(std::string_view prompt) {
    std::cout << prompt;
    T value{};
    std::cin >> std::ws;

    if ((std::is_unsigned_v<T> && std::cin.peek() == '-') ||
        !(std::cin >> value)) {
        if (!std::cin.eof() && !std::cin.bad()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        throw std::invalid_argument("Invalid number");
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

void print_product(const Product& product) {
    std::cout << "ID: " << product.get_id() << " | " << product.get_name()
              << " | category: " << product.get_category()
              << " | price: " << product.get_price() << '\n';
}

void print_customer(const Customer& customer) {
    std::cout << "ID: " << customer.get_id() << " | " << customer.get_name()
              << " | age: " << customer.get_age() << '\n';
}

void print_order(const Order& order) {
    std::cout << "ID: " << order.get_id() << " | " << order.get_type()
              << " | customer: " << order.get_customer_id()
              << " | product: " << order.get_product_id()
              << " | quantity: " << order.get_quantity()
              << " | unit price: " << order.get_unit_price()
              << " | discount: " << order.get_discount() << '%'
              << " | total: " << order.total() << '\n';
}

void print_orders(const std::vector<const Order*>& orders) {
    if (orders.empty()) std::cout << "No orders found\n";
    std::for_each(orders.begin(), orders.end(), [](const Order* order) {
        print_order(*order);
    });
}

void products_menu(ProductCommandService& commands, const QueryService<Product>& queries) {
    while (true) {
        std::cout << "\nProducts (" << queries.size() << ")\n"
                  << "1. Create\n2. Find by ID\n3. List all\n"
                  << "4. Update name\n5. Update category\n6. Update price\n7. Delete\n0. Back\n";
        switch (read_number<int>("Choice: ")) {
        case 0: return;
        case 1: {
            auto name = read_line("Name: ");
            auto category = read_line("Category: ");
            double price = read_number<double>("Price: ");
            commands.create(name, category, price);
            break;
        }
        case 2: print_product(queries.get(read_number<std::size_t>("ID: "))); break;
        case 3: {
            auto products = queries.get_all();
            if (products.empty()) std::cout << "No products\n";
            std::for_each(products.begin(), products.end(), [](const Product* product) {
                print_product(*product);
            });
            break;
        }
        case 4: {
            auto id = read_number<std::size_t>("ID: ");
            commands.update_name(id, read_line("New name: "));
            break;
        }
        case 5: {
            auto id = read_number<std::size_t>("ID: ");
            commands.update_category(id, read_line("New category: "));
            break;
        }
        case 6: {
            auto id = read_number<std::size_t>("ID: ");
            commands.update_price(id, read_number<double>("New price: "));
            break;
        }
        case 7: commands.remove(read_number<std::size_t>("ID: ")); break;
        default: std::cout << "Unknown choice\n";
        }
    }
}

void customers_menu(CustomerCommandService& commands, const QueryService<Customer>& queries) {
    while (true) {
        std::cout << "\nCustomers (" << queries.size() << ")\n"
                  << "1. Create\n2. Find by ID\n3. List all\n"
                  << "4. Update name\n5. Update age\n6. Delete\n0. Back\n";
        switch (read_number<int>("Choice: ")) {
        case 0: return;
        case 1: {
            auto name = read_line("Name: ");
            int age = read_number<int>("Age: ");
            commands.create(name, age);
            break;
        }
        case 2: print_customer(queries.get(read_number<std::size_t>("ID: "))); break;
        case 3: {
            auto customers = queries.get_all();
            if (customers.empty()) std::cout << "No customers\n";
            std::for_each(customers.begin(), customers.end(), [](const Customer* customer) {
                print_customer(*customer);
            });
            break;
        }
        case 4: {
            auto id = read_number<std::size_t>("ID: ");
            commands.update_name(id, read_line("New name: "));
            break;
        }
        case 5: {
            auto id = read_number<std::size_t>("ID: ");
            commands.update_age(id, read_number<int>("New age: "));
            break;
        }
        case 6: commands.remove(read_number<std::size_t>("ID: ")); break;
        default: std::cout << "Unknown choice\n";
        }
    }
}

std::size_t select_index(std::size_t size) {
    auto index = read_number<std::size_t>("Choice: ");
    if (index == 0 || index > size) throw std::out_of_range("Unknown choice");
    return index - 1;
}

const IOrderFactory& select_factory(const std::vector<std::unique_ptr<IOrderFactory>>& factories) {
    std::cout << "Order types:\n";
    for (std::size_t i = 0; i < factories.size(); ++i)
        std::cout << i + 1 << ". " << factories[i]->get_type() << '\n';
    return *factories[select_index(factories.size())];
}

const IOrderCriterion& select_criterion(const std::vector<std::unique_ptr<IOrderCriterion>>& criteria) {
    std::cout << "Search criteria:\n";
    for (std::size_t i = 0; i < criteria.size(); ++i)
        std::cout << i + 1 << ". " << criteria[i]->get_name() << '\n';
    return *criteria[select_index(criteria.size())];
}

void orders_menu(OrderCommandService& commands, const OrderQueryService& queries,
                 const std::vector<std::unique_ptr<IOrderFactory>>& factories,
                 const std::vector<std::unique_ptr<IOrderCriterion>>& criteria) {
    while (true) {
        std::cout << "\nOrders (" << queries.size() << ")\n"
                  << "1. Create\n2. Find by ID\n3. List all\n4. Update quantity\n5. Delete\n"
                  << "6. Filter\n7. Count by criterion\n8. Sum\n9. Average\n"
                  << "10. Top N\n11. Delete by criterion\n0. Back\n";
        int choice = read_number<int>("Choice: ");
        switch (choice) {
        case 0: return;
        case 1: {
            const auto& factory = select_factory(factories);
            auto customer_id = read_number<std::size_t>("Customer ID: ");
            auto product_id = read_number<std::size_t>("Product ID: ");
            auto quantity = read_number<std::size_t>("Quantity: ");
            double parameter = 0.0;
            if (!factory.get_parameter_name().empty()) {
                std::cout << factory.get_parameter_name() << ": ";
                parameter = read_number<double>("");
            }
            commands.create(factory, customer_id, product_id, quantity, parameter);
            break;
        }
        case 2: print_order(queries.get(read_number<std::size_t>("ID: "))); break;
        case 3: print_orders(queries.get_all()); break;
        case 4: {
            auto id = read_number<std::size_t>("ID: ");
            commands.update_quantity(id, read_number<std::size_t>("New quantity: "));
            break;
        }
        case 5: commands.remove(read_number<std::size_t>("ID: ")); break;
        case 6:
        case 7:
        case 11: {
            const auto& criterion = select_criterion(criteria);
            std::cout << criterion.get_name() << '\n';
            auto parameter = read_line("Value: ");
            if (choice == 6) print_orders(queries.filter(criterion, parameter));
            else if (choice == 7) {
                auto count = queries.count(criterion, parameter);
                std::cout << "Matching orders: " << count << '\n';
            } else {
                commands.remove_if(criterion, parameter, queries);
                std::cout << "Done\n";
            }
            break;
        }
        case 8: {
            auto sum = queries.sum();
            std::cout << "Sum: " << sum << '\n';
            break;
        }
        case 9: {
            auto average = queries.average();
            std::cout << "Average: " << average << '\n';
            break;
        }
        case 10: print_orders(queries.top(read_number<std::size_t>("N: "))); break;
        default: std::cout << "Unknown choice\n";
        }
    }
}

int main() {
    MapRepository<Product> products;
    MapRepository<Customer> customers;
    MapRepository<Order> orders;

    ProductCommandService product_commands(products, orders);
    CustomerCommandService customer_commands(orders, customers);
    OrderCommandService order_commands(orders, products, customers);
    QueryService<Product> product_queries(products);
    QueryService<Customer> customer_queries(customers);
    OrderQueryService order_queries(orders);

    std::vector<std::unique_ptr<IOrderFactory>> factories;
    factories.push_back(std::make_unique<RegularOrderFactory>());
    factories.push_back(std::make_unique<DiscountOrderFactory>());

    std::vector<std::unique_ptr<IOrderCriterion>> criteria;
    criteria.push_back(std::make_unique<DiscountCriterion>());
    criteria.push_back(std::make_unique<CategoryCriterion>(products));

    while (true) {
        try {
            std::cout << "\nShop Ucenka\n1. Products\n2. Customers\n3. Orders\n0. Exit\n";
            switch (read_number<int>("Choice: ")) {
            case 0: return 0;
            case 1: products_menu(product_commands, product_queries); break;
            case 2: customers_menu(customer_commands, customer_queries); break;
            case 3: orders_menu(order_commands, order_queries, factories, criteria); break;
            default: std::cout << "Unknown choice\n";
            }
        } catch (const std::exception& error) {
            if (!std::cin) return 0;
            std::cout << "Error: " << error.what() << '\n';
        }
    }
}
