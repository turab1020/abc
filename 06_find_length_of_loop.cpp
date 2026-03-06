/*
 * ============================================================================
 * Problem: Find Length of Loop (GeeksforGeeks)
 * ============================================================================
 *
 * Given the head of a linked list that may contain a loop (cycle),
 * return the number of nodes in the loop.
 * If there is no loop, return 0.
 *
 * Example 1:
 *   1 -> 2 -> 3 -> 4 -> 5
 *              ^           |
 *              |___________|    (5 points back to 3)
 *   Loop contains: 3 -> 4 -> 5 -> 3  (3 nodes)
 *   Output: 3
 *
 * Example 2:
 *   1 -> 2 -> 3 -> nullptr
 *   Output: 0
 *
 * ============================================================================
 * Approach: Floyd's Detection + Count Loop Length
 * ============================================================================
 *
 * Step 1: Detect the loop using slow (1 step) and fast (2 steps) pointers.
 *         When they meet, we know we are INSIDE the loop.
 *
 * Step 2: Count the loop length.
 *         Keep one pointer at the meeting point.
 *         Move another pointer one step at a time and count until
 *         it returns to the meeting point.
 *
 * Visualization (loop: 3->4->5->3, meeting point = node 4 or 5):
 *   Phase 1: slow and fast meet at some node inside [3, 4, 5]
 *
 *   Phase 2: start counting from meeting point:
 *     meeting -> next -> next -> ... -> back to meeting
 *     count each step = loop length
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

    // Skips normal cleanup since cycles would cause infinite loops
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

    // Connect the tail node to the given targetNode (creates the loop)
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
    // Helper: Count nodes in the loop starting from meetingPoint
    // ============================================================
    // Move from meetingPoint until we return to it, counting steps.
    int countLoopLength(Node* meetingPoint) const {
        Node* curr = meetingPoint->next;
        int count = 1;  // count the meeting point itself

        while (curr != meetingPoint) {
            count++;
            curr = curr->next;
        }

        return count;
    }

    // ============================================================
    // Solution: Find Length of the Loop
    // ============================================================
    int findLengthOfLoop() const {
        if (head == nullptr || head->next == nullptr) {
            return 0;
        }

        // Phase 1: Use Floyd's algorithm to find meeting point
        Node* slow = head;
        Node* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast) {
                // They met inside the loop - count the loop length
                return countLoopLength(slow);
            }
        }

        // No cycle found
        return 0;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: Loop of length 3 (3->4->5->3)
    //   1 -> 2 -> 3 -> 4 -> 5
    //              ^           |
    //              |___________|
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    SinglyList<int>::Node* loopStart = list1.insertAtEnd(3);
    list1.insertAtEnd(4);
    list1.insertAtEnd(5);
    list1.createCycle(loopStart);  // 5 -> 3

    cout << "Test 1 - Length of loop: " << list1.findLengthOfLoop() << endl;
    // Expected: 3

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: No loop
    //   1 -> 2 -> 3 -> nullptr
    SinglyList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);
    list2.insertAtEnd(3);

    cout << "Test 2 - Length of loop: " << list2.findLengthOfLoop() << endl;
    // Expected: 0

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Entire list is a loop (1->2->3->1), length = 3
    SinglyList<int> list3;
    SinglyList<int>::Node* headNode = list3.insertAtEnd(1);
    list3.insertAtEnd(2);
    list3.insertAtEnd(3);
    list3.createCycle(headNode);  // 3 -> 1

    cout << "Test 3 - Length of loop: " << list3.findLengthOfLoop() << endl;
    // Expected: 3

    return 0;
}
