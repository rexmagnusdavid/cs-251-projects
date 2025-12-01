#pragma once

#include <vector>
#include <functional>
#include <algorithm>

namespace cs251 {

    struct MinHeap {
        // Heap stores state ids; priorities are given by dist reference.
        const std::vector<double> &key;     // reference to distance array
        std::vector<int> heap;              // heap of state ids
        std::vector<int> pos;               // pos[stateId] = index in heap, -1 if not in heap

        explicit MinHeap(const std::vector<double> &key, int capacity)
            : key(key), pos(capacity, -1) {
            heap.reserve(capacity);
        }

        bool empty() const { return heap.empty(); }
        bool contains(int id) const { return pos[id] != -1; }

        void push(int id) {
            heap.push_back(id);
            pos[id] = heap.size() - 1;
            moveUp(heap.size() - 1);
        }

        void updateKey(int id) {
            if (pos[id] == -1) {
                return;
            }

            int i = pos[id];
            moveUp(i);
            moveDown(i);
        }

        int pop() {
            int root = heap[0];
            pos[root] = -1;
            heap[0] = heap.back();
            pos[heap[0]] = 0;
            heap.pop_back();

            if (!heap.empty()) {
                moveDown(0);
            }

            return root;
        }

    private:
        inline bool lessAt(int i, int j) const {
            // tie-break deterministically by ids
            if (key[heap[i]] != key[heap[j]]) return key[heap[i]] < key[heap[j]];
            return heap[i] < heap[j];
        }

        void moveUp(int i) {
            while (i > 0) {
                int parent = (i - 1) / 2;

                if (lessAt(parent, i)) {
                    break;
                }

                std::swap(heap[i], heap[parent]);
                pos[heap[i]] = i;
                pos[heap[parent]] = parent;
                i = parent;
            }
        }

        void moveDown(int i) {
            int n = heap.size();
            
            while (true) {
                int smallest = i;
                int left = 2 * i + 1;
                int right = 2 * i + 2;
                
                if (left < n && lessAt(left, smallest)) {
                    smallest = left;
                }
                
                if (right < n && lessAt(right, smallest)) {
                    smallest = right;
                }
                
                if (smallest == i) {
                    break;
                }
                
                std::swap(heap[i], heap[smallest]);
                pos[heap[i]] = i;
                pos[heap[smallest]] = smallest;
                i = smallest;
            }
        }
    };

} // namespace cs251