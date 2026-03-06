/*
 * ============================================================================
 * Problem: Add 1 to a Number Represented as Linked List
 * ============================================================================
 *
 * Given a non-negative integer represented as a singly linked list of digits
 * (most significant digit first), add 1 to the number and return the result
 * as a new (or modified) linked list.
 *
 * Example 1:
 *   Input:  1 -> 2 -> 3
 *   Output: 1 -> 2 -> 4
 *   (123 + 1 = 124)
 *
 * Example 2:
 *   Input:  9 -> 9 -> 9
 *   Output: 1 -> 0 -> 0 -> 0
 *   (999 + 1 = 1000)
 *
 * Example 3:
 *   Input:  1 -> 9 -> 9
 *   Output: 2 -> 0 -> 0
 *   (199 + 1 = 200)
 *
 * ============================================================================
 * Approach: Reverse → Add carry → Reverse back
 * ============================================================================
 *
 * Since we add from the LEAST significant digit (tail), but the list is stored
 * with the MOST significant digit at the head, we can:
 *
 *   1. Reverse the list (so tail becomes head — now we start at ones digit)
 *   2. Add 1 with carry propagation
 *   3. If carry remains after the last node, append a new '1' node
 *   4. Reverse back to restore original order
 *
 * Visualization (9->9->9):
 *
 *   Step 1: Reverse → 9->9->9 (same for all 9s, but pointer reversed)
 *   Step 2:
 *     curr=node(9): 9+1=10, digit=0, carry=1 → curr->data=0, advance
 *     curr=node(9): 9+1=10, digit=0, carry=1 → curr->data=0, advance
 *     curr=node(9): 9+1=10, digit=0, carry=1 → curr->data=0, advance
 *     curr=null, carry=1 → append node(1)
 *   List after add: 0->0->0->1
 *   Step 3: Reverse → 1->0->0->0
 *
 * Time:  O(n) - two passes (one reverse, one addition, one reverse)
 * Space: O(1) - in-place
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

    // -------------------------------------------------------
    // Private helper: Reverse the linked list in place
    // -------------------------------------------------------
    void reverse() {
        Node* prev = nullptr;
        Node* curr = head;
        Node* nextNode = nullptr;

        while (curr != nullptr) {
            nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }

        head = prev;
    }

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
    // Solution: Add 1 to the number stored in this list
    // ============================================================
    void addOne() {
        // Step 1: Reverse the list so we process least significant digit first
        reverse();

        Node* curr = head;
        int carry = 1;   // We are adding 1, so initial carry = 1

        // Step 2: Propagate the addition digit by digit
        while (curr != nullptr && carry != 0) {
            int sum = curr->data + carry;
            curr->data = sum % 10;
            carry = sum / 10;
            curr = curr->next;
        }

        // Step 3: If carry still remains after all digits, prepend a new node
        // (Since list is currently reversed, we insert at front = insertAtEnd after reverse)
        if (carry != 0) {
            insertAtEnd(carry);
        }

        // Step 4: Reverse back to get the most significant digit at head
        reverse();
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: 1->2->3 → 1->2->4
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    list1.insertAtEnd(3);

    cout << "Original: ";
    list1.print();
    list1.addOne();
    cout << "After +1: ";
    list1.print();
    // Expected: 1 -> 2 -> 4

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: 9->9->9 → 1->0->0->0
    SinglyList<int> list2;
    list2.insertAtEnd(9);
    list2.insertAtEnd(9);
    list2.insertAtEnd(9);

    cout << "Original: ";
    list2.print();
    list2.addOne();
    cout << "After +1: ";
    list2.print();
    // Expected: 1 -> 0 -> 0 -> 0

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: 1->9->9 → 2->0->0
    SinglyList<int> list3;
    list3.insertAtEnd(1);
    list3.insertAtEnd(9);
    list3.insertAtEnd(9);

    cout << "Original: ";
    list3.print();
    list3.addOne();
    cout << "After +1: ";
    list3.print();
    // Expected: 2 -> 0 -> 0

    return 0;
}
