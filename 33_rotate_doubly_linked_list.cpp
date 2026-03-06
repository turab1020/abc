/*
 * ============================================================================
 * Problem 33: Rotate Doubly Linked List by K Positions (Iterator Practice)
 * ============================================================================
 *
 * Given a DoublyLinkedList of integers, rotate it to the LEFT by k positions.
 * The first k nodes move to the END of the list.
 *
 * Example 1:
 *   Input:  1 -> 2 -> 3 -> 4 -> 5,  k = 2
 *   Output: 3 -> 4 -> 5 -> 1 -> 2
 *   (Nodes at positions 1 and 2 are moved to the end)
 *
 * Example 2:
 *   Input:  1 -> 2 -> 3 -> 4 -> 5,  k = 5
 *   Output: 1 -> 2 -> 3 -> 4 -> 5   (k = length → no change)
 *
 * Example 3:
 *   Input:  1 -> 2 -> 3 -> 4 -> 5,  k = 7
 *   Output: 3 -> 4 -> 5 -> 1 -> 2   (k % 5 = 2 → same as example 1)
 *
 * ============================================================================
 * Approach: Find split point with iterator, reconnect segments
 * ============================================================================
 *
 * Step 1: Count the list length n using a forward iterator scan.
 * Step 2: Compute effective_k = k % n (handle k >= n).
 * Step 3: Advance an iterator exactly effective_k steps from begin()
 *         to find the new head node.
 * Step 4: Reconnect the two halves:
 *           - Take the second segment (from new head to end) and
 *             place the first segment after it.
 *           - This is done by relinking the internal doubly-linked nodes.
 *
 * Visualization (1->2->3->4->5, k=2):
 *
 *   splitPoint iterator is at node 3 (after 2 steps from begin)
 *   First segment:  1 -> 2          (head to node just before splitPoint)
 *   Second segment: 3 -> 4 -> 5     (splitPoint to last node)
 *
 *   Relink:
 *   new list: [3->4->5] + [1->2]
 *   = 3 -> 4 -> 5 -> 1 -> 2
 *
 * To do this, all we need is:
 *   - The node at splitPoint (new head after rotation)
 *   - The node just before splitPoint (its prev, which becomes the new tail)
 *   - The actual last node (which links to old head)
 *
 * Demonstrates:
 *   - Forward iterator to count (begin, end, ++)
 *   - Forward iterator to find split point (advance n steps)
 *   - Backward iterator to find last node (rbegin)
 *   - Direct node manipulation via iterator.curr (friend access)
 *
 * Time:  O(n)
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
    // Solution: Rotate list left by k positions
    // Uses: forward iterator to count, advance to split; rbegin for tail
    // ============================================================
    void rotateLeft(int k) {
        if (isEmpty() || k == 0) {
            return;
        }

        // Step 1: Count the list length
        int n = 0;
        for (iterator it = begin(); it != end(); ++it) {
            n++;
        }

        // Step 2: Reduce k to an effective rotation
        int effective_k = k % n;
        if (effective_k == 0) {
            return;
        }

        // Step 3: Advance iterator to the new head (effective_k steps from begin)
        iterator newHeadIt = begin();
        for (int i = 0; i < effective_k; i++) {
            ++newHeadIt;
        }

        // Step 4: Gather the key nodes using iterator.curr (friend access)
        Node* newHead    = newHeadIt.curr;          // First node of second segment
        Node* splitPrev  = newHead->prev;           // Last node of first segment
        Node* oldHead    = head->next;              // First node of first segment
        Node* lastNode   = tail->prev;              // Last node of second segment

        // Detach: cut between splitPrev and newHead
        splitPrev->next = tail;
        tail->prev = splitPrev;

        // Detach: cut between head dummy and oldHead
        head->next = newHead;
        newHead->prev = head;

        // Attach the first segment after the second segment
        lastNode->next = oldHead;
        oldHead->prev  = lastNode;

        // Close the new tail
        splitPrev->next = tail;
        tail->prev = splitPrev;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: Rotate left by 2
    DoublyLinkedList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    list1.insertAtEnd(3);
    list1.insertAtEnd(4);
    list1.insertAtEnd(5);

    cout << "Original:        ";
    list1.print();
    list1.rotateLeft(2);
    cout << "Rotate left 2:   ";
    list1.print();
    // Expected: 3 -> 4 -> 5 -> 1 -> 2

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: k = length → no change
    DoublyLinkedList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);
    list2.insertAtEnd(3);
    list2.insertAtEnd(4);
    list2.insertAtEnd(5);

    cout << "Original:        ";
    list2.print();
    list2.rotateLeft(5);
    cout << "Rotate left 5:   ";
    list2.print();
    // Expected: 1 -> 2 -> 3 -> 4 -> 5

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: k > length (k % n effective)
    DoublyLinkedList<int> list3;
    list3.insertAtEnd(1);
    list3.insertAtEnd(2);
    list3.insertAtEnd(3);
    list3.insertAtEnd(4);
    list3.insertAtEnd(5);

    cout << "Original:        ";
    list3.print();
    list3.rotateLeft(7);
    cout << "Rotate left 7:   ";
    list3.print();
    // 7 % 5 = 2 → Expected: 3 -> 4 -> 5 -> 1 -> 2

    return 0;
}
