/*
 * ============================================================================
 * Problem 30: Find the Second Largest Element (Iterator Practice)
 * ============================================================================
 *
 * Given a DoublyLinkedList of integers, find the SECOND LARGEST element.
 * If the list has fewer than 2 distinct values, return -1.
 *
 * Example 1:
 *   List: 3 -> 1 -> 4 -> 1 -> 5 -> 9 -> 2 -> 6
 *   Largest        = 9
 *   Second Largest = 6
 *   Output: 6
 *
 * Example 2:
 *   List: 5 -> 5 -> 5
 *   All values are the same → Output: -1
 *
 * ============================================================================
 * Approach: Two-variable scan using forward iterator
 * ============================================================================
 *
 * Keep two variables:
 *   first  = the largest value seen so far
 *   second = the second largest value seen so far
 *
 * Walk with a forward iterator (begin → end):
 *   If current > first:   second = first, first = current
 *   Elif current > second AND current != first:  second = current
 *
 * Initialize both to INT_MIN.
 * After the scan, if second is still INT_MIN, no second distinct value exists.
 *
 * Demonstrates: forward iterator (begin, end, operator++, operator*)
 *
 * Time:  O(n) - single pass
 * Space: O(1)
 * ============================================================================
 */

#include <iostream>
#include <climits>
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

    iterator begin() { return iterator(head->next); }
    iterator end()   { return iterator(tail); }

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
    // Solution: Find the second largest distinct element
    // Uses: forward iterator (begin, end, ++, *)
    // ============================================================
    T secondLargest() {
        if (isEmpty()) {
            cout << "List is empty!" << endl;
            return T(-1);
        }

        T first  = INT_MIN;   // Largest value seen
        T second = INT_MIN;   // Second largest distinct value seen

        for (iterator it = begin(); it != end(); ++it) {
            T val = *it;

            if (val > first) {
                // val beats current largest: old largest becomes second
                second = first;
                first  = val;
            } else if (val > second && val != first) {
                // val is not the largest but beats current second
                second = val;
            }
        }

        if (second == INT_MIN) {
            // No second distinct value found
            return T(-1);
        }

        return second;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: General case
    DoublyLinkedList<int> list1;
    list1.insertAtEnd(3);
    list1.insertAtEnd(1);
    list1.insertAtEnd(4);
    list1.insertAtEnd(1);
    list1.insertAtEnd(5);
    list1.insertAtEnd(9);
    list1.insertAtEnd(2);
    list1.insertAtEnd(6);

    cout << "List: ";
    list1.print();
    cout << "Second Largest: " << list1.secondLargest() << endl;
    // Expected: 6

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: All same values
    DoublyLinkedList<int> list2;
    list2.insertAtEnd(5);
    list2.insertAtEnd(5);
    list2.insertAtEnd(5);

    cout << "List: ";
    list2.print();
    cout << "Second Largest: " << list2.secondLargest() << endl;
    // Expected: -1

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Two elements
    DoublyLinkedList<int> list3;
    list3.insertAtEnd(7);
    list3.insertAtEnd(3);

    cout << "List: ";
    list3.print();
    cout << "Second Largest: " << list3.secondLargest() << endl;
    // Expected: 3

    return 0;
}
