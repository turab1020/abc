/*
 * ============================================================================
 * Problem 34: Find All Pairs with a Given Sum (Iterator Practice)
 * ============================================================================
 *
 * Given a SORTED DoublyLinkedList of integers, find ALL pairs of elements
 * whose sum equals a given target. Each pair should be printed once.
 *
 * Example:
 *   List:   1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9
 *   Target: 10
 *   Pairs:  (1, 9)  (2, 8)  (3, 7)  (4, 6)
 *
 * ============================================================================
 * Approach: Two-pointer technique using BOTH directions of the iterator
 * ============================================================================
 *
 * The two-pointer technique on a sorted sequence:
 *   - Left pointer starts at the BEGINNING (smallest element)
 *   - Right pointer starts at the END (largest element)
 *
 * Compare sum of both pointers to target:
 *   - If sum == target: record pair, advance left ++, retreat right --
 *   - If sum < target:  need larger sum → advance left ++
 *   - If sum > target:  need smaller sum → retreat right --
 *
 * Stop when left and right meet or cross (left.curr == right.curr or
 * left.curr == right.curr->next, i.e. they've passed each other).
 *
 * We detect "crossed" by checking if the left iterator's node is to the
 * RIGHT of the right iterator's node — we do this by checking if left
 * has reached or passed right: left.curr == right.curr.
 *
 * Since this is a doubly linked list, we can move both directions with O(1).
 *
 * Demonstrates:
 *   - Forward iterator from begin() → ++
 *   - Backward iterator from rbegin() → --
 *   - Simultaneous use of both in one loop
 *   - Iterator comparison (==) to detect meeting point
 *
 * Time:  O(n) - single two-pointer pass
 * Space: O(1)
 * ============================================================================
 */

#include <iostream>
using namespace std;

template <class T>
class DoublyLinkedList {

private:
    class Node {
    public:
        T data;
        Node* next;
        Node* prev;

        Node() {
            next = nullptr;
            prev = nullptr;
        }

        Node(T d) {
            data = d;
            next = nullptr;
            prev = nullptr;
        }
    };

    Node* head;
    Node* tail;

public:
    class iterator {
        Node* curr;
    public:
        iterator() { curr = nullptr; }
        iterator(Node* p) { curr = p; }

        T& operator*() { return curr->data; }

        iterator& operator++() { curr = curr->next; return *this; }
        iterator operator++(int) { iterator t = *this; curr = curr->next; return t; }
        iterator& operator--() { curr = curr->prev; return *this; }
        iterator operator--(int) { iterator t = *this; curr = curr->prev; return t; }

        bool operator==(iterator it) { return curr == it.curr; }
        bool operator!=(iterator it) { return curr != it.curr; }

        friend class DoublyLinkedList<T>;
    };

    DoublyLinkedList() {
        head = new Node;
        tail = new Node;
        head->next = tail;
        tail->prev = head;
    }

    iterator begin()  { return iterator(head->next); }
    iterator end()    { return iterator(tail); }
    iterator rbegin() { return iterator(tail->prev); }
    iterator rend()   { return iterator(head); }

    bool isEmpty() { return head->next == tail; }

    void insertAtEnd(T val) {
        Node* temp = new Node(val);
        temp->prev = tail->prev;
        temp->next = tail;
        tail->prev->next = temp;
        tail->prev = temp;
    }

    void print() {
        for (iterator it = begin(); it != end(); it++) {
            cout << *it;
            iterator next = it;
            ++next;
            if (next != end()) {
                cout << " -> ";
            }
        }
        cout << endl;
    }

    ~DoublyLinkedList() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    // ============================================================
    // Solution: Print all pairs in a sorted list that sum to target
    // Uses: forward ++ and backward -- iterators simultaneously
    // ============================================================
    void findPairsWithSum(T target) {
        if (isEmpty()) {
            cout << "List is empty!" << endl;
            return;
        }

        iterator left  = begin();    // Start at smallest (front)
        iterator right = rbegin();   // Start at largest (back)

        int pairCount = 0;

        // Continue while left hasn't reached or passed right
        // "Crossed" means left.curr is at or past right.curr
        while (left.curr != right.curr && left.curr != right.curr->next) {
            T sum = *left + *right;

            if (sum == target) {
                // Found a pair
                cout << "  (" << *left << ", " << *right << ")" << endl;
                pairCount++;

                // Move both pointers inward
                ++left;
                --right;
            } else if (sum < target) {
                // Sum too small: move left pointer right to increase sum
                ++left;
            } else {
                // Sum too large: move right pointer left to decrease sum
                --right;
            }
        }

        if (pairCount == 0) {
            cout << "  No pairs found." << endl;
        }
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: Multiple pairs
    DoublyLinkedList<int> list1;
    for (int i = 1; i <= 9; i++) {
        list1.insertAtEnd(i);
    }

    cout << "List:   ";
    list1.print();
    cout << "Pairs summing to 10:" << endl;
    list1.findPairsWithSum(10);
    // Expected: (1,9), (2,8), (3,7), (4,6)

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: No pairs
    DoublyLinkedList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);
    list2.insertAtEnd(3);

    cout << "List:   ";
    list2.print();
    cout << "Pairs summing to 10:" << endl;
    list2.findPairsWithSum(10);
    // Expected: No pairs found

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: One pair
    DoublyLinkedList<int> list3;
    list3.insertAtEnd(1);
    list3.insertAtEnd(5);
    list3.insertAtEnd(7);
    list3.insertAtEnd(9);

    cout << "List:   ";
    list3.print();
    cout << "Pairs summing to 6:" << endl;
    list3.findPairsWithSum(6);
    // Expected: (1, 5) ... wait: 1+5=6 ✓

    return 0;
}
