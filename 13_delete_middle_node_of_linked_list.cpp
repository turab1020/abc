/*
 * ============================================================================
 * Problem: Delete the Middle Node of a Linked List (LeetCode #2095)
 * ============================================================================
 *
 * Given the head of a linked list, delete the middle node and return the head.
 *
 * The middle node is the floor(n/2)-th node (0-indexed).
 * For n nodes: middle index = floor(n/2)
 *
 * Example 1: n=5
 *   Input:  1 -> 2 -> 3 -> 4 -> 5
 *   Middle index = floor(5/2) = 2 → node with value 3
 *   Output: 1 -> 2 -> 4 -> 5
 *
 * Example 2: n=4
 *   Input:  1 -> 2 -> 3 -> 4
 *   Middle index = floor(4/2) = 2 → node with value 3
 *   Output: 1 -> 2 -> 4
 *
 * Example 3: n=2
 *   Input:  1 -> 2
 *   Middle index = floor(2/2) = 1 → node with value 2
 *   Output: 1
 *
 * ============================================================================
 * Approach: Slow-Fast Pointer (stop one BEFORE middle)
 * ============================================================================
 *
 * The standard slow/fast trick finds the middle node itself.
 * Here we need the node just BEFORE the middle so we can bypass it.
 *
 * Use a dummy node before head and start slow = dummy, fast = head.
 *   - slow advances 1 step at a time
 *   - fast advances 2 steps at a time
 *
 * When fast reaches the end, slow is at the PREDECESSOR of the middle node.
 *
 * Visualization (1->2->3->4->5):
 *
 *   dummy -> 1 -> 2 -> 3 -> 4 -> 5 -> null
 *   slow=dummy, fast=1
 *
 *   Step 1: slow=1, fast=3
 *   Step 2: slow=2, fast=5
 *   fast->next == null, stop.
 *
 *   slow = 2. slow->next = 3 (the middle). Delete it.
 *   Result: 1 -> 2 -> 4 -> 5
 *
 * Visualization (1->2->3->4):
 *
 *   dummy -> 1 -> 2 -> 3 -> 4 -> null
 *   slow=dummy, fast=1
 *
 *   Step 1: slow=1, fast=3
 *   Step 2: fast->next=4, fast->next->next=null → stop
 *            slow=2, fast is NOT advanced (fast->next->next == null)
 *
 *   Wait — re-examine: loop runs while fast->next != null AND fast->next->next != null
 *   So when fast=3, fast->next=4, fast->next->next=null → loop exits
 *   slow is at 2, delete slow->next (=3). Result: 1->2->4 ✓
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
    // Solution: Delete the middle node of the list
    // ============================================================
    void deleteMiddle() {
        // If there is only one node, delete it
        if (head == nullptr || head->next == nullptr) {
            if (head != nullptr) {
                delete head;
                head = nullptr;
            }
            return;
        }

        // Use a dummy node so slow can start one before head
        Node* dummy = new Node(T());
        dummy->next = head;

        Node* slow = dummy;
        Node* fast = head;

        // fast jumps 2 steps; when fast hits the last node (or null), slow is before middle
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        // slow is now the predecessor of the middle node
        Node* middle = slow->next;
        slow->next = middle->next;
        delete middle;

        // Update head in case it was modified (not the case here, but safe)
        head = dummy->next;
        delete dummy;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: n=5, middle index=2 → delete value 3
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    list1.insertAtEnd(3);
    list1.insertAtEnd(4);
    list1.insertAtEnd(5);

    cout << "Original: ";
    list1.print();
    list1.deleteMiddle();
    cout << "After delete middle: ";
    list1.print();
    // Expected: 1 -> 2 -> 4 -> 5

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: n=4, middle index=2 → delete value 3
    SinglyList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);
    list2.insertAtEnd(3);
    list2.insertAtEnd(4);

    cout << "Original: ";
    list2.print();
    list2.deleteMiddle();
    cout << "After delete middle: ";
    list2.print();
    // Expected: 1 -> 2 -> 4

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: n=2, middle index=1 → delete value 2
    SinglyList<int> list3;
    list3.insertAtEnd(1);
    list3.insertAtEnd(2);

    cout << "Original: ";
    list3.print();
    list3.deleteMiddle();
    cout << "After delete middle: ";
    list3.print();
    // Expected: 1

    cout << "\n------------------------------------------\n" << endl;

    // Test 4: n=1, single node → result is empty
    SinglyList<int> list4;
    list4.insertAtEnd(42);

    cout << "Original: ";
    list4.print();
    list4.deleteMiddle();
    cout << "After delete middle: ";
    list4.print();
    // Expected: (empty)

    return 0;
}
