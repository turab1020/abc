/*
 * ============================================================================
 * Problem: Palindrome Linked List (LeetCode #234)
 * ============================================================================
 *
 * Given the head of a singly linked list, return true if it is a palindrome.
 * A palindrome reads the same forward and backward.
 *
 * Example 1:
 *   Input:  1 -> 2 -> 2 -> 1
 *   Output: true
 *
 * Example 2:
 *   Input:  1 -> 2
 *   Output: false
 *
 * Example 3:
 *   Input:  1 -> 2 -> 3 -> 2 -> 1
 *   Output: true
 *
 * ============================================================================
 * Approach: Find Middle + Reverse Second Half + Compare
 * ============================================================================
 *
 * Step 1: Find the end of the first half using slow/fast pointers.
 *         For 1->2->3->2->1 : slow stops at node 3 (middle).
 *         For 1->2->2->1    : slow stops at first 2 (end of first half).
 *
 * Step 2: Reverse the second half of the list.
 *         Second half of 1->2->3->2->1 is  2->1  which reversed is  1->2.
 *
 * Step 3: Compare first half and reversed second half node by node.
 *         First half:  1->2    Reversed second: 1->2   They match!
 *
 * Step 4: (Optional) Restore the list by reversing the second half back.
 *
 * Visualization (1->2->3->2->1):
 *   After finding middle:  first half = 1->2->3, second half start = 2->1
 *   After reversing 2nd:   reversed = 1->2
 *   Compare: 1==1 ✓, 2==2 ✓ → PALINDROME
 *
 * Visualization (1->2->3):
 *   Middle = node 2, second half = 3, reversed = 3
 *   Compare: 1 != 3 → NOT A PALINDROME
 *
 * Time:  O(n) - three passes (find middle, reverse, compare)
 * Space: O(1) - in-place reversal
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

    // Internal helper: reverse a chain starting from 'start' node
    // Returns the new head of the reversed chain
    Node* reverseChain(Node* start) {
        Node* prev = nullptr;
        Node* curr = start;
        Node* nextNode = nullptr;

        while (curr != nullptr) {
            nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }

        return prev;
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
    // Solution: Check if the list is a palindrome
    // ============================================================
    bool isPalindrome() {
        // Empty or single node is always a palindrome
        if (head == nullptr || head->next == nullptr) {
            return true;
        }

        // Step 1: Find end of first half using slow/fast pointers
        // We stop when fast->next or fast->next->next is null
        // so that slow ends at the last node of the first half
        Node* slow = head;
        Node* fast = head;

        while (fast->next != nullptr && fast->next->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        // slow is now at the last node of the first half

        // Step 2: Reverse the second half
        Node* secondHalfHead = slow->next;  // start of second half
        Node* reversedHead = reverseChain(secondHalfHead);
        slow->next = reversedHead;  // connect first half to reversed second half

        // Step 3: Compare both halves
        Node* p1 = head;          // walks forward through first half
        Node* p2 = reversedHead;  // walks through reversed second half
        bool result = true;

        while (p2 != nullptr) {
            if (p1->data != p2->data) {
                result = false;
                break;
            }
            p1 = p1->next;
            p2 = p2->next;
        }

        // Step 4: Restore original list (reverse second half back)
        slow->next = reverseChain(reversedHead);

        return result;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: Palindrome (even length)
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(2);
    list1.insertAtEnd(2);
    list1.insertAtEnd(1);

    cout << "List 1: ";
    list1.print();
    cout << "Is Palindrome: " << (list1.isPalindrome() ? "true" : "false") << endl;
    // Expected: true

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: Not a palindrome
    SinglyList<int> list2;
    list2.insertAtEnd(1);
    list2.insertAtEnd(2);

    cout << "List 2: ";
    list2.print();
    cout << "Is Palindrome: " << (list2.isPalindrome() ? "true" : "false") << endl;
    // Expected: false

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: Palindrome (odd length)
    SinglyList<int> list3;
    list3.insertAtEnd(1);
    list3.insertAtEnd(2);
    list3.insertAtEnd(3);
    list3.insertAtEnd(2);
    list3.insertAtEnd(1);

    cout << "List 3: ";
    list3.print();
    cout << "Is Palindrome: " << (list3.isPalindrome() ? "true" : "false") << endl;
    // Expected: true

    cout << "\n------------------------------------------\n" << endl;

    // Test 4: Single node
    SinglyList<int> list4;
    list4.insertAtEnd(1);

    cout << "List 4 (single): ";
    list4.print();
    cout << "Is Palindrome: " << (list4.isPalindrome() ? "true" : "false") << endl;
    // Expected: true

    return 0;
}
