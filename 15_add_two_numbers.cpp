/*
 * ============================================================================
 * Problem: Add Two Numbers (LeetCode #2)
 * ============================================================================
 *
 * You are given two non-empty linked lists representing two NON-NEGATIVE integers.
 * The digits are stored in REVERSE ORDER (least significant digit first).
 * Add the two numbers and return the sum as a linked list (also in reverse order).
 *
 * Example 1:
 *   l1 = 2 -> 4 -> 3  (represents 342)
 *   l2 = 5 -> 6 -> 4  (represents 465)
 *   342 + 465 = 807
 *   Output: 7 -> 0 -> 8
 *
 * Example 2:
 *   l1 = 0
 *   l2 = 0
 *   Output: 0
 *
 * Example 3:
 *   l1 = 9 -> 9 -> 9 -> 9 -> 9 -> 9 -> 9  (9999999)
 *   l2 = 9 -> 9 -> 9 -> 9                 (9999)
 *   Output: 8 -> 9 -> 9 -> 9 -> 0 -> 0 -> 0 -> 1 (10009998)
 *
 * ============================================================================
 * Approach: Digit-by-digit addition with carry
 * ============================================================================
 *
 * Traverse both lists simultaneously. At each position:
 *   sum = d1 + d2 + carry
 *   digit = sum % 10  (current digit of result)
 *   carry = sum / 10  (carry to next position)
 *
 * Continue while EITHER list still has digits OR carry != 0.
 *
 * Visualization (342 + 465):
 *   Pos 0: 2+5+0=7,  digit=7, carry=0 → append 7
 *   Pos 1: 4+6+0=10, digit=0, carry=1 → append 0
 *   Pos 2: 3+4+1=8,  digit=8, carry=0 → append 8
 *   Result: 7->0->8
 *
 * Note: l1 and l2 use separate list objects below. The result is built into
 *       a third list and then printed.
 *
 * Time:  O(max(m,n)) - process each digit once
 * Space: O(max(m,n)) - for the result list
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
    // Solution: Add two numbers given as two list heads
    // ============================================================
    // Both l1 and l2 are stored in REVERSE ORDER (LSB first).
    // The result is stored in 'this' list, also in reverse order.
    void addTwoNumbers(Node* l1, Node* l2) {
        int carry = 0;

        // Process digits while either list has nodes or there is carry
        while (l1 != nullptr || l2 != nullptr || carry != 0) {
            int d1 = 0;
            int d2 = 0;

            if (l1 != nullptr) {
                d1 = l1->data;
                l1 = l1->next;
            }

            if (l2 != nullptr) {
                d2 = l2->data;
                l2 = l2->next;
            }

            int sum = d1 + d2 + carry;
            carry = sum / 10;
            int digit = sum % 10;

            insertAtEnd(digit);
        }
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // ---------------------------------------------------
    // Test 1: 342 + 465 = 807
    // Stored as: l1 = 2->4->3, l2 = 5->6->4
    // ---------------------------------------------------
    SinglyList<int> l1;
    l1.insertAtEnd(2);
    l1.insertAtEnd(4);
    l1.insertAtEnd(3);

    SinglyList<int> l2;
    l2.insertAtEnd(5);
    l2.insertAtEnd(6);
    l2.insertAtEnd(4);

    cout << "l1 (reverse of 342): ";
    l1.print();
    cout << "l2 (reverse of 465): ";
    l2.print();

    SinglyList<int> result1;
    result1.addTwoNumbers(l1.getHead(), l2.getHead());
    cout << "Sum (reverse of 807): ";
    result1.print();
    // Expected: 7 -> 0 -> 8

    cout << "\n------------------------------------------\n" << endl;

    // ---------------------------------------------------
    // Test 2: 0 + 0 = 0
    // ---------------------------------------------------
    SinglyList<int> l3;
    l3.insertAtEnd(0);

    SinglyList<int> l4;
    l4.insertAtEnd(0);

    SinglyList<int> result2;
    result2.addTwoNumbers(l3.getHead(), l4.getHead());
    cout << "0 + 0 = ";
    result2.print();
    // Expected: 0

    cout << "\n------------------------------------------\n" << endl;

    // ---------------------------------------------------
    // Test 3: 9999999 + 9999 = 10009998
    // l1 = 9->9->9->9->9->9->9, l2 = 9->9->9->9
    // ---------------------------------------------------
    SinglyList<int> l5;
    for (int i = 0; i < 7; i++) {
        l5.insertAtEnd(9);
    }

    SinglyList<int> l6;
    for (int i = 0; i < 4; i++) {
        l6.insertAtEnd(9);
    }

    cout << "l5 (reverse of 9999999): ";
    l5.print();
    cout << "l6 (reverse of 9999): ";
    l6.print();

    SinglyList<int> result3;
    result3.addTwoNumbers(l5.getHead(), l6.getHead());
    cout << "Sum (reverse of 10009998): ";
    result3.print();
    // Expected: 8 -> 9 -> 9 -> 9 -> 0 -> 0 -> 0 -> 1

    return 0;
}
