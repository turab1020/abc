/*
 * ============================================================================
 * Problem: Linked List Cycle (LeetCode #141)
 * ============================================================================
 *
 * Given the head of a linked list, determine if it has a cycle.
 * A cycle means some node's next pointer loops back to a previous node,
 * creating an infinite loop.
 * Return true if cycle exists, false otherwise.
 *
 * Example 1 (cycle):
 *   3 -> 2 -> 0 -> -4
 *        ^____________|   (-4 points back to 2)
 *   Output: true
 *
 * Example 2 (no cycle):
 *   1 -> 2 -> nullptr
 *   Output: false
 *
 * ============================================================================
 * Approach: Floyd's Cycle Detection (Slow and Fast Pointers)
 * ============================================================================
 *
 * slow moves 1 step at a time.
 * fast moves 2 steps at a time.
 *
 * If there is NO cycle:
 *   fast will reach nullptr and we stop - return false.
 *
 * If there IS a cycle:
 *   fast will eventually "lap" slow inside the cycle, and they will meet.
 *   Once slow == fast, we know a cycle exists - return true.
 *
 * Visualization (3->2->0->-4, -4 links back to 2):
 *   Step 0:  slow=3, fast=3
 *   Step 1:  slow=2, fast=0          (slow+1, fast+2)
 *   Step 2:  slow=0, fast=2          (fast: -4->2, wrapped around!)
 *   Step 3:  slow=-4, fast=-4        slow==fast, CYCLE DETECTED!
 *
 * Why does fast always catch slow in a cycle?
 *   Every step, fast reduces the gap between them by 1.
 *   So they are guaranteed to meet.
 *
 * Time:  O(n) - at most we traverse cycle length extra
 * Space: O(1) - only two pointers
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

    // Manual destructor - does NOT follow cycles to avoid infinite loop
    ~SinglyList() {
        // We cannot use the standard destructor when a cycle exists
        // because it would loop forever. We just set head to null for safety.
        head = nullptr;
    }

    Node* getHead() const {
        return head;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    // Returns the newly inserted node (so we can create cycles using it)
    Node* insertAtEnd(const T& val) {
        Node* temp = new Node(val);

        if (isEmpty()) {
            head = temp;
            return temp;
        }

        Node* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }

        curr->next = temp;
        return temp;
    }

    // Creates a cycle: connects the tail to targetNode
    void createCycle(Node* targetNode) {
        if (isEmpty()) {
            return;
        }

        // Find the tail
        Node* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }

        // Point tail's next to targetNode (creates the cycle)
        curr->next = targetNode;
    }

    // ============================================================
    // Solution: Detect Cycle
    // ============================================================
    // slow moves 1 step, fast moves 2 steps.
    // If they ever meet, there is a cycle.
    bool hasCycle() const {
        // Empty list or single node without self-loop has no cycle
        if (head == nullptr || head->next == nullptr) {
            return false;
        }

        Node* slow = head;
        Node* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;          // 1 step
            fast = fast->next->next;    // 2 steps

            // If they meet, cycle confirmed
            if (slow == fast) {
                return true;
            }
        }

        // fast reached nullptr: no cycle
        return false;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: List WITH a cycle
    //   3 -> 2 -> 0 -> -4 -> (back to 2)
    SinglyList<int> list1;
    list1.insertAtEnd(3);
    SinglyList<int>::Node* node2 = list1.insertAtEnd(2);  // save pointer to node 2
    list1.insertAtEnd(0);
    list1.insertAtEnd(-4);
    list1.createCycle(node2);  // Make -4 point back to 2

    cout << "Test 1 (has cycle): ";
    if (list1.hasCycle()) {
        cout << "Cycle detected!" << endl;
    }
    else {
        cout << "No cycle." << endl;
    }
    // Expected: Cycle detected!

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: List WITHOUT a cycle
    //   1 -> 2 -> nullptr
    SinglyList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);

    cout << "Test 2 (no cycle): ";
    if (list2.hasCycle()) {
        cout << "Cycle detected!" << endl;
    }
    else {
        cout << "No cycle." << endl;
    }
    // Expected: No cycle.

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Single node, no cycle
    SinglyList<int> list3;
    list3.insertAtEnd(1);

    cout << "Test 3 (single node): ";
    if (list3.hasCycle()) {
        cout << "Cycle detected!" << endl;
    }
    else {
        cout << "No cycle." << endl;
    }
    // Expected: No cycle.

    return 0;
}
