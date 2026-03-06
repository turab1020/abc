/*
 * ============================================================================
 * Problem: Intersection of Two Linked Lists (LeetCode #160)
 * ============================================================================
 *
 * Given the heads of two singly linked lists, return the node at which the
 * two lists intersect (physically share the same node in memory).
 * If they do not intersect, return nullptr.
 *
 * Example:
 *   List A:    4 -> 1 ----\
 *                          8 -> 4 -> 5 -> nullptr
 *   List B: 5 -> 6 -> 1 -/
 *
 *   Output: Node with value 8
 *
 * ============================================================================
 * Approach: Two-Pointer Path Equalization
 * ============================================================================
 *
 * Use two pointers, one for each list.
 * When a pointer reaches the end, redirect it to the HEAD of the OTHER list.
 * Both pointers will then travel the same total distance:
 *   len(A) + len(B)  =  len(B) + len(A)
 * They meet at the intersection, or both become nullptr (no intersection).
 *
 * Visualization (A = [4,1,8,4,5], B = [5,6,1,8,4,5]):
 *   pA travels: 4->1->8->4->5->null | then 5->6->1->[8]  (meets here)
 *   pB travels: 5->6->1->8->4->5->null | then 4->1->[8]  (meets here)
 *
 * Why it works:
 *   Both pointers traverse exactly len(A)+len(B) steps before meeting,
 *   so the "head start" of the longer list is cancelled out.
 *
 * Time:  O(m + n) - both lists traversed at most twice
 * Space: O(1)  - only two pointers
 * ============================================================================
 */

#include <iostream>
using namespace std;

// ============================================================
// Template Singly Linked List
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
        // Standard cleanup - only frees nodes owned by this list
        // (intersection nodes are shared, so be careful to not double-free)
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

    // Insert at end - returns pointer to the new node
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

    // Attach an already-existing node as the next of the tail
    // Used to create shared (intersection) sections without copying
    void attachNode(Node* node) {
        if (isEmpty()) {
            head = node;
            return;
        }

        Node* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }

        curr->next = node;
    }

    // Print list without following shared nodes past the split
    void print() const {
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
    // Solution: Find Intersection with Another List
    // ============================================================
    // Redirect each pointer to the other list's head when it hits null.
    // Both pointers equalize distance and meet at the intersection.
    Node* getIntersectionNode(Node* headA, Node* headB) const {
        if (headA == nullptr || headB == nullptr) {
            return nullptr;
        }

        Node* pA = headA;
        Node* pB = headB;

        // Keep moving until they meet (at intersection or both nullptr)
        while (pA != pB) {
            // When pA reaches the end, send it to headB
            if (pA == nullptr) {
                pA = headB;
            }
            else {
                pA = pA->next;
            }

            // When pB reaches the end, send it to headA
            if (pB == nullptr) {
                pB = headA;
            }
            else {
                pB = pB->next;
            }
        }

        // pA == pB: either both nullptr (no intersection) or intersection node
        return pA;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // ---- Test 1: Two lists that intersect at node with value 8 ----
    //   List A:    4 -> 1 \
    //                      8 -> 4 -> 5
    //   List B: 5 -> 6 -> 1/

    SinglyList<int> listA;
    SinglyList<int> listB;

    // Build the shared (intersection) portion: 8 -> 4 -> 5
    SinglyList<int> sharedPart;
    sharedPart.insertAtEnd(8);
    sharedPart.insertAtEnd(4);
    sharedPart.insertAtEnd(5);

    // List A's private nodes: 4 -> 1
    listA.insertAtEnd(4);
    listA.insertAtEnd(1);
    listA.attachNode(sharedPart.getHead());  // attach the shared section

    // List B's private nodes: 5 -> 6 -> 1
    listB.insertAtEnd(5);
    listB.insertAtEnd(6);
    listB.insertAtEnd(1);
    listB.attachNode(sharedPart.getHead());  // attach the same shared section

    cout << "List A: ";
    listA.print();

    cout << "List B: ";
    listB.print();

    // Run the intersection algorithm
    SinglyList<int> solver;
    SinglyList<int>::Node* intersection =
        solver.getIntersectionNode(listA.getHead(), listB.getHead());

    if (intersection != nullptr) {
        cout << "Intersection at node with value: " << intersection->data << endl;
    }
    else {
        cout << "No intersection found." << endl;
    }
    // Expected: Intersection at node with value: 8

    cout << "\n------------------------------------------\n" << endl;

    // ---- Test 2: No intersection ----
    SinglyList<int> listC;
    listC.insertAtEnd(2);
    listC.insertAtEnd(6);
    listC.insertAtEnd(4);

    SinglyList<int> listD;
    listD.insertAtEnd(1);
    listD.insertAtEnd(5);

    cout << "List C: ";
    listC.print();

    cout << "List D: ";
    listD.print();

    SinglyList<int>::Node* result =
        solver.getIntersectionNode(listC.getHead(), listD.getHead());

    if (result != nullptr) {
        cout << "Intersection at node with value: " << result->val << endl;
    }
    else {
        cout << "No intersection found." << endl;
    }
    // Expected: No intersection found.

    return 0;
}
