/*
 * ============================================================================
 * Problem: Linked List Cycle II (LeetCode #142)
 * ============================================================================
 *
 * Given the head of a linked list, return the NODE WHERE THE CYCLE BEGINS.
 * If there is no cycle, return nullptr.
 *
 * Example:
 *   3 -> 2 -> 0 -> -4
 *        ^____________|   (-4 points back to 2)
 *   Output: Node with value 2 (cycle starts here)
 *
 * ============================================================================
 * Approach: Floyd's Algorithm - Two Phases
 * ============================================================================
 *
 * Phase 1: Detect cycle using slow (1 step) and fast (2 steps) pointers.
 *          They meet inside the cycle if one exists.
 *
 * Phase 2: Find where the cycle starts.
 *          Reset one pointer to head.
 *          Move both pointers 1 step at a time.
 *          They meet exactly at the cycle start!
 *
 * ============================================================================
 * Mathematical Proof:
 * ============================================================================
 *
 *   Let:  F = distance from head to cycle start
 *         A = distance from cycle start to meeting point
 *         C = total cycle length
 *
 *   When slow and fast meet:
 *     slow traveled:  F + A
 *     fast traveled:  F + A + n*C     (n full extra loops)
 *
 *   Since fast = 2 * slow:
 *     2*(F + A) = F + A + n*C
 *     F + A = n*C
 *     F = n*C - A
 *     F = (n-1)*C + (C - A)
 *
 *   (C - A) is the remaining distance from meeting point back to cycle start.
 *   So moving F steps from head AND F steps from meeting point
 *   both arrive at the cycle start simultaneously.
 *
 * Visualization (head->A...->cycleStart->B...->meetPoint->...->cycleStart):
 *   Phase 1: slow and fast meet at meetPoint inside the cycle.
 *   Phase 2: pointer1 starts at head, pointer2 stays at meetPoint.
 *            Both move 1 step until they meet = CYCLE START!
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

    // Skips cycle-safe cleanup by just nulling head
    ~SinglyList() {
        head = nullptr;
    }

    Node* getHead() const {
        return head;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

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

    // Creates a cycle: connects tail back to targetNode
    void createCycle(Node* targetNode) {
        if (isEmpty()) {
            return;
        }

        Node* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }

        curr->next = targetNode;
    }

    // ============================================================
    // Solution: Detect Cycle AND Return Start Node
    // ============================================================
    Node* detectCycleStart() const {
        if (head == nullptr || head->next == nullptr) {
            return nullptr;
        }

        // ---- Phase 1: Detect cycle ----
        Node* slow = head;
        Node* fast = head;
        bool cycleFound = false;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast) {
                cycleFound = true;
                break;  // They met inside the cycle
            }
        }

        // No cycle found
        if (!cycleFound) {
            return nullptr;
        }

        // ---- Phase 2: Find cycle start ----
        // Reset one pointer to head; other stays at meeting point
        Node* pointer1 = head;
        Node* pointer2 = slow;  // slow is at the meeting point

        // Move both 1 step at a time until they meet
        while (pointer1 != pointer2) {
            pointer1 = pointer1->next;
            pointer2 = pointer2->next;
        }

        // Both pointers are now at the cycle start
        return pointer1;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: Cycle starts at node 2
    //   3 -> 2 -> 0 -> -4 -> (back to 2)
    SinglyList<int> list1;
    list1.insertAtEnd(3);
    SinglyList<int>::Node* cycleStart1 = list1.insertAtEnd(2);
    list1.insertAtEnd(0);
    list1.insertAtEnd(-4);
    list1.createCycle(cycleStart1);  // tail (-4) -> cycleStart (2)

    SinglyList<int>::Node* result1 = list1.detectCycleStart();

    if (result1 != nullptr) {
        cout << "Test 1 - Cycle starts at node with value: " << result1->data << endl;
    }
    else {
        cout << "Test 1 - No cycle." << endl;
    }
    // Expected: 2

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: No cycle
    SinglyList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);

    SinglyList<int>::Node* result2 = list2.detectCycleStart();

    if (result2 != nullptr) {
        cout << "Test 2 - Cycle starts at node with value: " << result2->data << endl;
    }
    else {
        cout << "Test 2 - No cycle." << endl;
    }
    // Expected: No cycle.

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Single-node cycle (node points to itself)
    SinglyList<int> list3;
    SinglyList<int>::Node* singleNode = list3.insertAtEnd(1);
    singleNode->next = singleNode;  // Points to itself

    SinglyList<int>::Node* result3 = list3.detectCycleStart();

    if (result3 != nullptr) {
        cout << "Test 3 - Cycle starts at node with value: " << result3->data << endl;
    }
    else {
        cout << "Test 3 - No cycle." << endl;
    }
    // Expected: 1

    return 0;
}
