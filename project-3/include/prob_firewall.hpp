#pragma once

#include <cmath>

#include "better_hash_table.hpp"
#include "bloom_filter.hpp"

namespace cs251 {

class ProbabilisticFirewall {
public:
    /**
     * @implNote Make sure that the returned optimal size is rounded up to the closest multiple of 8
     * @param wordCount: number of words that will be inserted into the bloom filter
     * @param falsePositiveProbability: desired false positive probability
     * @return optimal size for the bloom filter using theoretical formula
     */
    int optimalSize(int wordCount, double falsePositiveProbability) {
        double m = -(wordCount * std::log(falsePositiveProbability)) / (std::log(2) * std::log(2));
        int size = static_cast<int>(std::ceil(m));
        
        if (size % 8 != 0) {
            size = ((size / 8) + 1) * 8;
        }
        
        return size;
    }

    /**
     *
     * @param falsePositiveProbability: desired false positive probability
     * @return optimal number of hash functions to be used by bloom filter
     */
    int optimalNumberOfHashFunctions(double falsePositiveProbability) {
        double k = -std::log(falsePositiveProbability) / std::log(2);

        return static_cast<int>(std::ceil(k));
    }

    /**
     *
     * @param wordCount: number of words that will be inserted into the bloom filter
     * @param falsePositiveProbability: desired false positive probability
     * @param insertions: array of words that will be inserted into the bloom filter
     * @param queries: array of query words that bloom filter need to respond to
     * @return number of false positive results (the Bloom Filter says that the word might be in the bloom filter when it's not)
     */
    int falsePositiveCount(int wordCount, double falsePositiveProbability, 
                        const std::vector<std::string>& insertions, 
                        const std::vector<std::string>& queries) {
        int m = optimalSize(wordCount, falsePositiveProbability);
        int k = optimalNumberOfHashFunctions(falsePositiveProbability);
        
        BloomFilter<std::string> filter(m, k);
        
        for (const auto& word : insertions) {
            filter.insert(word);
        }
        
        int falsePositives = 0;
        for (const auto& query : queries) {
            if (filter.lookup(query)) {
                falsePositives++;
            }
        }
        
        return falsePositives;
    }

    /**
     *
     * @param wordCount: number of words that will be inserted into the bloom filter
     * @param falsePositiveProbability: desired false positive probability
     * @param insertions: array of words that will be inserted into the bloom filter
     * @param queries: array of query words that bloom filter need to respond to
     * @return return the false positive rate
     */
    double getEmpiricalFalsePositiveProbability(int wordCount, double falsePositiveProbability, 
                                            const std::vector<std::string>& insertions, 
                                            const std::vector<std::string>& queries) {
        int falsePositives = falsePositiveCount(wordCount, falsePositiveProbability, insertions, queries);
        int totalQueries = queries.size();
        
        if (totalQueries == 0) {
            return 0.0;
        }
        
        return static_cast<double>(falsePositives) / totalQueries;
    }
};

} // namespace cs251