/*
 * ============================================================================
 * Problem: Reverse Nodes in k-Group (LeetCode #25)  [HARD]
 * ============================================================================
 *
 * Given the head of a linked list, reverse the nodes k at a time and return
 * the modified list head.
 * If remaining nodes are fewer than k, leave them as-is.
 * k is a positive integer and k <= length of list.
 *
 * Example 1:  k = 2
 *   Input:  1 -> 2 -> 3 -> 4 -> 5
 *   Groups:  [1,2]       [3,4]     [5]
 *   Reverse: [2,1]       [4,3]     [5] (last group < k, no reverse)
 *   Output: 2 -> 1 -> 4 -> 3 -> 5
 *
 * Example 2:  k = 3
 *   Input:  1 -> 2 -> 3 -> 4 -> 5
 *   Groups:  [1,2,3]      [4,5]
 *   Reverse: [3,2,1]      [4,5]  (last group < k, no reverse)
 *   Output: 3 -> 2 -> 1 -> 4 -> 5
 *
 * ============================================================================
 * Approach: Iterative Group Reversal with a Dummy Head
 * ============================================================================
 *
 * We use a dummy node so that we can always talk about "the node before
 * the current group" without special-casing the head.
 *
 * For each group:
 *   1. Check at least k nodes remain (if not, stop).
 *   2. Find the kth node of this group.
 *   3. Reverse the k nodes.
 *   4. Connect: previous_tail -> reversed_head, reversed_tail -> next_group.
 *   5. Move groupPrev forward to the reversed group's tail.
 *
 * Visualization (k=2, list: 1->2->3->4->5):
 *
 *   Dummy -> 1 -> 2 -> 3 -> 4 -> 5
 *   groupPrev = Dummy
 *
 *   Group 1 [1,2]:
 *     kthNode = 2, groupNext = 3
 *     Reverse 1->2 with tail anchored to groupNext:
 *       Result: 2 -> 1 -> (3)
 *     Connect: Dummy->next = 2, groupPrev moves to node 1 (old head = new tail)
 *   Dummy -> 2 -> 1 -> 3 -> 4 -> 5
 *
 *   Group 2 [3,4]:
 *     kthNode = 4, groupNext = 5
 *     Reverse 3->4: Result: 4 -> 3 -> (5)
 *     Connect: 1->next=4, groupPrev moves to node 3
 *   Dummy -> 2 -> 1 -> 4 -> 3 -> 5
 *
 *   Group 3 [5]: only 1 node, < k=2, stop!
 *   Final: 2 -> 1 -> 4 -> 3 -> 5
 *
 * Time:  O(n)
 * Space: O(1)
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
    // Solution: Reverse every k nodes
    // ============================================================
    void reverseKGroup(int k) {
        if (head == nullptr || k == 1) {
            return;
        }

        // Dummy node before head so groupPrev always has a valid node
        Node* dummy = new Node(T());
        dummy->next = head;

        Node* groupPrev = dummy;  // the node just before the current group

        while (true) {
            // Step 1: Check if k nodes remain starting from groupPrev->next
            Node* kthNode = groupPrev;
            for (int i = 0; i < k; i++) {
                kthNode = kthNode->next;
                if (kthNode == nullptr) {
                    // Fewer than k nodes remain, we are done
                    head = dummy->next;
                    delete dummy;
                    return;
                }
            }

            // kthNode is now the kth node from the group start
            // groupNext is the first node of the NEXT group
            Node* groupNext = kthNode->next;

            // Step 2: Reverse k nodes between groupPrev and kthNode
            // We reverse the chain: groupPrev->next ... kthNode
            // Use prev = groupNext so the reversed tail connects to next group
            Node* prev = groupNext;
            Node* curr = groupPrev->next;

            for (int i = 0; i < k; i++) {
                Node* nextNode = curr->next;
                curr->next = prev;
                prev = curr;
                curr = nextNode;
            }
            // After loop: prev = kthNode (new head of reversed group)
            //             groupPrev->next was old group head = new group tail

            // Step 3: Connect previous part to reversed group head
            Node* groupTail = groupPrev->next;  // old head is now tail
            groupPrev->next = prev;              // connect to new head (was kthNode)

            // Step 4: groupTail is the new groupPrev for the next iteration
            groupPrev = groupTail;
        }
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: k = 2, list = 1->2->3->4->5
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    list1.insertAtEnd(3);
    list1.insertAtEnd(4);
    list1.insertAtEnd(5);

    cout << "Original: ";
    list1.print();
    list1.reverseKGroup(2);
    cout << "After k=2: ";
    list1.print();
    // Expected: 2 -> 1 -> 4 -> 3 -> 5

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: k = 3, list = 1->2->3->4->5
    SinglyList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);
    list2.insertAtEnd(3);
    list2.insertAtEnd(4);
    list2.insertAtEnd(5);

    cout << "Original: ";
    list2.print();
    list2.reverseKGroup(3);
    cout << "After k=3: ";
    list2.print();
    // Expected: 3 -> 2 -> 1 -> 4 -> 5

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: k = 1, no change
    SinglyList<int> list3;
    list3.insertAtEnd(1);
    list3.insertAtEnd(2);
    list3.insertAtEnd(3);

    cout << "Original: ";
    list3.print();
    list3.reverseKGroup(1);
    cout << "After k=1: ";
    list3.print();
    // Expected: 1 -> 2 -> 3 (unchanged)

    return 0;
}
