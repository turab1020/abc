/*
 * ============================================================================
 * Problem: Copy List with Random Pointer (LeetCode #138)
 * ============================================================================
 *
 * Construct a deep copy of a linked list where each node has two pointers:
 *   - next:   points to the next node in the list
 *   - random: points to ANY node in the list, or null
 *
 * Return the head of the copied list. The original list must be unmodified.
 *
 * Example:
 *   List: [7,null] -> [13,0] -> [11,4] -> [10,2] -> [1,0]
 *   (pair is [value, random_index])
 *
 * ============================================================================
 * Approach: Interleave Nodes (3-Pass, O(1) Space)
 * ============================================================================
 *
 * We solve this WITHOUT a hash map using the following 3 passes:
 *
 * PASS 1 - Interleave: Insert each copy right AFTER its original.
 *   Original: A -> B -> C -> null
 *   After:    A -> A' -> B -> B' -> C -> C' -> null
 *   (A' is the copy of A, etc.)
 *   This lets us find A'.random = A.random.next cheaply.
 *
 * PASS 2 - Fix random pointers:
 *   For each original node (curr):
 *       curr->next is curr's copy.
 *       curr->random is the original that curr points to randomly.
 *       curr->next->random = curr->random->next
 *       (The copy's random = the copy of the original's random.)
 *
 * PASS 3 - Separate:
 *   Detach the interleaved copies to form the new list.
 *   Restore original list's next pointers.
 *
 * Visualization (A -> B -> C):
 *
 *   Pass 1:  A -> A' -> B -> B' -> C -> C' -> null
 *
 *   Pass 2 (suppose A.random = C):
 *     A'.random = A.random.next = C.next = C'
 *
 *   Pass 3:
 *     A.next = B,  A'.next = B'
 *     B.next = C,  B'.next = C'
 *     Original: A -> B -> C
 *     Copy:     A'-> B'-> C'
 *
 * Time:  O(n) - three linear passes
 * Space: O(1) - no extra data structures (excluding output list)
 * ============================================================================
 */

#include <iostream>
using namespace std;

// ============================================================
// Special Node class for this problem (has a 'random' pointer)
// ============================================================
class RandomNode {
public:
    int data;
    RandomNode* next;
    RandomNode* random;

    RandomNode(int val) {
        data  = val;
        next  = nullptr;
        random = nullptr;
    }
};

// ============================================================
// Linked List with Random Pointer
// ============================================================
class RandomList {
private:
    RandomNode* head;

public:
    RandomList() {
        head = nullptr;
    }

    ~RandomList() {
        RandomNode* temp;
        while (head != nullptr) {
            temp = head;
            head = head->next;
            delete temp;
        }
    }

    RandomNode* getHead() const {
        return head;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    // Returns newly inserted node so caller can set random pointer
    RandomNode* insertAtEnd(int val) {
        RandomNode* temp = new RandomNode(val);

        if (isEmpty()) {
            head = temp;
            return temp;
        }

        RandomNode* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = temp;
        return temp;
    }

    void print() const {
        if (isEmpty()) {
            cout << "(empty)" << endl;
            return;
        }

        RandomNode* curr = head;
        while (curr != nullptr) {
            cout << "[" << curr->data << ", ";
            if (curr->random != nullptr) {
                cout << curr->random->data;
            } else {
                cout << "null";
            }
            cout << "]";
            if (curr->next != nullptr) {
                cout << " -> ";
            }
            curr = curr->next;
        }
        cout << endl;
    }

    // ============================================================
    // Solution: Deep copy using 3-pass interleave method
    // Returns the head of the copied list (not stored in 'this')
    // ============================================================
    RandomNode* copyRandomList() {
        if (head == nullptr) {
            return nullptr;
        }

        // --------------------------------------------------------
        // PASS 1: Insert copies right after each original node
        // A -> B -> C  becomes  A -> A' -> B -> B' -> C -> C'
        // --------------------------------------------------------
        RandomNode* curr = head;
        while (curr != nullptr) {
            RandomNode* copyNode = new RandomNode(curr->data);

            // Insert copy between curr and curr->next
            copyNode->next = curr->next;
            curr->next = copyNode;

            // Jump over the copy to continue with the NEXT original
            curr = copyNode->next;
        }

        // --------------------------------------------------------
        // PASS 2: Set random pointers for all copies
        // curr is each ORIGINAL node; curr->next is its copy
        // --------------------------------------------------------
        curr = head;
        while (curr != nullptr) {
            RandomNode* copyNode = curr->next;

            if (curr->random != nullptr) {
                // The copy's random = the copy of the original's random
                // The copy of curr->random is immediately after curr->random
                copyNode->random = curr->random->next;
            } else {
                copyNode->random = nullptr;
            }

            // Move to next original (skip over the copy)
            curr = copyNode->next;
        }

        // --------------------------------------------------------
        // PASS 3: Separate the two interleaved lists
        // --------------------------------------------------------
        RandomNode* copyHead = head->next;    // Head of the copy list
        RandomNode* copyTail = copyHead;      // Tail tracker for copy list

        curr = head;
        while (curr != nullptr) {
            RandomNode* copyNode = curr->next;
            RandomNode* nextOriginal = copyNode->next;

            // Restore original list's next pointer
            curr->next = nextOriginal;

            // Advance copy list's tail
            if (nextOriginal != nullptr) {
                copyNode->next = nextOriginal->next;
            } else {
                copyNode->next = nullptr;
            }

            curr = nextOriginal;
        }

        return copyHead;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Build list: [7,null] -> [13,0] -> [11,4] -> [10,2] -> [1,0]
    // random_index references:
    //   node[1] (13) -> node[0] (7)
    //   node[2] (11) -> node[4] (1)
    //   node[3] (10) -> node[2] (11)
    //   node[4] (1)  -> node[0] (7)

    RandomList original;
    RandomNode* n0 = original.insertAtEnd(7);
    RandomNode* n1 = original.insertAtEnd(13);
    RandomNode* n2 = original.insertAtEnd(11);
    RandomNode* n3 = original.insertAtEnd(10);
    RandomNode* n4 = original.insertAtEnd(1);

    // Set random pointers
    n0->random = nullptr;
    n1->random = n0;
    n2->random = n4;
    n3->random = n2;
    n4->random = n0;

    cout << "Original list:" << endl;
    original.print();

    // Deep copy
    RandomNode* copyHead = original.copyRandomList();

    // Print copy
    cout << "\nCopied list:" << endl;
    RandomNode* curr = copyHead;
    while (curr != nullptr) {
        cout << "[" << curr->data << ", ";
        if (curr->random != nullptr) {
            cout << curr->random->data;
        } else {
            cout << "null";
        }
        cout << "]";
        if (curr->next != nullptr) {
            cout << " -> ";
        }
        curr = curr->next;
    }
    cout << endl;

    cout << "\nOriginal after copy (should be unchanged):" << endl;
    original.print();

    // Verify addresses are different
    cout << "\nOriginal head address: " << original.getHead() << endl;
    cout << "Copy head address:     " << copyHead << endl;
    cout << "(Should be different)" << endl;

    // Clean up copy list
    RandomNode* temp;
    curr = copyHead;
    while (curr != nullptr) {
        temp = curr;
        curr = curr->next;
        delete temp;
    }

    return 0;
}
