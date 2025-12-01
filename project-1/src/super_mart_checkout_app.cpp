#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include "super_mart_checkout.hpp"

using namespace cs251;

void print_customer_report(const std::vector<Customer>& customers) {
    for (const auto& cust : customers) {
        std::cout << cust.getCid() << " " << cust.getArrivalTime() << " " << cust.getQueueIndex() << " "
                  << cust.getCashierId() << " " << cust.getStartTime() << " " << cust.getFinishTime() << " "
                  << cust.getNumItems() << "\n";
    }
}

void print_cashier_report(const std::vector<Cashier>& cashiers) {
    for (const auto& cashier : cashiers) {
        auto old_flags = std::cout.flags();
        auto old_prec = std::cout.precision();
        std::cout << cashier.getCid() << " " << cashier.getScanTime() << " " << std::fixed << std::setprecision(11) << cashier.getUtil() << "\n";
        std::cout.flags(old_flags);
        std::cout.precision(old_prec);

    }
}

int main() {
    try {
        int n_customers;
        int n_cashiers;
        int n_queues;
        std::cin >> n_customers;
        std::cin >> n_cashiers;
        std::cin >> n_queues;

        std::vector<Customer> customers;
        customers.reserve(n_customers);
        for (int i = 0; i < n_customers; ++i) {
            int cid, arrivalTime, numItems;
            std::cin >> cid >> arrivalTime >> numItems;
            Customer customer(cid, arrivalTime, numItems);
            customers.emplace_back(customer);
        }

        std::vector<Cashier> cashiers;
        cashiers.reserve(n_cashiers);
        for (int i = 0; i < n_cashiers; ++i) {
            int cid, scanTime;
            std::cin >> cid >> scanTime;
            Cashier cashier(cid, scanTime);
            cashiers.emplace_back(cashier);
        }

        SuperMartCheckout simulation(customers, cashiers, n_queues);
        simulation.run();
        auto res = simulation.report();        
        print_customer_report(simulation.customers);
        print_cashier_report(simulation.cashiers);
        auto old_flags = std::cout.flags();
        auto old_prec = std::cout.precision();
        std::cout << std::fixed << std::setprecision(11) << res[0] << " " << res[1] << "\n";
        std::cout.flags(old_flags);
        std::cout.precision(old_prec);
    } catch (const std::exception& e) {
        std::cerr << "An unexpected error occurred: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "An unknown error occurred." << std::endl;
        return 1;
    }

    return 0;
}