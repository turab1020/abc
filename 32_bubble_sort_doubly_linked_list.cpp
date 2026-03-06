/*
 * ============================================================================
 * Problem 32: Sort a Doubly Linked List using Bubble Sort (Iterator Practice)
 * ============================================================================
 *
 * Given a DoublyLinkedList of integers, sort it in ascending order using
 * the BUBBLE SORT algorithm — but instead of array indices, use iterators.
 *
 * Example:
 *   Input:  5 -> 3 -> 8 -> 1 -> 9 -> 2
 *   Output: 1 -> 2 -> 3 -> 5 -> 8 -> 9
 *
 * ============================================================================
 * Approach: Bubble Sort with Forward Iterator + Nested Loop
 * ============================================================================
 *
 * Bubble sort: walk the list repeatedly; in each pass compare adjacent pairs
 * and swap out-of-order values. Repeat until no swaps occur in a pass.
 *
 * Instead of swapping nodes (which requires relinking four pointers),
 * we simply SWAP THE DATA (the T values) between adjacent nodes.
 * The nodes themselves stay in place.
 *
 * Algorithm:
 *   do {
 *       swapped = false
 *       for it = begin(); it+1 != end(); ++it {
 *           next_it = it; ++next_it;
 *           if (*it > *next_it) {
 *               swap(*it, *next_it);
 *               swapped = true;
 *           }
 *       }
 *   } while (swapped);
 *
 * Demonstrates:
 *   - Forward iterator (begin, end, operator++, operator*)
 *   - Two iterators walking in sync (it and it_next)
 *   - Dereferencing to read AND write values via T& operator*()
 *
 * Time:  O(n²) - typical bubble sort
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
    // Solution: Bubble sort using iterators
    // Uses: forward iterator (begin, end, ++, *) with writable dereference
    // ============================================================
    void bubbleSort() {
        if (isEmpty()) {
            return;
        }

        bool swapped = true;

        // Keep making passes until no swap happens in a full pass
        while (swapped) {
            swapped = false;

            iterator it = begin();

            while (it != end()) {
                // Get the next element
                iterator it_next = it;
                ++it_next;

                // Stop the inner loop when it_next reaches the end
                if (it_next == end()) {
                    break;
                }

                // If out of order, swap the DATA values (not the nodes)
                if (*it > *it_next) {
                    T temp   = *it;
                    *it      = *it_next;
                    *it_next = temp;

                    swapped = true;
                }

                ++it;
            }
        }
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: Unsorted list
    DoublyLinkedList<int> list1;
    list1.insertAtEnd(5);
    list1.insertAtEnd(3);
    list1.insertAtEnd(8);
    list1.insertAtEnd(1);
    list1.insertAtEnd(9);
    list1.insertAtEnd(2);

    cout << "Before sort: ";
    list1.print();
    list1.bubbleSort();
    cout << "After sort:  ";
    list1.print();
    // Expected: 1 -> 2 -> 3 -> 5 -> 8 -> 9

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: Already sorted
    DoublyLinkedList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);
    list2.insertAtEnd(3);

    cout << "Before sort: ";
    list2.print();
    list2.bubbleSort();
    cout << "After sort:  ";
    list2.print();
    // Expected: 1 -> 2 -> 3

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Reverse sorted
    DoublyLinkedList<int> list3;
    list3.insertAtEnd(5);
    list3.insertAtEnd(4);
    list3.insertAtEnd(3);
    list3.insertAtEnd(2);
    list3.insertAtEnd(1);

    cout << "Before sort: ";
    list3.print();
    list3.bubbleSort();
    cout << "After sort:  ";
    list3.print();
    // Expected: 1 -> 2 -> 3 -> 4 -> 5

    cout << "\n------------------------------------------\n" << endl;

    // Test 4: Duplicates present
    DoublyLinkedList<int> list4;
    list4.insertAtEnd(3);
    list4.insertAtEnd(1);
    list4.insertAtEnd(3);
    list4.insertAtEnd(2);

    cout << "Before sort: ";
    list4.print();
    list4.bubbleSort();
    cout << "After sort:  ";
    list4.print();
    // Expected: 1 -> 2 -> 3 -> 3

    return 0;
}
