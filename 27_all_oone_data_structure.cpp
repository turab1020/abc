/*
 * ============================================================================
 * Problem: All O`one Data Structure (LeetCode #432)
 * ============================================================================
 *
 * Implement a data structure with O(1) operations:
 *   inc(key):    Increment the count of key by 1. If not present, count = 1.
 *   dec(key):    Decrement the count of key by 1. Remove if count becomes 0.
 *   getMaxKey(): Return a key with the maximum count. Return "" if empty.
 *   getMinKey(): Return a key with the minimum count. Return "" if empty.
 *
 * ============================================================================
 * Approach: Doubly Linked List of Frequency Buckets + HashMap
 * ============================================================================
 *
 * CORE IDEA: A doubly linked list where each bucket node represents a
 * specific frequency count. The list is ORDERED by count (ascending left to right).
 *
 *   head(dummy) <-> [count=1: {a,b}] <-> [count=3: {c}] <-> tail(dummy)
 *
 *   getMinKey() = any key in the FIRST real bucket (next of head)
 *   getMaxKey() = any key in the LAST real bucket (prev of tail)
 *
 * Supporting structures:
 *   keyCount  : unordered_map<string, int>          → each key's current count
 *   countBucket: unordered_map<int, BucketNode*>    → count → bucket node pointer
 *
 * inc(key):
 *   oldCount = keyCount[key], newCount = oldCount + 1
 *   Move key from bucket[oldCount] to bucket[newCount].
 *   If bucket[newCount] doesn't exist, create it right after bucket[oldCount].
 *   If bucket[oldCount] becomes empty, remove it.
 *
 * dec(key):
 *   oldCount = keyCount[key], newCount = oldCount - 1
 *   Move key from bucket[oldCount] to bucket[newCount] (if newCount > 0).
 *   If newCount == 0, just remove key entirely.
 *   If bucket[oldCount] becomes empty, remove it.
 *
 * Each BucketNode stores:
 *   int count,  unordered_set<string> keys,  prev/next pointers.
 *
 * Time:  O(1) average for all operations (amortized)
 * Space: O(n) where n = distinct keys
 * ============================================================================
 */

#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
using namespace std;

// ============================================================
// Bucket node in the doubly linked list (represents one frequency)
// ============================================================
class BucketNode {
public:
    int count;
    unordered_set<string> keys;
    BucketNode* prev;
    BucketNode* next;

    BucketNode(int c) {
        count = c;
        prev  = nullptr;
        next  = nullptr;
    }
};

// ============================================================
// AllOne data structure
// ============================================================
class AllOne {
private:
    BucketNode* head;   // Dummy sentinel at the front (min end)
    BucketNode* tail;   // Dummy sentinel at the back (max end)

    unordered_map<string, int>          keyCount;    // key → current count
    unordered_map<int, BucketNode*>     countBucket; // count → bucket node

    // -------------------------------------------------------
    // Insert a new bucket node RIGHT AFTER 'prevNode'
    // -------------------------------------------------------
    BucketNode* insertAfter(BucketNode* prevNode, int count) {
        BucketNode* newBucket = new BucketNode(count);
        newBucket->prev = prevNode;
        newBucket->next = prevNode->next;
        prevNode->next->prev = newBucket;
        prevNode->next = newBucket;
        countBucket[count] = newBucket;
        return newBucket;
    }

    // -------------------------------------------------------
    // Remove a bucket node from the list (and from countBucket map)
    // -------------------------------------------------------
    void removeBucket(BucketNode* bucket) {
        countBucket.erase(bucket->count);
        bucket->prev->next = bucket->next;
        bucket->next->prev = bucket->prev;
        delete bucket;
    }

public:
    AllOne() {
        head = new BucketNode(0);   // Dummy min sentinel
        tail = new BucketNode(0);   // Dummy max sentinel
        head->next = tail;
        tail->prev = head;
    }

    ~AllOne() {
        BucketNode* curr = head;
        while (curr != nullptr) {
            BucketNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    // ----------------------------------------------------------
    // Increment the count of key by 1
    // ----------------------------------------------------------
    void inc(const string& key) {
        int oldCount = 0;
        if (keyCount.find(key) != keyCount.end()) {
            oldCount = keyCount[key];
        }
        int newCount = oldCount + 1;
        keyCount[key] = newCount;

        // Find or create bucket for newCount
        BucketNode* oldBucket = nullptr;
        if (oldCount > 0) {
            oldBucket = countBucket[oldCount];
        }

        BucketNode* newBucket = nullptr;
        if (countBucket.find(newCount) != countBucket.end()) {
            newBucket = countBucket[newCount];
        } else {
            // Create new bucket right after oldBucket (or after head if count was 0)
            if (oldBucket != nullptr) {
                newBucket = insertAfter(oldBucket, newCount);
            } else {
                newBucket = insertAfter(head, newCount);
            }
        }

        // Move key from old bucket to new bucket
        newBucket->keys.insert(key);

        if (oldBucket != nullptr) {
            oldBucket->keys.erase(key);
            if (oldBucket->keys.empty()) {
                removeBucket(oldBucket);
            }
        }
    }

    // ----------------------------------------------------------
    // Decrement the count of key by 1. Remove if count reaches 0.
    // ----------------------------------------------------------
    void dec(const string& key) {
        if (keyCount.find(key) == keyCount.end()) {
            return;
        }

        int oldCount = keyCount[key];
        int newCount = oldCount - 1;

        BucketNode* oldBucket = countBucket[oldCount];
        oldBucket->keys.erase(key);

        if (newCount == 0) {
            // Remove key entirely
            keyCount.erase(key);
        } else {
            keyCount[key] = newCount;

            // Find or create bucket for newCount
            BucketNode* newBucket = nullptr;
            if (countBucket.find(newCount) != countBucket.end()) {
                newBucket = countBucket[newCount];
            } else {
                // newCount is one less than oldCount, so insert BEFORE oldBucket
                newBucket = insertAfter(oldBucket->prev, newCount);
            }

            newBucket->keys.insert(key);
        }

        if (oldBucket->keys.empty()) {
            removeBucket(oldBucket);
        }
    }

    // ----------------------------------------------------------
    // Return any key with the MAXIMUM count
    // ----------------------------------------------------------
    string getMaxKey() const {
        if (tail->prev == head) {
            return "";
        }
        return *(tail->prev->keys.begin());
    }

    // ----------------------------------------------------------
    // Return any key with the MINIMUM count
    // ----------------------------------------------------------
    string getMinKey() const {
        if (head->next == tail) {
            return "";
        }
        return *(head->next->keys.begin());
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    AllOne obj;

    obj.inc("hello");
    obj.inc("hello");
    cout << "getMaxKey(): " << obj.getMaxKey() << endl;   // Expected: "hello"
    cout << "getMinKey(): " << obj.getMinKey() << endl;   // Expected: "hello"

    obj.inc("leet");
    cout << "\nAfter inc(leet):" << endl;
    cout << "getMaxKey(): " << obj.getMaxKey() << endl;   // Expected: "hello"
    cout << "getMinKey(): " << obj.getMinKey() << endl;   // Expected: "leet"

    obj.inc("leet");
    obj.inc("leet");
    cout << "\nAfter inc(leet) x2 more (leet count = 3, hello count = 2):" << endl;
    cout << "getMaxKey(): " << obj.getMaxKey() << endl;   // Expected: "leet"
    cout << "getMinKey(): " << obj.getMinKey() << endl;   // Expected: "hello"

    obj.dec("leet");
    obj.dec("leet");
    obj.dec("leet");
    cout << "\nAfter dec(leet) x3 (leet count = 0, removed):" << endl;
    cout << "getMaxKey(): " << obj.getMaxKey() << endl;   // Expected: "hello"
    cout << "getMinKey(): " << obj.getMinKey() << endl;   // Expected: "hello"

    cout << "\n------------------------------------------\n" << endl;

    AllOne obj2;
    cout << "Empty getMaxKey(): \"" << obj2.getMaxKey() << "\"" << endl;  // Expected: ""
    cout << "Empty getMinKey(): \"" << obj2.getMinKey() << "\"" << endl;  // Expected: ""

    return 0;
}
