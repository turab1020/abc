/*
 * ============================================================================
 * Problem 35: Merge Two Sorted Doubly Linked Lists (Iterator Practice)
 * ============================================================================
 *
 * Given two SORTED DoublyLinkedLists, merge them into a single sorted
 * DoublyLinkedList. The result list should also be doubly linked.
 *
 * Example:
 *   List1: 1 -> 3 -> 5 -> 7
 *   List2: 2 -> 4 -> 6 -> 8
 *   Merged: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8
 *
 * Example 2:
 *   List1: 1 -> 2 -> 4
 *   List2: 1 -> 3 -> 4
 *   Merged: 1 -> 1 -> 2 -> 3 -> 4 -> 4
 *
 * ============================================================================
 * Approach: Two-Iterator Merge into Result List
 * ============================================================================
 *
 * Walk both lists simultaneously with a forward iterator on each.
 * At each step, compare the current elements:
 *   - Take the SMALLER one, insert at end of result, advance that iterator.
 * When one list is exhausted, copy all remaining nodes from the other.
 *
 * This is the classic merge step of merge sort, adapted for iterators.
 *
 * Demonstrates:
 *   - Two simultaneous forward iterators on different lists
 *   - Iterator comparison (it != end())
 *   - operator* to read values
 *   - operator++ to advance
 *   - Draining one iterator when the other is exhausted
 *
 * Time:  O(m + n) - one pass through each list
 * Space: O(m + n) - result is a new list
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
    // Solution: Merge THIS list (sorted) with OTHER list (sorted).
    // The result is stored in a new third list (returned by value).
    // Uses: two simultaneous forward iterators on different lists
    // ============================================================
    DoublyLinkedList<T> mergeSorted(DoublyLinkedList<T>& other) {
        DoublyLinkedList<T> result;

        iterator it1 = begin();
        iterator it2 = other.begin();

        // Compare front elements and add the smaller one to result
        while (it1 != end() && it2 != other.end()) {
            if (*it1 <= *it2) {
                result.insertAtEnd(*it1);
                ++it1;
            } else {
                result.insertAtEnd(*it2);
                ++it2;
            }
        }

        // Drain remaining elements from list 1 (if any)
        while (it1 != end()) {
            result.insertAtEnd(*it1);
            ++it1;
        }

        // Drain remaining elements from list 2 (if any)
        while (it2 != other.end()) {
            result.insertAtEnd(*it2);
            ++it2;
        }

        return result;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: Interleaved values
    DoublyLinkedList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(3);
    list1.insertAtEnd(5);
    list1.insertAtEnd(7);

    DoublyLinkedList<int> list2;
    list2.insertAtEnd(2);
    list2.insertAtEnd(4);
    list2.insertAtEnd(6);
    list2.insertAtEnd(8);

    cout << "List1:  ";
    list1.print();
    cout << "List2:  ";
    list2.print();

    DoublyLinkedList<int> merged1 = list1.mergeSorted(list2);
    cout << "Merged: ";
    merged1.print();
    // Expected: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: Overlapping values
    DoublyLinkedList<int> list3;
    list3.insertAtEnd(1);
    list3.insertAtEnd(2);
    list3.insertAtEnd(4);

    DoublyLinkedList<int> list4;
    list4.insertAtEnd(1);
    list4.insertAtEnd(3);
    list4.insertAtEnd(4);

    cout << "List3:  ";
    list3.print();
    cout << "List4:  ";
    list4.print();

    DoublyLinkedList<int> merged2 = list3.mergeSorted(list4);
    cout << "Merged: ";
    merged2.print();
    // Expected: 1 -> 1 -> 2 -> 3 -> 4 -> 4

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: One empty list
    DoublyLinkedList<int> list5;
    list5.insertAtEnd(5);
    list5.insertAtEnd(10);
    list5.insertAtEnd(15);

    DoublyLinkedList<int> list6;   // empty

    cout << "List5:  ";
    list5.print();
    cout << "List6:  (empty)" << endl;

    DoublyLinkedList<int> merged3 = list5.mergeSorted(list6);
    cout << "Merged: ";
    merged3.print();
    // Expected: 5 -> 10 -> 15

    return 0;
}
