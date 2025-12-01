#pragma once

#include "better_hash_table.hpp"

namespace cs251 {

class PalindromeProtocol {
public:
    /**
     * Find a palindrome subsequence of length >= 5.
     * Try to leverage a hash table and vector to efficiently solve this problem.
     *
     * @param requestIds: all the request ids in order
     * @return a vector of indices that form an odd-length palindrome subsequence of length >= 5,
     *         or empty vector if none exists.
     */
    std::vector<int> findValidPalindromeSubsequence(const std::vector<int>& requestIds) {
        int n = requestIds.size();
        
        if (n < 5) {
            return {};
        }
        
        BetterHashTable<int, std::vector<int>> positions;
        for (int i = 0; i < n; i++) {
            std::vector<int>* position = positions.get(requestIds[i]);

            if (position == nullptr) {
                std::vector<int> newVec = {i};
                positions.insert(requestIds[i], newVec);
                continue;
            }
            
            position->push_back(i);
        }
        
        std::vector<std::pair<int, int>> pairs;
        for (int i = 0; i < n; i++) {
            std::vector<int>* matches = positions.get(requestIds[i]);

            if (matches != nullptr) {
                for (int j : *matches) {
                    if (j >= i + 2) {
                        pairs.push_back({i, j});
                    }
                }
            }
        }
        
        for (const auto& outer : pairs) {
            int i = outer.first;
            int m = outer.second;
            
            for (const auto& inner : pairs) {
                int j = inner.first;
                int l = inner.second;
                
                if (i < j && j < l && l < m) {
                    int k = j + 1;

                    return {i, j, k, l, m};
                }
            }
        }
        
        return {};
    }
};

} // namespace cs251