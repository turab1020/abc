/*
 * ============================================================================
 * Problem: Remove Nth Node From End of List (LeetCode #19)
 * ============================================================================
 *
 * Given the head of a linked list, remove the nth node from the END of the
 * list and return the head.
 *
 * Example 1:
 *   Input:  1 -> 2 -> 3 -> 4 -> 5,  n = 2
 *   Output: 1 -> 2 -> 3 -> 5
 *   (The 2nd node from the end is 4)
 *
 * Example 2:
 *   Input:  1,  n = 1
 *   Output: (empty)
 *
 * Example 3:
 *   Input:  1 -> 2,  n = 1
 *   Output: 1
 *
 * ============================================================================
 * Approach: Two Pointers with (n+1) gap
 * ============================================================================
 *
 * Use a DUMMY node before the head so we can handle removal of the actual head.
 * Use two pointers: `fast` and `slow`, both starting at dummy.
 *
 * Step 1: Advance `fast` by (n+1) steps from dummy.
 *         This creates a gap of n+1 between fast and slow.
 *
 * Step 2: Move both `fast` and `slow` together until fast reaches null.
 *         When fast = null, slow is JUST BEFORE the node to delete.
 *
 * Step 3: Delete slow->next.
 *
 * Visualization (1->2->3->4->5, n=2):
 *
 *   dummy -> 1 -> 2 -> 3 -> 4 -> 5 -> null
 *
 *   After step 1 (advance fast by 3 = n+1 = 3 steps from dummy):
 *     fast = 3, slow = dummy
 *
 *   Move together until fast = null:
 *     fast=3, slow=dummy  → fast=4, slow=1
 *     fast=4, slow=1      → fast=5, slow=2
 *     fast=5, slow=2      → fast=null, slow=3
 *
 *   slow = node 3. slow->next = node 4 (the one to delete).
 *   slow->next = slow->next->next = node 5
 *   Delete node 4.
 *
 *   Result: 1 -> 2 -> 3 -> 5
 *
 * Why n+1 gap not n?
 *   We need slow to STOP at the node BEFORE the target, not AT the target.
 *   A gap of n from the end means slow is 1 before the target → n+1 from front.
 *
 * Time:  O(L) - one pass (L = list length)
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
    // Solution: Remove the nth node from the end of the list
    // ============================================================
    void removeNthFromEnd(int n) {
        // Create a temporary dummy node that points to the actual head
        Node* dummy = new Node(T());
        dummy->next = head;

        Node* fast = dummy;
        Node* slow = dummy;

        // Step 1: Advance fast by (n+1) positions from dummy
        for (int i = 0; i <= n; i++) {
            fast = fast->next;
        }

        // Step 2: Move both pointers until fast goes past the end
        while (fast != nullptr) {
            fast = fast->next;
            slow = slow->next;
        }

        // Step 3: slow is now just before the target node
        Node* toDelete = slow->next;
        slow->next = toDelete->next;

        // Update head in case the head was deleted
        head = dummy->next;

        delete dummy;
        delete toDelete;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: Remove 2nd from end of 1->2->3->4->5
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    list1.insertAtEnd(3);
    list1.insertAtEnd(4);
    list1.insertAtEnd(5);

    cout << "Original: ";
    list1.print();
    list1.removeNthFromEnd(2);
    cout << "Remove 2nd from end: ";
    list1.print();
    // Expected: 1 -> 2 -> 3 -> 5

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: Remove only element (n=1)
    SinglyList<int> list2;
    list2.insertAtEnd(1);

    cout << "Original: ";
    list2.print();
    list2.removeNthFromEnd(1);
    cout << "Remove 1st from end: ";
    list2.print();
    // Expected: (empty)

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Remove head (n = length = 2)
    SinglyList<int> list3;
    list3.insertAtEnd(1);
    list3.insertAtEnd(2);

    cout << "Original: ";
    list3.print();
    list3.removeNthFromEnd(2);
    cout << "Remove 2nd from end (head): ";
    list3.print();
    // Expected: 2

    return 0;
}
