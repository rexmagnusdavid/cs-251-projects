#pragma once
#include <sstream>
#include <limits>

namespace cs251 {
    template <typename T>
    class BetterQueue {
    public:
        /* The default constructor. */
        BetterQueue();

        /* The default destructor. You should make sure no memory leaks happens
        * after the queue is destroyed. */
        ~BetterQueue();

        /* Push the item at the end of the BetterQueue */
        void add(const T& item);

        /* Pop the item at the front of the BetterQueue. Return that item */
        T remove();

        /* Return the item at the front of the BetterQueue */
        T& peek();

        /* Return whether the BetterQueue is empty */
        bool isEmpty() const;

        /* Returen the current number of items in the BetterQueue */
        size_t getSize();

    private:
        size_t initial_capacity_ = 8;
        size_t increase_factor_ = 2;
        size_t decrease_factor_ = 2;
        size_t constant_increment_ = 32;

        T* data_ = nullptr;
        size_t head_ = 0;
        size_t tail_ = 0;
        size_t capacity_ = 0;
        size_t size_ = 0;

        void resize(size_t new_capacity);
    };

    template <typename T>
    BetterQueue<T>::BetterQueue() {
        data_ = new T[initial_capacity_];
        head_ = 0;
        tail_ = 0;
        capacity_ = initial_capacity_;
        size_ = 0;
    }

    template <typename T>
    BetterQueue<T>::~BetterQueue() {
        delete[] data_;
    }

    template <typename T>
    void BetterQueue<T>::resize(size_t new_capacity) {
        T* new_data = new T[new_capacity];

        for (size_t i = 0; i < size_; i++) {
            new_data[i] = data_[(head_ + i) % capacity_];
        }

        delete[] data_;
        data_ = new_data;
        head_ = 0;
        tail_ = size_;
        capacity_ = new_capacity;

        return;
    }

    template <typename T>
    void BetterQueue<T>::add(const T& item) {
        if (size_ == capacity_ && capacity_ > std::numeric_limits<size_t>::max() / increase_factor_) {
            resize(capacity_ + constant_increment_);
        }
            
        if (size_ == capacity_ && capacity_ <= std::numeric_limits<size_t>::max() / increase_factor_) {
            resize(capacity_ * increase_factor_);
        }

        data_[tail_] = item;
        tail_ = (tail_ + 1) % capacity_;
        size_++;

        return;
    }

    // If queue is empty, throw out of range exception ("BetterQueue is empty!")
    template <typename T>
    T BetterQueue<T>::remove() {
        if (isEmpty()) {
            throw std::out_of_range("BetterQueue is empty!");
        }

        T item = data_[head_];
        size_t new_capacity = capacity_ / decrease_factor_;
        head_ = (head_ + 1) % capacity_;
        size_--;

        if (size_ > 0 && size_ * 2 < capacity_ && new_capacity >= initial_capacity_) {
            resize(new_capacity);
        }

        return item;
    }

    // If queue is empty, throw out of range exception ("BetterQueue is empty!")
    template <typename T>
    T& BetterQueue<T>::peek() {
        if (isEmpty()) {
            throw std::out_of_range("BetterQueue is empty!");
        }

        return data_[head_];
    }

    template <typename T>
    bool BetterQueue<T>::isEmpty() const {
        return size_ == 0;
    }

    template <typename T>
    size_t BetterQueue<T>::getSize() {
        return size_;
    }
}  // namespace cs251