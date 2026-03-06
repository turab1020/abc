/*
 * ============================================================================
 * Problem: Merge Two Sorted Lists (LeetCode #21)
 * ============================================================================
 *
 * Merge two sorted singly linked lists and return the merged sorted list.
 * The merged list should be made by splicing together the nodes of the
 * two given lists (not creating new nodes).
 *
 * Example 1:
 *   l1 = 1 -> 2 -> 4
 *   l2 = 1 -> 3 -> 4
 *   Output: 1 -> 1 -> 2 -> 3 -> 4 -> 4
 *
 * Example 2:
 *   l1 = (empty)
 *   l2 = 0
 *   Output: 0
 *
 * ============================================================================
 * Approach: Dummy Head + Two Pointers
 * ============================================================================
 *
 * Create a dummy node as the starting anchor for the result list.
 * Maintain a `tail` pointer that tracks the last merged node.
 *
 * Compare the front nodes of l1 and l2:
 *   - Take the smaller one, attach to tail, advance that list's pointer.
 *   - Move tail forward.
 *
 * When one list is exhausted, attach the remainder of the other.
 *
 * Visualization (1->2->4 and 1->3->4):
 *
 *   dummy -> ?
 *   c1=1, c2=1    → c1 <= c2, take c1=1, tail = node(1), c1 advance
 *   c1=2, c2=1    → c2 <  c1, take c2=1, tail = node(1), c2 advance
 *   c1=2, c2=3    → c1 <= c2, take c1=2, tail = node(2), c1 advance
 *   c1=4, c2=3    → c2 <  c1, take c2=3, tail = node(3), c2 advance
 *   c1=4, c2=4    → c1 <= c2, take c1=4, tail = node(4), c1 advance
 *   c1=null       → attach remaining c2 chain (node 4)
 *
 *   Result: dummy -> 1->1->2->3->4->4
 *
 * Time:  O(m + n) - visit every node once
 * Space: O(1)     - dummy node on stack; no extra heap allocation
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
        cout << endl;
    }

    // ============================================================
    // Solution: Merge two sorted lists into this list.
    // l1 and l2 are raw node pointers into OTHER lists.
    // After this call, 'this' list owns the merged chain.
    // ============================================================
    void mergeTwoLists(Node* l1, Node* l2) {
        // Dummy node as anchor; lives on the stack
        Node dummy = Node(T());
        Node* tail = &dummy;

        // Take the smaller front node at each step
        while (l1 != nullptr && l2 != nullptr) {
            if (l1->data <= l2->data) {
                tail->next = l1;
                l1 = l1->next;
            } else {
                tail->next = l2;
                l2 = l2->next;
            }
            tail = tail->next;
        }

        // Attach whichever list still has nodes
        if (l1 != nullptr) {
            tail->next = l1;
        } else {
            tail->next = l2;
        }

        // The merged list starts at dummy.next
        head = dummy.next;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // -------------------------------------------------------
    // Test 1: 1->2->4  and  1->3->4
    // -------------------------------------------------------
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    list1.insertAtEnd(4);

    SinglyList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(3);
    list2.insertAtEnd(4);

    cout << "l1: ";
    list1.print();
    cout << "l2: ";
    list2.print();

    // Create a third list to hold the result
    SinglyList<int> result1;
    result1.mergeTwoLists(list1.getHead(), list2.getHead());
    cout << "Merged: ";
    result1.print();
    // Expected: 1 -> 1 -> 2 -> 3 -> 4 -> 4

    cout << "\n------------------------------------------\n" << endl;

    // -------------------------------------------------------
    // Test 2: Empty + non-empty
    // -------------------------------------------------------
    SinglyList<int> list3;   // empty
    SinglyList<int> list4;
    list4.insertAtEnd(0);

    cout << "l3 (empty): ";
    list3.print();
    cout << "l4: ";
    list4.print();

    SinglyList<int> result2;
    result2.mergeTwoLists(list3.getHead(), list4.getHead());
    cout << "Merged: ";
    result2.print();
    // Expected: 0

    cout << "\n------------------------------------------\n" << endl;

    // -------------------------------------------------------
    // Test 3: Both empty
    // -------------------------------------------------------
    SinglyList<int> list5;
    SinglyList<int> list6;

    SinglyList<int> result3;
    result3.mergeTwoLists(list5.getHead(), list6.getHead());
    cout << "Both empty merged: ";
    result3.print();
    // Expected: (empty)

    return 0;
}
