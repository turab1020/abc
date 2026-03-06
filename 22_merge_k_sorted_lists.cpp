/*
 * ============================================================================
 * Problem: Merge K Sorted Lists (LeetCode #23)
 * ============================================================================
 *
 * Given an array of k sorted linked lists, merge them all into one sorted
 * linked list and return the head.
 *
 * Example 1:
 *   lists = [ 1->4->5, 1->3->4, 2->6 ]
 *   Output: 1->1->2->3->4->4->5->6
 *
 * Example 2:
 *   lists = (empty array)
 *   Output: (empty)
 *
 * ============================================================================
 * Approach: Divide and Conquer (Pairwise Merge)
 * ============================================================================
 *
 * Instead of merging one list at a time (O(kN) total), we merge PAIRS of
 * lists level by level like merge sort — this gives O(N log k):
 *
 * Round 1: Merge pairs → k/2 lists, each ~2N/k long
 * Round 2: Merge pairs → k/4 lists
 * ...
 * Round log k: One merged list
 *
 * Why this is faster than sequential merging:
 *   Sequential:   merge lists one at a time. First merge: O(N), second: O(2N), ...
 *                 Total: O(N * k)
 *   Divide-conquer: Each round does O(N) total work, log k rounds.
 *                   Total: O(N log k)
 *
 * Building block: merge2() — merge two sorted chains.
 *   (Same as the previous problem's logic using a dummy head.)
 *
 * Algorithm:
 *   Start with interval = 1.
 *   Each pass: for i = 0, i += interval*2  → merge lists[i] with lists[i+interval]
 *   Double interval each round until interval >= k.
 *   Result is in lists[0].
 *
 * Visualization (k=4 lists: A, B, C, D):
 *   Round 1 (interval=1): merge(A,B) → lists[0], merge(C,D) → lists[2]
 *   Round 2 (interval=2): merge(lists[0], lists[2]) → lists[0]
 *   Done.
 *
 * Time:  O(N log k)  where N = total nodes across all lists
 * Space: O(1)        (only pointers; recursion depth is O(log k) for merge2)
 * ============================================================================
 */

#include <iostream>
#include <vector>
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
    // Private helper: Merge two sorted chains a and b.
    // Returns head of merged chain.
    // -------------------------------------------------------
    Node* merge2(Node* a, Node* b) {
        Node dummy = Node(T());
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

        if (a != nullptr) {
            tail->next = a;
        } else {
            tail->next = b;
        }

        return dummy.next;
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
    // Solution: Merge k sorted lists using divide and conquer.
    // listHeads: vector of raw node pointers (heads of k sorted lists)
    // After this call, 'this' list owns the fully merged chain.
    // ============================================================
    void mergeKLists(vector<Node*> listHeads) {
        int k = listHeads.size();

        if (k == 0) {
            head = nullptr;
            return;
        }

        if (k == 1) {
            head = listHeads[0];
            return;
        }

        // Divide and conquer: merge pairs, halving the number of lists each round
        int interval = 1;

        while (interval < k) {
            int i = 0;

            while (i < k) {
                int j = i + interval;   // Index of the list to merge with list i

                if (j < k) {
                    listHeads[i] = merge2(listHeads[i], listHeads[j]);
                }

                i += interval * 2;      // Move to the next pair
            }

            interval *= 2;
        }

        head = listHeads[0];
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // -------------------------------------------------------
    // Test 1: k=3, lists: 1->4->5, 1->3->4, 2->6
    // -------------------------------------------------------
    SinglyList<int> l1, l2, l3;
    l1.insertAtEnd(1); l1.insertAtEnd(4); l1.insertAtEnd(5);
    l2.insertAtEnd(1); l2.insertAtEnd(3); l2.insertAtEnd(4);
    l3.insertAtEnd(2); l3.insertAtEnd(6);

    cout << "l1: "; l1.print();
    cout << "l2: "; l2.print();
    cout << "l3: "; l3.print();

    vector<SinglyList<int>::Node*> heads1 = {l1.getHead(), l2.getHead(), l3.getHead()};

    SinglyList<int> result1;
    result1.mergeKLists(heads1);
    cout << "Merged k=3: ";
    result1.print();
    // Expected: 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6

    cout << "\n------------------------------------------\n" << endl;

    // -------------------------------------------------------
    // Test 2: k=1
    // -------------------------------------------------------
    SinglyList<int> single;
    single.insertAtEnd(10);
    single.insertAtEnd(20);

    vector<SinglyList<int>::Node*> heads2 = {single.getHead()};

    SinglyList<int> result2;
    result2.mergeKLists(heads2);
    cout << "Merged k=1: ";
    result2.print();
    // Expected: 10 -> 20

    cout << "\n------------------------------------------\n" << endl;

    // -------------------------------------------------------
    // Test 3: k=0 (empty input)
    // -------------------------------------------------------
    vector<SinglyList<int>::Node*> heads3 = {};

    SinglyList<int> result3;
    result3.mergeKLists(heads3);
    cout << "Merged k=0: ";
    result3.print();
    // Expected: (empty)

    return 0;
}
