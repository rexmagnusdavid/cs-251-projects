#pragma once

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <vector>

#include "union_find.hpp"
#include "binary_heap.hpp"

namespace cs251 {

/*
 * Represents a candidate pair of regions to merge, along with their similarity
 */ 
template<typename T>
struct RegionPair {
    size_t region_a;
    size_t region_b;
    T similarity;

    bool operator<(const RegionPair& other) const {
        if (similarity != other.similarity) {
            return similarity < other.similarity;
        }

        size_t region_min = std::min(region_a, region_b);
        size_t other_min = std::min(other.region_a, other.region_b);

        if (region_min == other_min) {
            return std::max(region_a, region_b) < std::max(other.region_a, other.region_b);
        }
        
        return region_min < other_min;
    }

    bool operator>(const RegionPair& other) const {
        if (similarity != other.similarity) {
            return similarity > other.similarity;
        }

        size_t region_min = std::min(region_a, region_b);
        size_t other_min = std::min(other.region_a, other.region_b);

        if (region_min == other_min) {
            return std::max(region_a, region_b) > std::max(other.region_a, other.region_b);
        }
            
        return region_min > other_min;
    }

    bool operator==(const RegionPair& other) const {
        return (region_a == other.region_a && region_b == other.region_b) ||
                    (region_a == other.region_b && region_b == other.region_a);
    }
};

template<typename T>
class RegionAgglomerator {
    public:
        // Constructs the agglomerator from a flattened grayscale image and its dimensions
        RegionAgglomerator(const std::vector<T>& grayscale_image, size_t width, size_t height);
        ~RegionAgglomerator() = default;

        // Resets class to base values
        void clear();

        // Performs region merging until similarity exceeds the threshold
        void segment(T similarity_threshold);

        // Returns the current number of disjoint regions
        size_t get_region_count();

        // Prints region assignments and mean intensities for visualization
        void print_region_map();

        // Returns a map from each pixel to its current region root
        std::vector<size_t> get_region_map();

        // Writes an image showing the region means to a PGM file
        void write_region_mean_image();

        // Writes the original grayscale image to a PGM file
        void write_original_image();

        // Utility to write a grayscale image in ASCII PGM format
        void write_pgm(const std::string& filename, const std::vector<T>& image, size_t width, size_t height);

    private:
        // Dimensions of the image
        size_t width_, height_;

        // Original grayscale pixel values
        std::vector<T> image_;

        // Disjoint-set with region mean tracking
        UnionFind<T> uf_;

        // Min-heap for region pair similarities
        BinaryHeap<RegionPair<T>> heap_;

        // Converts (row, col) to flat index
        size_t pixel_to_id(size_t row, size_t col) const;

        // Neighbor list for each pixel/region
        std::vector<std::vector<size_t>> neighbors_;
        
        // Initialize neighbors for 4-connectivity
        void initialize_neighbors();
        
        // Compute similarity between two regions
        T compute_similarity(size_t region1, size_t region2);
    
        // Get all unique neighbor roots for a given region
        void get_neighbor_roots(size_t region_id, std::vector<size_t>& neighbor_roots);

        // Stores neighbor pixel IDs for each pixel
        std::vector<std::vector<size_t>> adjacency_;

        // List of pixel IDs in that region
        std::vector<std::vector<size_t>> region_pixels_;
};

template<typename T>
RegionAgglomerator<T>::RegionAgglomerator(const std::vector<T>& grayscale_image, size_t width, size_t height): width_(width), height_(height), image_(grayscale_image), uf_(), heap_(false) {
    size_t num_pixels = width_ * height_;
    adjacency_.resize(num_pixels);
    uf_.initialize(width_ * height_, image_);
    
    for (size_t row = 0; row < height_; row++) {
        for (size_t col = 0; col < width_; col++) {
            size_t id = pixel_to_id(row, col);

            if (row > 0) {
                adjacency_[id].push_back(pixel_to_id(row - 1, col));
            }

            if (row + 1 < height_) {
                adjacency_[id].push_back(pixel_to_id(row + 1, col));
                size_t bottom_id = pixel_to_id(row + 1, col);
                T similarity = compute_similarity(id, bottom_id);
                size_t region_a = std::min(id, bottom_id);
                size_t region_b = std::max(id, bottom_id);
                RegionPair<T>* pair = new RegionPair<T>{region_a, region_b, similarity};
                heap_.insert(pair);
            }

            if (col > 0) {
                adjacency_[id].push_back(pixel_to_id(row, col - 1));
            }
            
            if (col + 1 < width_) {
                adjacency_[id].push_back(pixel_to_id(row, col + 1));
                size_t right_id = pixel_to_id(row, col + 1);
                T similarity = compute_similarity(id, right_id);
                size_t region_a = std::min(id, right_id);
                size_t region_b = std::max(id, right_id);
                RegionPair<T>* pair = new RegionPair<T>{region_a, region_b, similarity};
                heap_.insert(pair);
            }
        }
    }
}

template<typename T>
T RegionAgglomerator<T>::compute_similarity(size_t region1, size_t region2) {
    T mean_1 = uf_.get_mean(region1);
    T mean_2 = uf_.get_mean(region2);
    
    return std::abs(mean_1 - mean_2);
}

template<typename T>
void RegionAgglomerator<T>::get_neighbor_roots(size_t region_id, std::vector<size_t>& neighbor_roots) {
    neighbor_roots.clear();
    std::vector<bool> seen(width_ * height_, false);
    
    for (size_t pixel_id = 0; pixel_id < width_ * height_; ++pixel_id) {
        if (uf_.find(pixel_id) != region_id) {
            continue;
        }

        for (size_t neighbor_pixel : adjacency_[pixel_id]) {
            size_t neighbor_root = uf_.find(neighbor_pixel);

            if (neighbor_root == region_id) {
                continue;
            }

            if (seen[neighbor_root]) {
                continue;
            }

            neighbor_roots.push_back(neighbor_root);
            seen[neighbor_root] = true;
        }
    }
}

template<typename T>
void RegionAgglomerator<T>::clear() {
    while (heap_.getSize() > 0) {
        RegionPair<T>* pair = heap_.extractRoot();
        delete pair;
    }
    
    uf_.initialize(width_ * height_, image_);
    
    for (size_t row = 0; row < height_; row++) {
        for (size_t col = 0; col < width_; col++) {
            size_t id = pixel_to_id(row, col);
            
            if (col + 1 < width_) {
                size_t right_id = pixel_to_id(row, col + 1);
                T similarity = compute_similarity(id, right_id);
                size_t region_a = std::min(id, right_id);
                size_t region_b = std::max(id, right_id);
                RegionPair<T>* pair = new RegionPair<T>{region_a, region_b, similarity};
                heap_.insert(pair);
            }

            if (row + 1 < height_) {
                size_t bottom_id = pixel_to_id(row + 1, col);
                T similarity = compute_similarity(id, bottom_id);
                size_t region_a = std::min(id, bottom_id);
                size_t region_b = std::max(id, bottom_id);
                RegionPair<T>* pair = new RegionPair<T>{region_a, region_b, similarity};
                heap_.insert(pair);
            }
        }
    }
}

template<typename T>
size_t RegionAgglomerator<T>::get_region_count() {
    return uf_.get_region_count();
}

template<typename T>
size_t RegionAgglomerator<T>::pixel_to_id(size_t row, size_t col) const {
    return row * width_ + col;
}

template<typename T>
void RegionAgglomerator<T>::segment(T similarity_threshold) {
    size_t num_pixels = width_ * height_;
    region_pixels_.clear();
    region_pixels_.resize(num_pixels);

    for (size_t i = 0; i < num_pixels; ++i) {
        region_pixels_[i].push_back(i);
    }
    
    while (heap_.getSize() > 0) {
        RegionPair<T>* pair = heap_.extractRoot();
        size_t root_a = uf_.find(pair->region_a);
        size_t root_b = uf_.find(pair->region_b);
        
        if (root_a == root_b) {
            delete pair;

            continue;
        }
        
        T current_similarity = compute_similarity(root_a, root_b);
        
        if (current_similarity != pair->similarity) {
            delete pair;

            continue;
        }
        
        if (current_similarity > similarity_threshold) {
            delete pair;

            continue;
        }
        
        std::vector<bool> seen(num_pixels, false);
        std::vector<size_t> all_neighbors;
        
        for (size_t pixel : region_pixels_[root_a]) {
            for (size_t neighbor_pixel : adjacency_[pixel]) {
                size_t neighbor_root = uf_.find(neighbor_pixel);
                if (neighbor_root != root_a && neighbor_root != root_b && !seen[neighbor_root]) {
                    all_neighbors.push_back(neighbor_root);
                    seen[neighbor_root] = true;
                }
            }
        }
        
        for (size_t pixel : region_pixels_[root_b]) {
            for (size_t neighbor_pixel : adjacency_[pixel]) {
                size_t neighbor_root = uf_.find(neighbor_pixel);
                if (neighbor_root != root_a && neighbor_root != root_b && !seen[neighbor_root]) {
                    all_neighbors.push_back(neighbor_root);
                    seen[neighbor_root] = true;
                }
            }
        }
        
        uf_.union_region(root_a, root_b);
        size_t new_root = uf_.find(root_a);
        size_t old_root = (new_root == root_a) ? root_b : root_a;
        region_pixels_[new_root].insert(region_pixels_[new_root].end(), region_pixels_[old_root].begin(), region_pixels_[old_root].end());
        region_pixels_[old_root].clear();
        
        for (size_t neighbor_root : all_neighbors) {
            T sim = compute_similarity(new_root, neighbor_root);
            size_t r1 = std::min(new_root, neighbor_root);
            size_t r2 = std::max(new_root, neighbor_root);
            RegionPair<T>* new_pair = new RegionPair<T>{r1, r2, sim};
            heap_.insert(new_pair);
        }
        
        delete pair;
    }
}

template<typename T>
std::vector<size_t> RegionAgglomerator<T>::get_region_map() {
    size_t num_pixels = width_ * height_;
    std::vector<size_t> region_map(num_pixels);

    for (size_t i = 0; i < num_pixels; i++) {
        region_map[i] = uf_.find(i);
    }

    return region_map;
}

template<typename T>
void RegionAgglomerator<T>::print_region_map() {
    size_t num_pixels = width_ * height_;
    std::cout << "Region IDs:\n";

    for (size_t i = 0; i < num_pixels; i++) {
        size_t root = uf_.find(i);
        std::cout << root;

        if ((i + 1) % width_ == 0) {
            std::cout << '\n';

            continue;
        }
            
        std::cout << '\t';
    }

    std::cout << "\nRegion Mean Intensities:\n";

    for (size_t i = 0; i < num_pixels; i++) {
        size_t root = uf_.find(i);
        T mean = uf_.get_mean(root);
        std::cout << std::fixed << std::setprecision(1) << mean;

        if ((i + 1) % width_ == 0) {
            std::cout << '\n';

            continue;
        }
            
        std::cout << '\t';
    }
}

template<typename T>
void RegionAgglomerator<T>::write_pgm(const std::string& filename, const std::vector<T>& image, size_t width, size_t height) {
    std::ofstream out(filename);

    if (!out.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename);
    }

    out << "P2\n";
    out << width << " " << height << "\n";
    out << "255\n";

    for (size_t i = 0; i < height; i++) {
        for (size_t j = 0; j < width; j++) {
            T value = image[i * width + j];

            if (value > 255) {
                value = 255;
            }

            out << value << " ";
        }

        out << "\n";
    }
}

template<typename T>
void RegionAgglomerator<T>::write_region_mean_image() {
    size_t num_pixels = width_ * height_;
    std::vector<T> output(num_pixels);

    for (size_t i = 0; i < num_pixels; i++) {
        size_t root = uf_.find(i);
        T mean = uf_.get_mean(root);
        output[i] = std::round(mean);
    }

    const std::string filename = "segmented_image.pgm";
    write_pgm(filename, output, width_, height_);
}

template<typename T>
void RegionAgglomerator<T>::write_original_image() {
    const std::string filename = "input_image.pgm";
    write_pgm(filename, image_, width_, height_);
}

} // namespace cs251
