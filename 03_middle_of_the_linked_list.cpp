/*
 * ============================================================================
 * Problem: Middle of the Linked List (LeetCode #876)
 * ============================================================================
 *
 * Given the head of a singly linked list, return the middle node.
 * If there are two middle nodes (even length), return the SECOND middle.
 *
 * Example 1 (Odd length - 5 nodes):
 *   Input:  1 -> 2 -> 3 -> 4 -> 5
 *   Output: Node 3   (list from middle: 3 -> 4 -> 5)
 *
 * Example 2 (Even length - 6 nodes):
 *   Input:  1 -> 2 -> 3 -> 4 -> 5 -> 6
 *   Output: Node 4   (second middle, list from middle: 4 -> 5 -> 6)
 *
 * ============================================================================
 * Approach: Slow and Fast Pointers (Tortoise and Hare)
 * ============================================================================
 *
 * slow moves 1 step at a time.
 * fast moves 2 steps at a time.
 * When fast reaches the end, slow is at the middle.
 *
 * Visualization (5 nodes: 1->2->3->4->5):
 *   Start:   slow=1, fast=1
 *   Step 1:  slow=2, fast=3
 *   Step 2:  slow=3, fast=5   (fast->next is null, stop)
 *   Answer:  slow = node 3  (the middle!)
 *
 * Visualization (6 nodes: 1->2->3->4->5->6):
 *   Start:   slow=1, fast=1
 *   Step 1:  slow=2, fast=3
 *   Step 2:  slow=3, fast=5
 *   Step 3:  slow=4, fast=null (stop)
 *   Answer:  slow = node 4  (second middle for even length!)
 *
 * Why it works: fast moves 2x as fast as slow.
 * When fast has covered the full list, slow has covered half.
 *
 * Time:  O(n) - single pass
 * Space: O(1) - two pointers only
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

    // Print from a given node to the end
    void printFrom(Node* startNode) const {
        Node* curr = startNode;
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
    // Solution: Find Middle Node
    // ============================================================
    // slow moves 1 step, fast moves 2 steps.
    // When fast cannot move 2 steps, slow is at the middle.
    Node* middleNode() const {
        if (isEmpty()) {
            return nullptr;
        }

        Node* slow = head;
        Node* fast = head;

        // Continue as long as fast and fast->next both exist
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;          // slow: 1 step
            fast = fast->next->next;    // fast: 2 steps
        }

        // slow is now at the middle node
        return slow;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: Odd length (5 nodes), middle = node 3
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    list1.insertAtEnd(3);
    list1.insertAtEnd(4);
    list1.insertAtEnd(5);

    cout << "List 1: ";
    list1.print();

    SinglyList<int>::Node* mid1 = list1.middleNode();
    cout << "Middle node value: " << mid1->data << endl;
    cout << "From middle onwards: ";
    list1.printFrom(mid1);
    // Expected: 3  and  3 -> 4 -> 5

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: Even length (6 nodes), middle = node 4 (second middle)
    SinglyList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);
    list2.insertAtEnd(3);
    list2.insertAtEnd(4);
    list2.insertAtEnd(5);
    list2.insertAtEnd(6);

    cout << "List 2: ";
    list2.print();

    SinglyList<int>::Node* mid2 = list2.middleNode();
    cout << "Middle node value: " << mid2->data << endl;
    cout << "From middle onwards: ";
    list2.printFrom(mid2);
    // Expected: 4  and  4 -> 5 -> 6

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Single node
    SinglyList<int> list3;
    list3.insertAtEnd(1);

    cout << "List 3 (single node): ";
    list3.print();

    SinglyList<int>::Node* mid3 = list3.middleNode();
    cout << "Middle node value: " << mid3->data << endl;
    // Expected: 1

    return 0;
}
