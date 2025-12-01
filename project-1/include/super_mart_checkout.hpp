#pragma once

#include <vector>
#include <limits>

#include "better_queue.hpp"

namespace cs251 {

class Customer {
private:
    int cid;
    int arrivalTime;
    int numItems;
    int startTime;
    int finishTime;
    int queueIndex;
    int cashierId;

public:
    Customer(int cid, int arrivalTime, int numItems)
        : cid(cid), arrivalTime(arrivalTime), numItems(numItems),
          startTime(-1), finishTime(-1), queueIndex(-1), cashierId(-1) {}

    bool operator==(const Customer& other) const {
        if (this == &other) {
            return true;
        }

        return this->cid == other.cid &&
            this->arrivalTime == other.arrivalTime &&
            this->numItems == other.numItems &&
            this->startTime == other.startTime &&
            this->finishTime == other.finishTime &&
            this->queueIndex == other.queueIndex &&
            this->cashierId == other.cashierId;
    }

    int getCid() const { return cid; }
    int getArrivalTime() const { return arrivalTime; }
    int getNumItems() const { return numItems; }
    int getStartTime() const { return startTime; }
    int getFinishTime() const { return finishTime; }
    int getQueueIndex() const { return queueIndex; }
    int getCashierId() const { return cashierId; }

    void setCid(int cid) { this->cid = cid; }
    void setNumItems(int numItems) { this->numItems = numItems; }
    void setStartTime(int time) { this->startTime = time; }
    void setArrivalTime(int time) { this->arrivalTime = time; }
    void setFinishTime(int time) { this->finishTime = time; }
    void setQueueIndex(int index) { this->queueIndex = index; }
    void setCashierId(int id) { this->cashierId = id; }
};

class Cashier {
private:
    int cid;
    int scanTime;
    int nextFreeTime;
    int totalWorkTime;
    double util;

public:
    Cashier(int cid, int scanTime)
        : cid(cid), scanTime(scanTime), nextFreeTime(0), totalWorkTime(0), util(0.0) {}

    bool operator==(const Cashier& other) const {
        if (this == &other) {
            return true;
        }

        return this->cid == other.cid &&
            this->scanTime == other.scanTime &&
            this->totalWorkTime == other.totalWorkTime &&
            this->nextFreeTime == other.nextFreeTime &&
            this->util == other.util;
    }

    bool canServe(int currentTime) const {
        return this->nextFreeTime <= currentTime;
    }

    int estimateFinish(int currentTime, int numItems) const {
        return std::max(currentTime, this->nextFreeTime) + numItems * this->scanTime;
    }

    int getCid() const { return cid; }
    int getScanTime() const { return scanTime; }
    int getNextFreeTime() const { return nextFreeTime; }
    int getTotalWorkTime() const { return totalWorkTime; }
    double getUtil() const { return util; }

    void setCid(int cid) { this->cid = cid; }
    void setScanTime(int time) { this->scanTime = time; }
    void setNextFreeTime(int time) { this->nextFreeTime = time; }
    void setTotalWorkTime(int time) { this->totalWorkTime = time; }
    void setUtil(double u) { this->util = u; }
};

class SuperMartCheckout {
public:
    std::vector<Customer> customers;
    std::vector<BetterQueue<Customer*>> queues;
    std::vector<Cashier> cashiers;
    int time;

private:
    size_t nextCustomerIndex;
    size_t finishedCustomerCount;
    int nextQueueIndex;
    BetterQueue<Customer*> customersQueue;

public:
    SuperMartCheckout(const std::vector<Customer> customers_in, const std::vector<Cashier> cashiers_in, int numQueues) {
        this->customers = customers_in;
        this->cashiers = cashiers_in;
        this->queues.resize(numQueues);
        this->time = 0;
        this->nextQueueIndex = 0;
        this->nextCustomerIndex = 0;
        this->finishedCustomerCount = 0;
    }

    /**
     * Simulate putting all customers that arrive at the current time into queues.
     * @implNote  Assign customers to queue using round-robin.
     */
    void assignToQueues() {
        if (queues.empty()) {
            return;
        }

        while (nextCustomerIndex < customers.size() && customers[nextCustomerIndex].getArrivalTime() <= this->time) {
            customers[nextCustomerIndex].setQueueIndex(this->nextQueueIndex);
            queues[this->nextQueueIndex].add(&customers[nextCustomerIndex]);
            this->nextQueueIndex = (this->nextQueueIndex + 1) % queues.size();
            nextCustomerIndex++;
        }
    }

    /**
     * Simulate dispatching customers to cashiers at the current time.
     *
     * @implNote At the current time, for each available cashier, match it with the customer that can be finished the earliest
     * If there are ties, choose the customer from the queue with the lowest index.
     */
    void dispatchCustomers()  {
        for (size_t i = 0; i < cashiers.size(); i++) {
            if (!cashiers[i].canServe(this->time)) {
                continue;
            }

            Customer* best_customer = nullptr;
            int best_queue_idx = -1;
            int min_finish_time = std::numeric_limits<int>::max();
            for (size_t j = 0; j < queues.size(); j++) {
                if (queues[j].isEmpty()) {
                    continue;
                }

                Customer* current_customer = queues[j].peek();
                int finish_time = cashiers[i].estimateFinish(this->time, current_customer->getNumItems());

                if (finish_time >= min_finish_time) {
                    continue;
                }

                min_finish_time = finish_time;
                best_customer = current_customer;
                best_queue_idx = j;
            }

            if (!best_customer) {
                continue;
            }

            queues[best_queue_idx].remove();
            
            best_customer->setStartTime(this->time);
            best_customer->setFinishTime(min_finish_time);
            best_customer->setCashierId(cashiers[i].getCid());

            cashiers[i].setNextFreeTime(min_finish_time);

            int work_for_this_customer = best_customer->getNumItems() * cashiers[i].getScanTime();
            cashiers[i].setTotalWorkTime(cashiers[i].getTotalWorkTime() + work_for_this_customer);

            finishedCustomerCount++;
        }
    }

    /**
     * Simulate the whole checkout process for all customers
     * @implNote Simulate through each unit of time using the provided helper functions.
     */
    void run()  {
        // The loop condition now uses the efficient counter.
        while(finishedCustomerCount < customers.size()) {
            assignToQueues();
            dispatchCustomers();

            if (finishedCustomerCount == customers.size()) {
                break;
            }

            int next_event_time = std::numeric_limits<int>::max();
            if (nextCustomerIndex < customers.size()) {
                next_event_time = std::min(next_event_time, customers[nextCustomerIndex].getArrivalTime());
            }

            for (const auto& cashier : cashiers) {
                if (cashier.getNextFreeTime() > this->time) {
                    next_event_time = std::min(next_event_time, cashier.getNextFreeTime());
                }
            }


            if (next_event_time <= this->time) {
                this->time++;
                continue;
            }
            
            this->time = next_event_time;
        }

        int max_finish_time = 0;
        for (size_t i = 0; i < customers.size(); i++) {
            if (customers[i].getFinishTime() > max_finish_time) {
                max_finish_time = customers[i].getFinishTime();
            }
        }
        
        this->time = max_finish_time;
    }

    /**
     * Return statistical information about customer's wait times.
     * @implNote Can be utilized to calculate and update utilization of each cashier as well.
     * @return double array with 0 index representing the average wait time of each customer and 1 index representing the max wait time of a customer.
     */
    std::vector<double> report()  {
        double total_wait_time = 0;
        double max_wait_time = 0;
        if (customers.empty()) {
            return {0.0, 0.0};
        }
        
        for (const auto& c : customers) {
            double wait_time = c.getStartTime() - c.getArrivalTime();
            total_wait_time += wait_time;
            if (wait_time > max_wait_time) {
                max_wait_time = wait_time;
            }
        }

        double avg_wait_time = total_wait_time / customers.size();

        int total_sim_time = this->time;
        if (total_sim_time > 0) {
            for (auto& ca : cashiers) {
                double util = static_cast<double>(ca.getTotalWorkTime()) / total_sim_time;
                ca.setUtil(util);
            }

            return {avg_wait_time, max_wait_time}; 
        }

        for (auto& ca : cashiers) {
            ca.setUtil(0.0);
        }
        
        return {avg_wait_time, max_wait_time};
    }
};

} // namespace cs251