/*
 * ============================================================================
 * Problem: Reverse Linked List (LeetCode #206)
 * ============================================================================
 *
 * Given the head of a singly linked list, reverse the list and return
 * the new head (which was the old tail).
 *
 * Example:
 *   Input:  1 -> 2 -> 3 -> 4 -> 5 -> nullptr
 *   Output: 5 -> 4 -> 3 -> 2 -> 1 -> nullptr
 *
 * ============================================================================
 * Approach: Iterative Three-Pointer (prev, current, nextNode)
 * ============================================================================
 *
 * We walk through the list and at each node we reverse the arrow:
 * instead of pointing forward, we make it point backward (to prev).
 *
 * Three pointers:
 *   prev    - the node we just processed (initially nullptr = new tail)
 *   current - the node we are currently reversing
 *   nextNode- saved copy of current->next before we overwrite it
 *
 * Visualization (1->2->3->4->5):
 *
 *   Initial:   prev=null  current=1   nextNode=?
 *
 *   Step 1:  save nextNode=2, set 1->next=null(prev), move prev=1, current=2
 *            null <- 1    2 -> 3 -> 4 -> 5
 *
 *   Step 2:  save nextNode=3, set 2->next=1, move prev=2, current=3
 *            null <- 1 <- 2    3 -> 4 -> 5
 *
 *   Step 3:  save nextNode=4, set 3->next=2, move prev=3, current=4
 *            null <- 1 <- 2 <- 3    4 -> 5
 *
 *   Step 4:  save nextNode=5, set 4->next=3, move prev=4, current=5
 *   Step 5:  save nextNode=null, set 5->next=4, move prev=5, current=null
 *
 *   current=null: loop ends. prev=5 is the new head!
 *   Result: 5 -> 4 -> 3 -> 2 -> 1 -> nullptr
 *
 * Time:  O(n) - single pass
 * Space: O(1) - only three pointers
 * ============================================================================
 */

#include <iostream>
using namespace std;

// ============================================================
// Template Singly Linked List Class
// ============================================================
template <class T>
class SinglyList {
public:
    class Node {
    public:
        T data;
        Node* next;

        Node(const T& val) {
            data = val;
            next = nullptr;
        }
    };

private:
    Node* head;

public:
    SinglyList() {
        head = nullptr;
    }

    ~SinglyList() {
        Node* temp;
        while (head != nullptr) {
            temp = head;
            head = head->next;
            delete temp;
        }
    }

    Node* getHead() const {
        return head;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    void insertAtEnd(const T& val) {
        Node* temp = new Node(val);

        if (isEmpty()) {
            head = temp;
            return;
        }

        Node* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }

        curr->next = temp;
    }

    void print() const {
        if (isEmpty()) {
            cout << "(empty)" << endl;
            return;
        }

        Node* curr = head;
        while (curr != nullptr) {
            cout << curr->data;
            if (curr->next != nullptr) {
                cout << " -> ";
            }
            curr = curr->next;
        }
        cout << " -> nullptr" << endl;
    }

    // ============================================================
    // Solution: Reverse the linked list in place
    // ============================================================
    // prev starts as nullptr because the old head becomes the new tail
    // and the new tail must point to nullptr.
    void reverseList() {
        Node* prev = nullptr;
        Node* current = head;
        Node* nextNode = nullptr;

        while (current != nullptr) {
            // Step 1: Save the next node before breaking the forward link
            nextNode = current->next;

            // Step 2: Reverse the link (point current backward to prev)
            current->next = prev;

            // Step 3: Advance prev to current
            prev = current;

            // Step 4: Advance current to the saved nextNode
            current = nextNode;
        }

        // prev is now the new head (the old last node)
        head = prev;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: 1 -> 2 -> 3 -> 4 -> 5
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    list1.insertAtEnd(3);
    list1.insertAtEnd(4);
    list1.insertAtEnd(5);

    cout << "Original: ";
    list1.print();
    list1.reverseList();
    cout << "Reversed: ";
    list1.print();
    // Expected: 5 -> 4 -> 3 -> 2 -> 1 -> nullptr

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: 1 -> 2
    SinglyList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);

    cout << "Original: ";
    list2.print();
    list2.reverseList();
    cout << "Reversed: ";
    list2.print();
    // Expected: 2 -> 1 -> nullptr

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Single node
    SinglyList<int> list3;
    list3.insertAtEnd(1);

    cout << "Original: ";
    list3.print();
    list3.reverseList();
    cout << "Reversed: ";
    list3.print();
    // Expected: 1 -> nullptr (unchanged)

    cout << "\n------------------------------------------\n" << endl;

    // Test 4: Empty list
    SinglyList<int> list4;

    cout << "Original (empty): ";
    list4.print();
    list4.reverseList();
    cout << "Reversed (empty): ";
    list4.print();
    // Expected: (empty)

    return 0;
}
