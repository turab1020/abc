/*
 * ============================================================================
 * Problem: Remove Duplicates from Sorted List (LeetCode #83)
 * ============================================================================
 *
 * Given the head of a sorted linked list, delete all duplicates such that
 * each element appears only once. Return the sorted list.
 *
 * Example 1:
 *   Input:  1 -> 1 -> 2
 *   Output: 1 -> 2
 *
 * Example 2:
 *   Input:  1 -> 1 -> 2 -> 3 -> 3
 *   Output: 1 -> 2 -> 3
 *
 * ============================================================================
 * Approach: Single Pointer (current)
 * ============================================================================
 *
 * Since the list is sorted, all duplicates are adjacent.
 *
 * Walk with a pointer `curr`. At each node:
 *   - If curr->next has the SAME data as curr, skip it (delete + bypass).
 *   - If curr->next has DIFFERENT data, move curr forward.
 *
 * Visualization (1->1->2->3->3):
 *
 *   curr = 1 (first one)
 *     curr->data (1) == curr->next->data (1)  -> delete curr->next
 *     List: 1 -> 2 -> 3 -> 3
 *
 *   curr = 1 (same node)
 *     curr->data (1) != curr->next->data (2)  -> move curr
 *     curr = 2
 *
 *   curr = 2
 *     curr->data (2) != curr->next->data (3)  -> move curr
 *     curr = 3 (first)
 *
 *   curr = 3 (first)
 *     curr->data (3) == curr->next->data (3)  -> delete curr->next
 *     List: 1 -> 2 -> 3
 *
 *   curr = 3
 *     curr->next == null, loop ends.
 *
 * Time:  O(n) - single pass
 * Space: O(1) - only one pointer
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
    // Solution: Delete duplicate nodes from a sorted list
    // ============================================================
    void deleteDuplicates() {
        Node* curr = head;

        while (curr != nullptr && curr->next != nullptr) {
            if (curr->data == curr->next->data) {
                // Duplicate found: delete the next node and bypass it
                Node* dup = curr->next;
                curr->next = dup->next;
                delete dup;
            } else {
                // No duplicate: safely advance
                curr = curr->next;
            }
        }
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: 1->1->2
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);

    cout << "Original: ";
    list1.print();
    list1.deleteDuplicates();
    cout << "No Dupes:  ";
    list1.print();
    // Expected: 1 -> 2

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: 1->1->2->3->3
    SinglyList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);
    list2.insertAtEnd(3);
    list2.insertAtEnd(3);

    cout << "Original: ";
    list2.print();
    list2.deleteDuplicates();
    cout << "No Dupes:  ";
    list2.print();
    // Expected: 1 -> 2 -> 3

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: All same: 5->5->5->5
    SinglyList<int> list3;
    list3.insertAtEnd(5);
    list3.insertAtEnd(5);
    list3.insertAtEnd(5);
    list3.insertAtEnd(5);

    cout << "Original: ";
    list3.print();
    list3.deleteDuplicates();
    cout << "No Dupes:  ";
    list3.print();
    // Expected: 5

    return 0;
}
