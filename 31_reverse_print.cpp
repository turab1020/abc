/*
 * ============================================================================
 * Problem 31: Reverse Print (Iterator Practice)
 * ============================================================================
 *
 * Given a DoublyLinkedList, print all elements in REVERSE order
 * (from last to first) without modifying the list.
 * Also compute the sum of all elements while iterating backward.
 *
 * Example:
 *   List:          10 -> 20 -> 30 -> 40 -> 50
 *   Reverse print: 50 40 30 20 10
 *   Sum:           150
 *
 * ============================================================================
 * Approach: Backward iterator (rbegin → rend)
 * ============================================================================
 *
 * The DoublyLinkedList provides:
 *   rbegin() → iterator pointing to LAST real node (tail->prev)
 *   rend()   → iterator pointing to dummy head
 *
 * Walk using prefix operator-- until we reach rend():
 *   while (it != rend()) { process *it; --it; }
 *
 * This naturally traverses from the last element to the first.
 *
 * Demonstrates: backward iterator (rbegin, rend, operator--, operator*)
 *
 * Time:  O(n) - single backward pass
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
    // Solution: Print list in reverse and return sum of all elements
    // Uses: backward iterator (rbegin, rend, --, *)
    // ============================================================
    T reversePrint() {
        if (isEmpty()) {
            cout << "(empty)" << endl;
            return T(0);
        }

        T sum = T(0);

        cout << "Reverse: ";

        // Start from the last node and walk backward to the dummy head
        iterator it = rbegin();

        while (it != rend()) {
            cout << *it;
            sum = sum + *it;

            // Check if there is a previous element (not the dummy head)
            iterator prev = it;
            --prev;
            if (prev != rend()) {
                cout << " -> ";
            }

            --it;
        }

        cout << endl;
        return sum;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: Odd number of elements
    DoublyLinkedList<int> list1;
    list1.insertAtEnd(10);
    list1.insertAtEnd(20);
    list1.insertAtEnd(30);
    list1.insertAtEnd(40);
    list1.insertAtEnd(50);

    cout << "List:    ";
    list1.print();
    int sum1 = list1.reversePrint();
    cout << "Sum:     " << sum1 << endl;
    // Expected reverse: 50 -> 40 -> 30 -> 20 -> 10,  Sum: 150

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: Even number of elements
    DoublyLinkedList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);
    list2.insertAtEnd(3);
    list2.insertAtEnd(4);

    cout << "List:    ";
    list2.print();
    int sum2 = list2.reversePrint();
    cout << "Sum:     " << sum2 << endl;
    // Expected reverse: 4 -> 3 -> 2 -> 1,  Sum: 10

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Single element
    DoublyLinkedList<int> list3;
    list3.insertAtEnd(99);

    cout << "List:    ";
    list3.print();
    int sum3 = list3.reversePrint();
    cout << "Sum:     " << sum3 << endl;
    // Expected reverse: 99,  Sum: 99

    return 0;
}
