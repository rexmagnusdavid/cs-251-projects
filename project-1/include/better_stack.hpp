#pragma once
#include <sstream>
#include <limits>

namespace cs251 {
    template <typename T>
    class BetterStack {
    public:
        /* The default constructor. */
        BetterStack();

        /* The default destructor. You should make sure no memory leaks happens
        * after the queue is destroyed. */
        ~BetterStack();

        /* Push the item to the top of the BetterStack */
        void push(const T& item);

        /* Pop the item from the top of the BetterStack. Return that item */
        T pop();

        /* Return the item at the top the BetterStack */
        T& peek();

        /* Return whether the BetterStack is empty */
        bool isEmpty() const;

        /* Returen the current number of items in the BetterStack */
        size_t getSize();

    private:
        size_t initial_capacity_ = 8;
        size_t increase_factor_ = 2;
        size_t decrease_factor_ = 2;
        size_t constant_increment_ = 32;

        T* data_ = nullptr;
        size_t capacity_ = 0;
        size_t size_ = 0;

        void resize(size_t new_capacity);
    };

    template <typename T>
    BetterStack<T>::BetterStack() {
        data_ = new T[initial_capacity_];
        capacity_ = initial_capacity_;
        size_ = 0;
    }

    template <typename T>
    BetterStack<T>::~BetterStack() {
        delete[] data_;
    }

    template <typename T>
    void BetterStack<T>::resize(size_t new_capacity) {
        T* new_data = new T[new_capacity];

        for (size_t i = 0; i < size_; i++) {
            new_data[i] = data_[i];
        }

        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;

        return;
    }

    template <typename T>
    void BetterStack<T>::push(const T& item) {
        if (size_ == capacity_ && capacity_ > std::numeric_limits<size_t>::max() / increase_factor_) {
            resize(capacity_ + constant_increment_);
        }

        
        if (size_ == capacity_ && capacity_ <= std::numeric_limits<size_t>::max() / increase_factor_) {
            resize(capacity_ * increase_factor_);
        }

        data_[size_] = item;
        size_++;

        return;
    }

    // If stack is empty, throw out of range exception ("BetterStack is empty!")
    template <typename T>
    T BetterStack<T>::pop() {
        if (isEmpty()) {
            throw std::out_of_range("BetterStack is empty!");
        }

        T item = data_[size_ - 1];
        size_--;

        size_t new_capacity = capacity_ / decrease_factor_;
        if (size_ > 0 && size_ * 2 < capacity_ && new_capacity >= initial_capacity_) {
            resize(new_capacity);
        }

        return item;
    }

    // If stack is empty, throw out of range exception ("BetterStack is empty!")
    template <typename T>
    T& BetterStack<T>::peek() {
        if (isEmpty()) {
            throw std::out_of_range("BetterStack is empty!");
        }

        return data_[size_ - 1];
    }

    template <typename T>
    bool BetterStack<T>::isEmpty() const {
        return size_ == 0;
    }

    template <typename T>
    size_t BetterStack<T>::getSize() {
        return size_;
    }
}  // namespace cs251