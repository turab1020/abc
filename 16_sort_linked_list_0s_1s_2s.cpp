/*
 * ============================================================================
 * Problem: Sort a Linked List of 0s, 1s, and 2s
 * ============================================================================
 *
 * Given a linked list where each node contains only 0, 1, or 2,
 * sort it in ascending order (0s first, then 1s, then 2s).
 *
 * Example 1:
 *   Input:  1 -> 2 -> 2 -> 1 -> 2 -> 0 -> 2 -> 2
 *   Output: 0 -> 1 -> 1 -> 2 -> 2 -> 2 -> 2 -> 2
 *
 * Example 2:
 *   Input:  2 -> 0 -> 1
 *   Output: 0 -> 1 -> 2
 *
 * ============================================================================
 * Approach: Three Dummy Chains (Dutch National Flag analog for linked lists)
 * ============================================================================
 *
 * Create three separate chains using dummy head nodes:
 *   - zeroes chain: collects all nodes with data = 0
 *   - ones chain:   collects all nodes with data = 1
 *   - twos chain:   collects all nodes with data = 2
 *
 * Walk the original list and append each node to the appropriate chain.
 * Then connect:  (tail of zeroes) -> (head of ones)
 *                (tail of ones)   -> (head of twos)
 *                (tail of twos)->next = null
 *
 * Finally update head of the main list.
 *
 * Visualization (2->0->1->1->0):
 *
 *   After walk:
 *     zeroes: dummy0 -> 0 -> 0
 *     ones:   dummy1 -> 1 -> 1
 *     twos:   dummy2 -> 2
 *
 *   Connect: zeroes tail -> ones dummy1->next = first 1
 *            ones tail   -> twos dummy2->next = first 2
 *            twos tail->next = null
 *
 *   Result: 0 -> 0 -> 1 -> 1 -> 2
 *
 * Why dummy heads?
 *   They allow simple tail->next = newNode without checking if chain is empty.
 *   Real chain starts at dummy->next.
 *
 * Time:  O(n) - one scan to form chains, then O(1) to merge
 * Space: O(1) - no new nodes, just relinking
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
    // Solution: Sort list containing only 0s, 1s, and 2s
    // ============================================================
    void sort012() {
        if (head == nullptr || head->next == nullptr) {
            return;
        }

        // Dummy head nodes for each of the three chains
        Node* dummy0 = new Node(0);
        Node* dummy1 = new Node(1);
        Node* dummy2 = new Node(2);

        // Tail pointers for each chain
        Node* tail0 = dummy0;
        Node* tail1 = dummy1;
        Node* tail2 = dummy2;

        // Walk the list and bucket each node into the correct chain
        Node* curr = head;
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            curr->next = nullptr;   // Detach node before attaching to chain

            if (curr->data == 0) {
                tail0->next = curr;
                tail0 = curr;
            } else if (curr->data == 1) {
                tail1->next = curr;
                tail1 = curr;
            } else {
                tail2->next = curr;
                tail2 = curr;
            }

            curr = nextNode;
        }

        // Connect the three chains together
        // ones chain comes after zeroes chain
        tail0->next = dummy1->next;

        // If ones chain is empty, connect zeroes directly to twos
        if (dummy1->next == nullptr) {
            tail0->next = dummy2->next;
        } else {
            tail1->next = dummy2->next;
        }

        // End the twos chain (tail2->next should already be null, but be explicit)
        tail2->next = nullptr;

        // Update head to start of zeroes chain (skipping dummy)
        head = dummy0->next;

        // Handle edge: if zeroes chain is empty, head starts from ones, etc.
        // Actually: if dummy0->next is null (no 0s), check ones, then twos
        if (head == nullptr) {
            head = dummy1->next;
        }
        if (head == nullptr) {
            head = dummy2->next;
        }

        // Free the dummy nodes
        delete dummy0;
        delete dummy1;
        delete dummy2;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: mixed 0s, 1s, 2s
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    list1.insertAtEnd(2);
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    list1.insertAtEnd(0);
    list1.insertAtEnd(2);
    list1.insertAtEnd(2);

    cout << "Original: ";
    list1.print();
    list1.sort012();
    cout << "Sorted:   ";
    list1.print();
    // Expected: 0 -> 1 -> 1 -> 2 -> 2 -> 2 -> 2 -> 2

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: 2->0->1
    SinglyList<int> list2;
    list2.insertAtEnd(2);
    list2.insertAtEnd(0);
    list2.insertAtEnd(1);

    cout << "Original: ";
    list2.print();
    list2.sort012();
    cout << "Sorted:   ";
    list2.print();
    // Expected: 0 -> 1 -> 2

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Only 2s
    SinglyList<int> list3;
    list3.insertAtEnd(2);
    list3.insertAtEnd(2);
    list3.insertAtEnd(2);

    cout << "Original: ";
    list3.print();
    list3.sort012();
    cout << "Sorted:   ";
    list3.print();
    // Expected: 2 -> 2 -> 2

    return 0;
}
