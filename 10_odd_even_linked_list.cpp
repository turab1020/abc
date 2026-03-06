/*
 * ============================================================================
 * Problem: Odd Even Linked List (LeetCode #328)
 * ============================================================================
 *
 * Given the head of a singly linked list, group all nodes at ODD positions
 * together, followed by all nodes at EVEN positions. Return the reordered list.
 *
 * Note: Position 1 is ODD, position 2 is EVEN, etc. (1-indexed, by position,
 *       NOT by value.)
 *
 * Example 1:
 *   Input:  1 -> 2 -> 3 -> 4 -> 5
 *   Odd positions (1,3,5):    nodes  1, 3, 5
 *   Even positions (2,4):     nodes  2, 4
 *   Output: 1 -> 3 -> 5 -> 2 -> 4
 *
 * Example 2:
 *   Input:  2 -> 1 -> 3 -> 5 -> 6 -> 4 -> 7
 *   Odd  (1,3,5,7): nodes 2, 3, 6, 7
 *   Even (2,4,6):   nodes 1, 5, 4
 *   Output: 2 -> 3 -> 6 -> 7 -> 1 -> 5 -> 4
 *
 * ============================================================================
 * Approach: Two Separate Chains (odd-chain and even-chain)
 * ============================================================================
 *
 * Maintain two pointers:
 *   odd  - current tail of the odd chain
 *   even - current tail of the even chain
 *
 * Keep evenHead to remember where the even chain starts.
 * At the end, connect: odd tail -> evenHead.
 *
 * Visualization (1->2->3->4->5):
 *   odd=1, even=2, evenHead=2
 *
 *   Step 1: odd->next = even->next (1->next = 3), odd = 3
 *           even->next = odd->next (2->next = 4), even = 4
 *
 *   Step 2: odd->next = even->next (3->next = 5), odd = 5
 *           even->next = odd->next (4->next = null), even = null
 *
 *   even is null, loop ends. Connect: 5->next = evenHead (2)
 *   Result: 1->3->5->2->4
 *
 * Why "while (even != null && even->next != null)":
 *   - even != null: even-chain still exists
 *   - even->next != null: there is an odd node after current even node
 *
 * Time:  O(n) - single pass
 * Space: O(1) - only pointers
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
    // Solution: Odd-Even reordering
    // ============================================================
    // Alternately weave nodes into two chains, then concatenate.
    void oddEvenList() {
        if (head == nullptr || head->next == nullptr) {
            return;
        }

        Node* odd = head;          // Points to current tail of the odd chain
        Node* even = head->next;   // Points to current tail of the even chain
        Node* evenHead = even;     // Save even chain's head to attach at end

        // Advance both pointers, reconnecting the chains alternately
        while (even != nullptr && even->next != nullptr) {
            // Connect current odd node to the next odd node (even's next)
            odd->next = even->next;
            odd = odd->next;

            // Connect current even node to the next even node (updated odd's next)
            even->next = odd->next;
            even = even->next;
        }

        // Attach the even chain at the tail of the odd chain
        odd->next = evenHead;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: 1->2->3->4->5 (odd length)
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    list1.insertAtEnd(3);
    list1.insertAtEnd(4);
    list1.insertAtEnd(5);

    cout << "Original: ";
    list1.print();
    list1.oddEvenList();
    cout << "Odd-Even: ";
    list1.print();
    // Expected: 1 -> 3 -> 5 -> 2 -> 4

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: 2->1->3->5->6->4->7 (even length)
    SinglyList<int> list2;
    list2.insertAtEnd(2);
    list2.insertAtEnd(1);
    list2.insertAtEnd(3);
    list2.insertAtEnd(5);
    list2.insertAtEnd(6);
    list2.insertAtEnd(4);
    list2.insertAtEnd(7);

    cout << "Original: ";
    list2.print();
    list2.oddEvenList();
    cout << "Odd-Even: ";
    list2.print();
    // Expected: 2 -> 3 -> 6 -> 7 -> 1 -> 5 -> 4

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Two nodes
    SinglyList<int> list3;
    list3.insertAtEnd(1);
    list3.insertAtEnd(2);

    cout << "Original: ";
    list3.print();
    list3.oddEvenList();
    cout << "Odd-Even: ";
    list3.print();
    // Expected: 1 -> 2 (no change)

    return 0;
}
