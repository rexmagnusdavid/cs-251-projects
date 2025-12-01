#pragma once

#include <sstream>
#include <string>
#include <vector>

namespace cs251 {

/*
 * A binary heap implementation supporting both min-heaps and max-heaps.
 * Type T must support comparison operators: >, <, and =.
 */
template <typename T>
class BinaryHeap {
    public:
        // Constructor: is_max_heap determines whether heap is max-heap or min-heap
        BinaryHeap(bool is_max_heap);

        // Destructor: implement to prevent memory leaks if heap owns pointers
        ~BinaryHeap();

        // Inserts a pointer to item into the heap
        void insert(T* item);

        // Removes and returns the root (min or max depending on heap type)
        T* extractRoot();

        // Returns the root element without removing it
        T* peek() const;

        // Removes the item at a specific index and maintains the heap property
        T* remove(size_t index);

        // Returns the current number of elements in the heap
        size_t getSize() {
            return array_.size();
        }

    protected:
        // Determines if this is a max-heap or min-heap
        bool is_max_heap_;

        // The heap array storing pointers to items
        std::vector<T*> array_;

        // Moves the element at index up/down the tree if needed; updates new_index
        bool moveUp(size_t index, size_t &new_index);
        bool moveDown(size_t index, size_t &new_index);

        // Swaps two elements in the array
        virtual void swap(size_t index1, size_t index2);

        // Compares two elements based on heap type
        bool shouldSwapWithParent(size_t child_index, size_t parent_index);
        bool shouldSwapWithChild(size_t parent_index, size_t child_index);
};

template <typename T>
BinaryHeap<T>::BinaryHeap(bool is_max_heap) : is_max_heap_(is_max_heap) {}

template <typename T>
BinaryHeap<T>::~BinaryHeap() {}

template <typename T>
bool BinaryHeap<T>::shouldSwapWithParent(size_t child_index, size_t parent_index) {
    if (is_max_heap_) {
        return *array_[child_index] > *array_[parent_index];
    }

    return *array_[child_index] < *array_[parent_index];
}

template <typename T>
bool BinaryHeap<T>::shouldSwapWithChild(size_t parent_index, size_t child_index) {
    if (is_max_heap_) {
        return *array_[child_index] > *array_[parent_index];
    }

    return *array_[child_index] < *array_[parent_index];
}

template <typename T>
void BinaryHeap<T>::insert(T* item) {
    array_.push_back(item);
    size_t index = array_.size() - 1;
    size_t new_index;
    
    while (moveUp(index, new_index)) {
        index = new_index;
    }
}

template <typename T>
T* BinaryHeap<T>::extractRoot() {
    if (array_.empty()) {
        throw std::out_of_range("binary heap is empty!");
    }
    
    T* root = array_[0];
    array_[0] = array_.back();
    array_.pop_back();
    
    if (array_.empty()) {
        return root;
    }

    size_t index = 0;
    size_t new_index;
    while (moveDown(index, new_index)) {
        index = new_index;
    }
    
    return root;
}

template <typename T>
T* BinaryHeap<T>::peek() const {
    if (array_.empty()) {
        throw std::out_of_range("binary heap is empty!");
    }

    return array_[0];
}

template <typename T>
T* BinaryHeap<T>::remove(size_t index) {
    if (index >= array_.size()) {
        throw std::out_of_range("Index out of range");
    }
    
    T* removed_node = array_[index];
    array_[index] = array_.back();
    array_.pop_back();
    
    if (index >= array_.size()) {
        return removed_node;
    }

    size_t new_index;

    if (moveUp(index, new_index)) {
        return removed_node;
    }

    while (moveDown(index, new_index)) {
        index = new_index;
    }
    
    return removed_node;
}

template <typename T>
bool BinaryHeap<T>::moveUp(size_t index, size_t &new_index) {
    if (index == 0) {
        return false;
    }
    
    size_t parent_index = (index - 1) / 2;
    
    if (shouldSwapWithParent(index, parent_index)) {
        swap(index, parent_index);
        new_index = parent_index;

        return true;
    }
    
    return false;
}

template <typename T>
bool BinaryHeap<T>::moveDown(size_t index, size_t &new_index) {
    size_t left_child = 2 * index + 1;
    size_t right_child = 2 * index + 2;
    size_t swap_node = index;
    
    if (left_child < array_.size() && shouldSwapWithChild(swap_node, left_child)) {
        swap_node = left_child;
    }
    
    if (right_child < array_.size() && shouldSwapWithChild(swap_node, right_child)) {
        swap_node = right_child;
    }
    
    if (swap_node != index) {
        swap(index, swap_node);
        new_index = swap_node;
        
        return true;
    }
    
    return false;
}

template <typename T>
void BinaryHeap<T>::swap(size_t index1, size_t index2) {
    T* temp = array_[index1];
    array_[index1] = array_[index2];
    array_[index2] = temp;
}

} // namespace cs251