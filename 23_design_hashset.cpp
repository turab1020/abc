/*
 * ============================================================================
 * Problem: Design HashSet (LeetCode #705)
 * ============================================================================
 *
 * Implement a HashSet without using any built-in hash table libraries.
 *
 * Required operations:
 *   - add(key)       : Insert key into the set.
 *   - remove(key)    : Remove key from the set if present.
 *   - contains(key)  : Return true if key is in the set.
 *
 * Constraints: 0 <= key <= 10^6
 *
 * ============================================================================
 * Approach: Separate Chaining with Singly Linked Lists
 * ============================================================================
 *
 * A hash table with SEPARATE CHAINING uses an array of buckets. Each bucket
 * is a singly linked list. Collisions are resolved by appending to the chain.
 *
 *   Hash function: bucket index = key % BUCKET_COUNT
 *
 *   BUCKET_COUNT = 1009 (a prime number, reduces collisions)
 *
 * Why use a prime?
 *   Prime-sized tables distribute keys more uniformly across buckets,
 *   reducing clustering and keeping chains short.
 *
 * Visualization (BUCKET_COUNT = 5):
 *   add(5):   bucket[5%5 = 0] → [5]
 *   add(10):  bucket[10%5 = 0] → [5] -> [10]
 *   add(3):   bucket[3%5 = 3]  → [3]
 *   contains(10): bucket[0] → walk chain: 5 → 10 ✓
 *   remove(5):    bucket[0] → remove 5 → [10]
 *
 * Each Node only stores an int key.
 *
 * Time:  O(n/k) average per operation  (n=keys, k=buckets)
 *        O(n)   worst case (all keys in one bucket)
 * Space: O(n + k)
 * ============================================================================
 */

#include <iostream>
using namespace std;

// ============================================================
// Node for the chaining linked list
// ============================================================
class Node {
public:
    int key;
    Node* next;

    Node(int k) {
        key  = k;
        next = nullptr;
    }
};

// ============================================================
// MyHashSet using separate chaining
// ============================================================
class MyHashSet {
private:
    static const int BUCKET_COUNT = 1009;  // A prime number
    Node* buckets[BUCKET_COUNT];           // Array of linked list heads

    int getIndex(int key) const {
        return key % BUCKET_COUNT;
    }

public:
    MyHashSet() {
        // Initialize all bucket heads to nullptr
        for (int i = 0; i < BUCKET_COUNT; i++) {
            buckets[i] = nullptr;
        }
    }

    ~MyHashSet() {
        // Free all chains
        for (int i = 0; i < BUCKET_COUNT; i++) {
            Node* curr = buckets[i];
            while (curr != nullptr) {
                Node* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }

    // ----------------------------------------------------------
    // Add key to the set (no duplicates)
    // ----------------------------------------------------------
    void add(int key) {
        int index = getIndex(key);

        // Check if key already exists in the chain
        Node* curr = buckets[index];
        while (curr != nullptr) {
            if (curr->key == key) {
                return;   // Already present, do nothing
            }
            curr = curr->next;
        }

        // Key not found — insert at the front of the chain (O(1))
        Node* newNode = new Node(key);
        newNode->next = buckets[index];
        buckets[index] = newNode;
    }

    // ----------------------------------------------------------
    // Remove key from the set if present
    // ----------------------------------------------------------
    void remove(int key) {
        int index = getIndex(key);

        Node* curr = buckets[index];
        Node* prev = nullptr;

        while (curr != nullptr) {
            if (curr->key == key) {
                if (prev == nullptr) {
                    // Removing the head of the chain
                    buckets[index] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        // If not found, do nothing
    }

    // ----------------------------------------------------------
    // Check if key exists in the set
    // ----------------------------------------------------------
    bool contains(int key) const {
        int index = getIndex(key);

        Node* curr = buckets[index];
        while (curr != nullptr) {
            if (curr->key == key) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    MyHashSet hashSet;

    hashSet.add(1);
    hashSet.add(2);

    cout << "contains(1): " << hashSet.contains(1) << endl;  // Expected: 1 (true)
    cout << "contains(3): " << hashSet.contains(3) << endl;  // Expected: 0 (false)

    hashSet.add(2);
    cout << "contains(2) after add(2) again: " << hashSet.contains(2) << endl;  // Expected: 1

    hashSet.remove(2);
    cout << "contains(2) after remove(2): " << hashSet.contains(2) << endl;  // Expected: 0 (false)

    cout << "\n------------------------------------------\n" << endl;

    // Test with values that collide in a small bucket table
    hashSet.add(1009);    // 1009 % 1009 = 0 → same bucket as 0
    hashSet.add(0);
    hashSet.add(2018);    // 2018 % 1009 = 0

    cout << "contains(0):    " << hashSet.contains(0)    << endl;   // 1
    cout << "contains(1009): " << hashSet.contains(1009) << endl;   // 1
    cout << "contains(2018): " << hashSet.contains(2018) << endl;   // 1
    hashSet.remove(1009);
    cout << "contains(1009) after remove: " << hashSet.contains(1009) << endl;  // 0

    return 0;
}
