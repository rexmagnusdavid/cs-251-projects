#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace cs251 {

template <typename K, typename = void>
struct has_hash_method : std::false_type {};

template <typename K>
struct has_hash_method<K, std::void_t<decltype(std::declval<K>().hash())>> : std::true_type {};

template <typename K>
class BloomFilter {
private:
    /** Default bit-array size. */
    static constexpr int INIT_BIT_SIZE   = 1024;

    /** Default number of hash functions. */
    static constexpr int INIT_HASH_COUNT = 3;

    /** Number of bits that the bloom filter can use */
    int bitSize;

    /** Number of hash functions that the bloom filter will use */
    int hashCount;

    /** Byte array to allow for bitwise manipulation */
    std::vector<uint8_t> bits;

    /** Hash Function */
    int hash(const K& key, int seed, int m) const {

        int firstHash;
        if constexpr (has_hash_method<K>::value) {
            firstHash = static_cast<int>(key.hash() % m);
        } else {
            firstHash = static_cast<int>(std::hash<K>{}(key) % m);
        }
        int secondHash = 1;
        int primeBase = 131; // base for polynomial rolling hash

        std::string str;
        if constexpr (has_hash_method<K>::value) {
            str = key.toString();  // custom type with toString()
        } else if constexpr (std::is_same<K, std::string>()) {
            str = key;             // already a string
        } else {
            str = std::to_string(key); // numeric types
        }

        for (char c : str) {
            secondHash = (primeBase * secondHash + static_cast<int>(c)) % m;
        }

        return ((firstHash + (seed * secondHash) % m + (seed * seed) % m) % m + m) % m;
    }

public:
    // Default constructor
    BloomFilter() : BloomFilter(INIT_BIT_SIZE, INIT_HASH_COUNT) {}

    /**
     *
     * @param bitSize: number of bits in the filter
     * @param hashCount: number of different hash functions to use
     * @throws Invalid Argument Exception if either parameter is <= 0
     */
    BloomFilter(int bitSize, int hashCount) {
        if (bitSize <= 0 || hashCount <= 0) {
            throw std::invalid_argument("bitSize and hashCount must be positive");
        }

        this->bitSize = bitSize;
        this->hashCount = hashCount;
        int byteSize = (bitSize + 7) / 8;
        bits.resize(byteSize, 0);
    }

    /**
     * Add a value to the bloom filter
     * @param key: value to be added
     */
    void insert(const K& key) {
        for (int i = 0; i < hashCount; i++) {
            int bitIndex = hash(key, i, bitSize);
            int byteIndex = bitIndex / 8;
            int bitOffset = bitIndex % 8;
            bits[byteIndex] |= (1 << bitOffset);
        }
    }

    /**
     * Check whether the given key might be in the filter
     * @param key: value to check
     * @return true if the given key might be in the filter, false if it's definitely not.
     */
    bool lookup(const K& key) const {
        for (int i = 0; i < hashCount; i++) {
            int bitIndex = hash(key, i, bitSize);
            int byteIndex = bitIndex / 8;
            int bitOffset = bitIndex % 8;

            if ((bits[byteIndex] & (1 << bitOffset)) == 0) {
                return false;
            }
        }

        return true;
    }

    /**
     * Empties the bloom filter
     */
    void clear() {
        std::fill(bits.begin(), bits.end(), 0);
    }
};

} // namespace cs251
