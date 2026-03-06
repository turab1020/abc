/*
 * ============================================================================
 * Problem: Design HashMap (LeetCode #706)
 * ============================================================================
 *
 * Implement a HashMap without using any built-in hash table libraries.
 *
 * Required operations:
 *   - put(key, value)  : Insert or update the key-value pair.
 *   - get(key)         : Return value for key, or -1 if not found.
 *   - remove(key)      : Delete the key and its value from the map.
 *
 * Constraints: 0 <= key, value <= 10^6
 *
 * ============================================================================
 * Approach: Separate Chaining with Singly Linked Lists
 * ============================================================================
 *
 * Same as the HashSet, but each node stores BOTH a key AND a value.
 *
 *   Hash function: bucket index = key % BUCKET_COUNT
 *   BUCKET_COUNT = 1009 (prime)
 *
 * put(key, value):
 *   Compute index. Walk chain. If key exists, UPDATE its value. Else insert.
 *
 * get(key):
 *   Compute index. Walk chain for matching key. Return value or -1.
 *
 * remove(key):
 *   Compute index. Walk chain to find key. Unlink and delete the node.
 *
 * Visualization (BUCKET_COUNT = 5):
 *   put(1, 10):  bucket[1] → [key=1, val=10]
 *   put(6, 20):  bucket[1] → [key=1, val=10] -> [key=6, val=20]  (1 and 6 collide)
 *   get(6):      walk bucket[1]: 1 != 6, then 6 == 6 → return 20
 *   put(6, 99):  walk bucket[1]: find key=6, update val to 99
 *
 * Time:  O(n/k) average per operation
 * Space: O(n + k)
 * ============================================================================
 */

#include <iostream>
using namespace std;

// ============================================================
// Node stores a key-value pair
// ============================================================
class KVNode {
public:
    int key;
    int value;
    KVNode* next;

    KVNode(int k, int v) {
        key   = k;
        value = v;
        next  = nullptr;
    }
};

// ============================================================
// MyHashMap using separate chaining
// ============================================================
class MyHashMap {
private:
    static const int BUCKET_COUNT = 1009;    // Prime number
    KVNode* buckets[BUCKET_COUNT];

    int getIndex(int key) const {
        return key % BUCKET_COUNT;
    }

public:
    MyHashMap() {
        for (int i = 0; i < BUCKET_COUNT; i++) {
            buckets[i] = nullptr;
        }
    }

    ~MyHashMap() {
        for (int i = 0; i < BUCKET_COUNT; i++) {
            KVNode* curr = buckets[i];
            while (curr != nullptr) {
                KVNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }

    // ----------------------------------------------------------
    // Insert or update key-value pair
    // ----------------------------------------------------------
    void put(int key, int value) {
        int index = getIndex(key);

        // Search for existing key — if found, update value
        KVNode* curr = buckets[index];
        while (curr != nullptr) {
            if (curr->key == key) {
                curr->value = value;
                return;
            }
            curr = curr->next;
        }

        // Key not found — insert at the front of the chain
        KVNode* newNode = new KVNode(key, value);
        newNode->next = buckets[index];
        buckets[index] = newNode;
    }

    // ----------------------------------------------------------
    // Return value for key, or -1 if not found
    // ----------------------------------------------------------
    int get(int key) const {
        int index = getIndex(key);

        KVNode* curr = buckets[index];
        while (curr != nullptr) {
            if (curr->key == key) {
                return curr->value;
            }
            curr = curr->next;
        }
        return -1;
    }

    // ----------------------------------------------------------
    // Remove the key and its value from the map
    // ----------------------------------------------------------
    void remove(int key) {
        int index = getIndex(key);

        KVNode* curr = buckets[index];
        KVNode* prev = nullptr;

        while (curr != nullptr) {
            if (curr->key == key) {
                if (prev == nullptr) {
                    buckets[index] = curr->next;   // Removing the head
                } else {
                    prev->next = curr->next;
                }
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        // Not found — do nothing
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    MyHashMap hashMap;

    hashMap.put(1, 1);
    hashMap.put(2, 2);

    cout << "get(1): " << hashMap.get(1) << endl;    // Expected: 1
    cout << "get(3): " << hashMap.get(3) << endl;    // Expected: -1 (not exists)

    hashMap.put(2, 1);   // Update key 2's value to 1
    cout << "get(2) after update: " << hashMap.get(2) << endl;   // Expected: 1

    hashMap.remove(2);
    cout << "get(2) after remove: " << hashMap.get(2) << endl;   // Expected: -1

    cout << "\n------------------------------------------\n" << endl;

    // Test colliding keys (both go into bucket 0 with BUCKET_COUNT=1009)
    hashMap.put(0, 100);
    hashMap.put(1009, 200);
    hashMap.put(2018, 300);

    cout << "get(0):    " << hashMap.get(0)    << endl;   // Expected: 100
    cout << "get(1009): " << hashMap.get(1009) << endl;   // Expected: 200
    cout << "get(2018): " << hashMap.get(2018) << endl;   // Expected: 300

    hashMap.remove(1009);
    cout << "get(1009) after remove: " << hashMap.get(1009) << endl;   // Expected: -1
    cout << "get(0) still there:     " << hashMap.get(0)    << endl;   // Expected: 100

    return 0;
}
