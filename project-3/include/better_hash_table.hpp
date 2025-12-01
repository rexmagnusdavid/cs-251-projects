#include <cstdlib>
#include <stdexcept>
#include <vector>
#include <climits>

namespace cs251 {

/**
 * @param <K> Type of key the hash table is holding
 * @param <V> Type of value the hash table is holding
 */
template <typename K, typename V>
class BetterHashTable {
private:
    /**
     * Initial size of hash table.
     */
    static constexpr int INIT_CAPACITY = (1 << 4) + 3; // 19
    /**
     * Determines the maximum ratio of number of elements to array size.
     * If the number of elements stored is > LOAD_FACTOR, it should increase
     *   the capacity of the array according to INCREASE_FACTOR.
     * Our hash table will not decrease its size for the duration of its lifetime.
     */
    static constexpr double LOAD_FACTOR = 0.45;

    /**
     * Determines how much to increase the array's capacity.
     * If the array needs to increase in size (see load factor), it should prefer to
     *   increase by the old capacity * INCREASE_FACTOR.  If it cannot increase by
     *   that much (max int), it should increase by some small quantity (<100).
     */
    static constexpr int INCREASE_FACTOR = 2;
    static constexpr int CAPACITY_INCREMENT = 1 << 5;  // 32

    /**
     * Simple storage unit for our hash table
     *
     * 251 students: When you remove an entry in the table, you cannot simply set it to null.
     *    Because we are using quadratic probing, there could be a "chain" of probing misses
     *    which would be disrupted if we just set the current node to null.  Having a "deleted"
     *    field allows us to continue successfully searching for any object whose hash
     *    matches the object we are deleting.  It is up to you to figure out the best way to
     *    use this field, no further guidance will be given.
     */
    struct Node {
        K key;
        V value;
        bool deleted;
        Node(const K& k, const V& v, bool d = false) : key(k), value(v), deleted(d) {}
    };

    /**
     * Array to store elements  (according to the implementation
     *   note in the class header comment).
     */
    std::vector<Node*> table;
    int numElements;

    /**
     * Returns a positive hash of the given key
     * @param key key to hash
     * @return positive hashed value
     */
    int usefulHash(const K& key) const {
        return std::abs((int)std::hash<K>{}(key));
    }

    void resize() {
        int oldCapacity = table.size();
        int newCapacity;
        
        if (oldCapacity <= INT_MAX / INCREASE_FACTOR) {
            newCapacity = oldCapacity * INCREASE_FACTOR;
        }

        if (oldCapacity > INT_MAX / INCREASE_FACTOR) {
            newCapacity = oldCapacity + CAPACITY_INCREMENT;
        }
        
        std::vector<Node*> oldTable = table;
        table.clear();
        table.resize(newCapacity, nullptr);
        numElements = 0;
        
        for (Node* node : oldTable) {
            if (node != nullptr && !node->deleted) {
                insert(node->key, node->value);
            }

            delete node;
        }
    }

public:
    BetterHashTable() : table(INIT_CAPACITY, nullptr), numElements(0) {}

    /**
     * Constructor that initializes the hash table with an initial capacity
     * @param initialCapacity initial table capacity
     * @throws Invalid Argument Exception if the initial capacity is negative
     */
    explicit BetterHashTable(int initialCapacity) {
        if (initialCapacity < 0) {
            throw std::invalid_argument("Initial capacity cannot be negative");
        }
        
        table.resize(initialCapacity, nullptr);
        numElements = 0;
    }

    /**
     * Places the item in the hash table.
     * Passing a key already in the table will modify the original entry in the table.
     *
     * @param key   key to associate with the value
     * @param value item to store in the hash table
     */
    void insert(const K& key, const V& value) {
        double currentLoadFactor = static_cast<double>(numElements) / table.size();
        if (currentLoadFactor > LOAD_FACTOR) {
            resize();
        }
        
        int hashValue = usefulHash(key) % table.size();
        int insertIndex = -1;
        
        for (int i = 0; i < table.size(); i++) {
            int index = (hashValue + i * i) % table.size();
            
            if (table[index] == nullptr) {
                if (insertIndex == -1) {
                    insertIndex = index;
                }

                table[insertIndex] = new Node(key, value, false);
                numElements++;

                return;
            }
            
            if (table[index]->deleted) {
                if (insertIndex == -1) {
                    insertIndex = index;
                }
            }
            
            if (table[index]->key == key) {
                table[index]->value = value;
                table[index]->deleted = false;
                
                return;
            }
        }
        
        if (insertIndex != -1) {
            table[insertIndex] = new Node(key, value, false);
            numElements++;
        }
    }

    /**
     * Removes the key, value pair associated with the given key
     *
     * @param key key/value to remove
     */
    void remove(const K& key) {
        int hashValue = usefulHash(key) % table.size();

        for (int i = 0; i < table.size(); i++) {
            int index = (hashValue + i * i) % table.size();
            
            if (table[index] == nullptr) {
                return;
            }
            
            if (!table[index]->deleted && table[index]->key == key) {
                table[index]->deleted = true;
                numElements--;
                
                return;
            }
        }
    }

    /**
     * Retrieves a value based on the given key
     *
     * @param key key to search by
     * @return pointer to the value associated with the key or null if it does not exist
     */
    V* get(const K& key) const {
        int hashValue = usefulHash(key) % table.size();

        for (int i = 0; i < table.size(); i++) {
            int index = (hashValue + i * i) % table.size();
            
            if (table[index] == nullptr) {
                return nullptr;
            }
            
            if (!table[index]->deleted && table[index]->key == key) {
                return &(table[index]->value);
            }
        }
        
        return nullptr;
    }

    /**
     * Returns true if this hash table contains the given key.
     *
     * @param key key to check for
     * @return true iff the hash table contains a mapping for the specified key,
     */
    bool containsKey(const K& key) const {
        return get(key) != nullptr;
    }

    /**
     * Empties the hash table.
     */
    void clear() {
        for (Node* node : table) {
            delete node;
        }

        table.clear();
        table.resize(INIT_CAPACITY, nullptr);
        numElements = 0;
    }

    /**
     * Returns the number of items in the hash table
     *
     * @return integer representing the number of elements in the hash table
     */
    int size() const {
        return numElements;
    }
};

} // namespace cs251
