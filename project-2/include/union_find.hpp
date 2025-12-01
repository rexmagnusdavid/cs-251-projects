#pragma once

#include <sstream>
#include <string>
#include <vector>

namespace cs251 {

/* 
 * A Union-Find (Disjoint Set Union) data structure that tracks connected components (regions).
 * Type T must support basic arithmetic and comparison operators.
 */
template <typename T>
class UnionFind {
    public:
        UnionFind();
        ~UnionFind() = default;

        // Initializes each element as its own set with the given value
        void initialize(size_t size, const std::vector<T>& initial_values);

        // Finds the root of the set containing region_id with path compression
        size_t find(size_t region_id);

        // Unites the sets containing region_1 and region_2
        void union_region(size_t region_id_1, size_t region_id_2);

        // Returns the mean value of the region containing the given id (Relevant for Part 3)
        T get_mean(size_t region_id);

        // Returns the size of the region containing the given id (Relevant for Part 3)
        T get_size(size_t region_id);

        // Returns the current number of disjoint regions
        size_t get_region_count() const;

    protected:
        // parent_[i] is the parent of node i in the union-find structure
        std::vector<size_t> parent_;

        // size_[i] is the size of the tree rooted at node i
        std::vector<T> size_;

        // mean_[i] holds the mean value of the region rooted at i
        std::vector<T> mean_;

        // total number of disjoint regions
        size_t regions_;
};

template <typename T>
UnionFind<T>::UnionFind() : regions_(0) {}

template <typename T>
void UnionFind<T>::initialize(size_t size, const std::vector<T>& initial_values) {
    parent_.resize(size);
    size_.resize(size);
    mean_.resize(size);
    regions_ = size;
    
    for (size_t i = 0; i < size; i++) {
        parent_[i] = i;
        size_[i] = 1;
        mean_[i] = initial_values[i];
    }
}

template <typename T>
size_t UnionFind<T>::find(size_t region_id) {
    if (parent_[region_id] != region_id) {
        parent_[region_id] = find(parent_[region_id]);
    }

    return parent_[region_id];
}

template <typename T>
void UnionFind<T>::union_region(size_t region_id_1, size_t region_id_2) {
    size_t root_1 = find(region_id_1);
    size_t root_2 = find(region_id_2);
    
    if (root_1 == root_2) {
        std::stringstream ss;
        ss << "Attempted to union a region with itself (region " << root_1 << ")";
        
        throw std::logic_error(ss.str());
    }
    
    if (size_[root_1] < size_[root_2]) {
        parent_[root_1] = root_2;
        T new_mean = (mean_[root_1] * size_[root_1] + mean_[root_2] * size_[root_2]) / (size_[root_1] + size_[root_2]);
        size_[root_2] += size_[root_1];
        mean_[root_2] = new_mean;
        mean_[root_1] = new_mean;
    }
    
    if (size_[root_1] > size_[root_2]) {
        parent_[root_2] = root_1;
        T new_mean = (mean_[root_1] * size_[root_1] + mean_[root_2] * size_[root_2]) / (size_[root_1] + size_[root_2]);
        size_[root_1] += size_[root_2];
        mean_[root_1] = new_mean;
        mean_[root_2] = new_mean;
    }
    
    if (size_[root_1] == size_[root_2] && root_1 < root_2) {
        parent_[root_2] = root_1;
        T new_mean = (mean_[root_1] * size_[root_1] + mean_[root_2] * size_[root_2]) / (size_[root_1] + size_[root_2]);
        size_[root_1] += size_[root_2];
        mean_[root_1] = new_mean;
        mean_[root_2] = new_mean;
    }

    if (size_[root_1] == size_[root_2] && root_1 >= root_2) {
        parent_[root_1] = root_2;
        T new_mean = (mean_[root_1] * size_[root_1] + mean_[root_2] * size_[root_2]) / (size_[root_1] + size_[root_2]);
        size_[root_2] += size_[root_1];
        mean_[root_2] = new_mean;
        mean_[root_1] = new_mean;
    }
    
    regions_--;
}

template <typename T>
T UnionFind<T>::get_mean(size_t region_id) {
    return mean_[find(region_id)];
}

template <typename T>
T UnionFind<T>::get_size(size_t region_id) {
    return size_[find(region_id)];
}

template <typename T>
size_t UnionFind<T>::get_region_count() const {
    return regions_;
}

} // namespace cs251