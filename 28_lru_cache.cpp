/*
 * ============================================================================
 * Problem: LRU Cache (LeetCode #146)
 * ============================================================================
 *
 * Design a data structure that follows the Least Recently Used (LRU) cache
 * eviction policy.
 *
 *   LRUCache(capacity): Initialize with positive capacity.
 *   get(key):           Return value if key exists, else -1.
 *                       Mark this key as MOST recently used.
 *   put(key, value):    Insert or update key-value.
 *                       If capacity is full, EVICT the LEAST recently used key.
 *
 * Both operations must run in O(1) average time.
 *
 * ============================================================================
 * Approach: Doubly Linked List + HashMap
 * ============================================================================
 *
 * TWO data structures work together:
 *
 * 1. Doubly Linked List (order = recency):
 *    - Most Recently Used (MRU) node is at the FRONT (just after dummyHead).
 *    - Least Recently Used (LRU) node is at the BACK (just before dummyTail).
 *    - Moving a node to the front = O(1) with doubly-linked pointers.
 *    - Removing the LRU (tail) = O(1).
 *
 * 2. HashMap:  key → Node* (direct access by key)
 *    - get/put jump directly to a node in the list in O(1).
 *
 * Visual (capacity = 3):
 *   put(1,1): head <-> [1] <-> tail
 *   put(2,2): head <-> [2] <-> [1] <-> tail
 *   put(3,3): head <-> [3] <-> [2] <-> [1] <-> tail
 *   get(1):   move 1 to front: head <-> [1] <-> [3] <-> [2] <-> tail
 *   put(4,4): full → evict LRU (node 2): remove from back,
 *             then insert 4 at front:
 *             head <-> [4] <-> [1] <-> [3] <-> tail
 *
 * Operations summary:
 *   - get(key): find node via map, move to front, return value.
 *   - put(key, value): if exists, update and move to front.
 *                      if new and full, remove LRU node (tail->prev) from list and map.
 *                      then insert new node at front.
 *
 * Time:  O(1) for both get and put
 * Space: O(capacity)
 * ============================================================================
 */

#include <iostream>
#include <unordered_map>
using namespace std;

// ============================================================
// Doubly linked list node for the LRU cache
// ============================================================
class CacheNode {
public:
    int key;
    int value;
    CacheNode* prev;
    CacheNode* next;

    CacheNode(int k, int v) {
        key   = k;
        value = v;
        prev  = nullptr;
        next  = nullptr;
    }
};

// ============================================================
// LRUCache class
// ============================================================
class LRUCache {
private:
    int capacity;
    int size;
    CacheNode* dummyHead;   // Sentinel front (MRU side)
    CacheNode* dummyTail;   // Sentinel back  (LRU side)
    unordered_map<int, CacheNode*> map;   // key → node pointer

    // -------------------------------------------------------
    // Detach a node from its current position in the list
    // -------------------------------------------------------
    void detach(CacheNode* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    // -------------------------------------------------------
    // Insert a node at the FRONT (right after dummyHead)
    // -------------------------------------------------------
    void insertFront(CacheNode* node) {
        node->next = dummyHead->next;
        node->prev = dummyHead;
        dummyHead->next->prev = node;
        dummyHead->next = node;
    }

    // -------------------------------------------------------
    // Move an existing node to the front (mark as MRU)
    // -------------------------------------------------------
    void moveToFront(CacheNode* node) {
        detach(node);
        insertFront(node);
    }

public:
    LRUCache(int cap) {
        capacity = cap;
        size = 0;

        dummyHead = new CacheNode(-1, -1);
        dummyTail = new CacheNode(-1, -1);
        dummyHead->next = dummyTail;
        dummyTail->prev = dummyHead;
    }

    ~LRUCache() {
        CacheNode* curr = dummyHead;
        while (curr != nullptr) {
            CacheNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    // ----------------------------------------------------------
    // Return value of key, or -1 if not found. Marks as MRU.
    // ----------------------------------------------------------
    int get(int key) {
        if (map.find(key) == map.end()) {
            return -1;
        }

        CacheNode* node = map[key];
        moveToFront(node);
        return node->value;
    }

    // ----------------------------------------------------------
    // Insert or update key-value. Evict LRU if over capacity.
    // ----------------------------------------------------------
    void put(int key, int value) {
        if (map.find(key) != map.end()) {
            // Key already exists: update value and move to front
            CacheNode* node = map[key];
            node->value = value;
            moveToFront(node);
            return;
        }

        // New key: check capacity
        if (size == capacity) {
            // Evict the Least Recently Used (node just before dummyTail)
            CacheNode* lru = dummyTail->prev;
            detach(lru);
            map.erase(lru->key);
            delete lru;
            size--;
        }

        // Insert new node at the front
        CacheNode* newNode = new CacheNode(key, value);
        insertFront(newNode);
        map[key] = newNode;
        size++;
    }

    // ----------------------------------------------------------
    // Helper: Print cache contents from MRU to LRU
    // ----------------------------------------------------------
    void printCache() const {
        CacheNode* curr = dummyHead->next;
        cout << "MRU → ";
        while (curr != dummyTail) {
            cout << "[" << curr->key << ":" << curr->value << "]";
            if (curr->next != dummyTail) {
                cout << " <-> ";
            }
            curr = curr->next;
        }
        cout << " ← LRU" << endl;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    LRUCache cache(3);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);
    cout << "After put(1,10), put(2,20), put(3,30):" << endl;
    cache.printCache();

    cout << "\nget(1): " << cache.get(1) << endl;   // Expected: 10, moves 1 to front
    cache.printCache();

    cache.put(4, 40);   // Capacity full: evict LRU (which is 2 now)
    cout << "\nAfter put(4,40) [evicts LRU=2]:" << endl;
    cache.printCache();

    cout << "\nget(2): " << cache.get(2) << endl;   // Expected: -1 (evicted)
    cout << "get(3): " << cache.get(3) << endl;     // Expected: 30

    cache.put(5, 50);   // Evict LRU (1 hasn't been used recently vs 4 and 3)
    cout << "\nAfter put(5,50):" << endl;
    cache.printCache();

    return 0;
}
