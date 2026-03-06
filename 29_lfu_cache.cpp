/*
 * ============================================================================
 * Problem: LFU Cache (LeetCode #460)
 * ============================================================================
 *
 * Design a cache following the Least Frequently Used (LFU) eviction policy.
 *
 *   LFUCache(capacity): Initialize with positive capacity.
 *   get(key):           Return value if key exists, else -1.
 *                       Increment key's use frequency.
 *   put(key, value):    Insert or update key-value.
 *                       Increment key's use frequency.
 *                       If cache is full, evict the LEAST FREQUENTLY USED key.
 *                       Tie-break: evict the LEAST RECENTLY USED among equals.
 *
 * All operations must be O(1) average time.
 *
 * ============================================================================
 * Design: Two HashMaps + HashMap of Doubly Linked Lists
 * ============================================================================
 *
 * Data structures:
 *
 *   keyValue : unordered_map<int, int>
 *              key → its current value
 *
 *   keyFreq  : unordered_map<int, int>
 *              key → its current access frequency
 *
 *   freqList : unordered_map<int, doubly_linked_list>
 *              frequency → DLL of keys with that frequency
 *              - MRU (most recently used at this freq) at FRONT
 *              - LRU (least recently used at this freq) at BACK
 *
 *   minFreq  : the current minimum frequency in the cache
 *
 * CORE OPERATION: updateFreq(key)
 *   Called on every get/put for an existing key.
 *   1. oldFreq = keyFreq[key]
 *   2. Remove key from freqList[oldFreq]. If it becomes empty AND oldFreq == minFreq,
 *      increment minFreq.
 *   3. newFreq = oldFreq + 1. keyFreq[key] = newFreq.
 *   4. Insert key at FRONT of freqList[newFreq] (most recently used).
 *
 * put(key, value) for a NEW key:
 *   If full: evict BACK of freqList[minFreq] (LRU at lowest freq).
 *   Insert key at front of freqList[1], set keyFreq[key] = 1, minFreq = 1.
 *
 * Visual (capacity=2):
 *   put(1,1): keyFreq={1:1}, freqList={1:[1]}, minFreq=1
 *   put(2,2): keyFreq={1:1,2:1}, freqList={1:[2,1]}, minFreq=1
 *   get(1):   freq[1]→2, freqList={1:[2], 2:[1]}, minFreq=1
 *   put(3,3): full → evict LRU at freq 1 = back of freqList[1] = key 2
 *             keyFreq={1:2,3:1}, freqList={1:[3],2:[1]}, minFreq=1
 *   get(2):   -1 (evicted)
 *   get(3):   1 → freq[3]=2, freqList={2:[3,1]}, minFreq=2
 *
 * Time:  O(1) amortized for all operations
 * Space: O(capacity)
 * ============================================================================
 */

#include <iostream>
#include <unordered_map>
using namespace std;

// ============================================================
// Node for the doubly linked list keyed by frequency
// ============================================================
class FreqNode {
public:
    int key;
    FreqNode* prev;
    FreqNode* next;

    FreqNode(int k) {
        key  = k;
        prev = nullptr;
        next = nullptr;
    }
};

// ============================================================
// A doubly linked list used per frequency bucket
// (head = most recently used, tail = least recently used)
// ============================================================
class FreqList {
public:
    FreqNode* dummyHead;
    FreqNode* dummyTail;
    int size;

    FreqList() {
        dummyHead = new FreqNode(-1);
        dummyTail = new FreqNode(-1);
        dummyHead->next = dummyTail;
        dummyTail->prev = dummyHead;
        size = 0;
    }

    ~FreqList() {
        FreqNode* curr = dummyHead;
        while (curr != nullptr) {
            FreqNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    // Insert a node at the front (MRU end)
    void addFront(FreqNode* node) {
        node->next = dummyHead->next;
        node->prev = dummyHead;
        dummyHead->next->prev = node;
        dummyHead->next = node;
        size++;
    }

    // Remove a given node from this list
    void remove(FreqNode* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->prev = nullptr;
        node->next = nullptr;
        size--;
    }

    // Remove and return the LRU node (the one just before dummyTail)
    FreqNode* removeLRU() {
        if (size == 0) {
            return nullptr;
        }
        FreqNode* lru = dummyTail->prev;
        remove(lru);
        return lru;
    }

    bool isEmpty() const {
        return size == 0;
    }
};

// ============================================================
// LFUCache class
// ============================================================
class LFUCache {
private:
    int capacity;
    int currentSize;
    int minFreq;

    unordered_map<int, int>       keyValue;     // key → value
    unordered_map<int, int>       keyFreq;      // key → frequency
    unordered_map<int, FreqList*> freqListMap;  // frequency → DLL of keys
    unordered_map<int, FreqNode*> keyNode;      // key → its FreqNode pointer

    // -------------------------------------------------------
    // Update frequency of an existing key
    // -------------------------------------------------------
    void updateFreq(int key) {
        int oldFreq = keyFreq[key];
        int newFreq = oldFreq + 1;

        FreqList* oldList = freqListMap[oldFreq];
        FreqNode* node = keyNode[key];

        // Remove from old frequency list
        oldList->remove(node);

        // If old list is empty and it was the minimum, bump minFreq
        if (oldList->isEmpty() && oldFreq == minFreq) {
            minFreq = newFreq;
        }

        // Create new frequency list if it doesn't exist
        if (freqListMap.find(newFreq) == freqListMap.end()) {
            freqListMap[newFreq] = new FreqList();
        }

        // Add to new frequency list at front (MRU)
        freqListMap[newFreq]->addFront(node);
        keyFreq[key] = newFreq;
    }

public:
    LFUCache(int cap) {
        capacity    = cap;
        currentSize = 0;
        minFreq     = 0;
    }

    ~LFUCache() {
        // All FreqNode objects are stored in FreqLists; FreqLists free them
        for (auto& pair : freqListMap) {
            delete pair.second;
        }
    }

    // ----------------------------------------------------------
    // Return value for key, or -1 if not found
    // ----------------------------------------------------------
    int get(int key) {
        if (keyValue.find(key) == keyValue.end()) {
            return -1;
        }

        updateFreq(key);
        return keyValue[key];
    }

    // ----------------------------------------------------------
    // Insert or update key-value. Evict LFU if at capacity.
    // ----------------------------------------------------------
    void put(int key, int value) {
        if (capacity == 0) {
            return;
        }

        if (keyValue.find(key) != keyValue.end()) {
            // Key exists: update value, increment frequency
            keyValue[key] = value;
            updateFreq(key);
            return;
        }

        // New key: evict if necessary
        if (currentSize == capacity) {
            FreqList* lruList = freqListMap[minFreq];
            FreqNode* lruNode = lruList->removeLRU();

            if (lruNode != nullptr) {
                keyValue.erase(lruNode->key);
                keyFreq.erase(lruNode->key);
                keyNode.erase(lruNode->key);
                delete lruNode;
                currentSize--;
            }
        }

        // Insert new key with frequency 1
        FreqNode* newNode = new FreqNode(key);
        keyValue[key] = value;
        keyFreq[key] = 1;
        keyNode[key] = newNode;

        if (freqListMap.find(1) == freqListMap.end()) {
            freqListMap[1] = new FreqList();
        }
        freqListMap[1]->addFront(newNode);

        minFreq = 1;
        currentSize++;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Example from LeetCode:
    // capacity = 2
    // put(1,1), put(2,2), get(1) → 1
    // put(3,3) → evict key=2 (freq=1, LRU)
    // get(2) → -1, get(3) → 3, get(1) → 1
    // put(4,4) → evict key=3 (freq=1 after one access, LRU vs key1 has freq=2)
    // get(1)→1, get(3)→-1, get(4)→4

    LFUCache cache(2);

    cache.put(1, 1);
    cache.put(2, 2);
    cout << "get(1): " << cache.get(1) << endl;    // Expected: 1

    cache.put(3, 3);   // Evicts key=2
    cout << "get(2): " << cache.get(2) << endl;    // Expected: -1
    cout << "get(3): " << cache.get(3) << endl;    // Expected: 3

    cache.put(4, 4);   // Evicts key=1 or 3 — depends on freq: key1 freq=2, key3 freq=2 (just accessed)
                       // actually: key1 accessed once (get→2), key3 accessed once (get→2)
                       // tie: key1 was accessed longer ago → evict key1
    cout << "get(1): " << cache.get(1) << endl;    // Expected: -1 (evicted)
    cout << "get(3): " << cache.get(3) << endl;    // Expected: 3
    cout << "get(4): " << cache.get(4) << endl;    // Expected: 4

    cout << "\n------------------------------------------\n" << endl;

    // Test with capacity 1
    LFUCache cache2(1);
    cache2.put(1, 10);
    cout << "get(1): " << cache2.get(1) << endl;    // Expected: 10
    cache2.put(2, 20);   // Evicts key=1
    cout << "get(1): " << cache2.get(1) << endl;    // Expected: -1
    cout << "get(2): " << cache2.get(2) << endl;    // Expected: 20

    return 0;
}
