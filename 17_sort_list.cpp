/*
 * ============================================================================
 * Problem: Sort List (LeetCode #148)
 * ============================================================================
 *
 * Given the head of a linked list, return the list sorted in ascending order.
 *
 * Example 1:
 *   Input:  4 -> 2 -> 1 -> 3
 *   Output: 1 -> 2 -> 3 -> 4
 *
 * Example 2:
 *   Input:  -1 -> 5 -> 3 -> 4 -> 0
 *   Output: -1 -> 0 -> 3 -> 4 -> 5
 *
 * ============================================================================
 * Approach: Merge Sort (Top-Down Recursive)
 * ============================================================================
 *
 * Merge sort is ideal for linked lists:
 *   - Split: find the middle, cut the list in two halves
 *   - Recurse: sort each half
 *   - Merge: merge two sorted halves into one sorted list
 *
 * Why merge sort over quick sort?
 *   - Merge sort on linked lists does NOT need random access
 *   - In-place splitting by adjusting pointers
 *   - Guaranteed O(n log n) time
 *
 * Step-by-step for 4->2->1->3:
 *
 *   Split at middle:        [4->2]  and  [1->3]
 *   Split [4->2]:           [4]     and  [2]
 *   Merge [4] and [2]:      [2->4]
 *   Split [1->3]:           [1]     and  [3]
 *   Merge [1] and [3]:      [1->3]
 *   Merge [2->4] and [1->3]: [1->2->3->4]
 *
 * Finding the middle:
 *   Slow/fast pointer technique. Slow is at middle when fast hits end.
 *   Cut after the FIRST half's last node: slow->next = null.
 *
 * Merging two sorted lists:
 *   Use a dummy head. Compare front nodes; append the smaller one.
 *   Attach remaining nodes when one list ends.
 *
 * Time:  O(n log n) — standard merge sort
 * Space: O(log n)   — recursion stack depth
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

    // -------------------------------------------------------
    // Private helper: Find the node that is the END of the first half.
    // Slow advances 1, fast advances 2.
    // When fast reaches the last or null, slow is at the midpoint.
    // Returns slow (the split point: second half starts at slow->next).
    // -------------------------------------------------------
    Node* findMiddle(Node* start) {
        Node* slow = start;
        Node* fast = start->next;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        return slow;    // slow is the last node of the first half
    }

    // -------------------------------------------------------
    // Private helper: Merge two sorted chains; return head of merged chain.
    // -------------------------------------------------------
    Node* merge(Node* a, Node* b) {
        Node dummy = Node(T());   // Temporary dummy node on the stack
        Node* tail = &dummy;

        while (a != nullptr && b != nullptr) {
            if (a->data <= b->data) {
                tail->next = a;
                a = a->next;
            } else {
                tail->next = b;
                b = b->next;
            }
            tail = tail->next;
        }

        // Attach the remaining nodes
        if (a != nullptr) {
            tail->next = a;
        } else {
            tail->next = b;
        }

        return dummy.next;
    }

    // -------------------------------------------------------
    // Private helper: Recursive merge sort on a raw chain.
    // Returns the new head of the sorted chain.
    // -------------------------------------------------------
    Node* mergeSort(Node* start) {
        // Base case: empty or single node is already sorted
        if (start == nullptr || start->next == nullptr) {
            return start;
        }

        // Find the end of the first half
        Node* mid = findMiddle(start);

        // Start of the second half
        Node* secondHalf = mid->next;

        // Cut the list into two halves
        mid->next = nullptr;

        // Sort each half recursively
        Node* left = mergeSort(start);
        Node* right = mergeSort(secondHalf);

        // Merge the two sorted halves
        return merge(left, right);
    }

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
    // Solution: Sort the linked list using merge sort
    // ============================================================
    void sortList() {
        head = mergeSort(head);
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: 4->2->1->3
    SinglyList<int> list1;
    list1.insertAtEnd(4);
    list1.insertAtEnd(2);
    list1.insertAtEnd(1);
    list1.insertAtEnd(3);

    cout << "Original: ";
    list1.print();
    list1.sortList();
    cout << "Sorted:   ";
    list1.print();
    // Expected: 1 -> 2 -> 3 -> 4

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: -1->5->3->4->0
    SinglyList<int> list2;
    list2.insertAtEnd(-1);
    list2.insertAtEnd(5);
    list2.insertAtEnd(3);
    list2.insertAtEnd(4);
    list2.insertAtEnd(0);

    cout << "Original: ";
    list2.print();
    list2.sortList();
    cout << "Sorted:   ";
    list2.print();
    // Expected: -1 -> 0 -> 3 -> 4 -> 5

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Already sorted
    SinglyList<int> list3;
    list3.insertAtEnd(1);
    list3.insertAtEnd(2);
    list3.insertAtEnd(3);

    cout << "Original: ";
    list3.print();
    list3.sortList();
    cout << "Sorted:   ";
    list3.print();
    // Expected: 1 -> 2 -> 3

    cout << "\n------------------------------------------\n" << endl;

    // Test 4: Single element
    SinglyList<int> list4;
    list4.insertAtEnd(42);

    cout << "Original: ";
    list4.print();
    list4.sortList();
    cout << "Sorted:   ";
    list4.print();
    // Expected: 42

    return 0;
}
