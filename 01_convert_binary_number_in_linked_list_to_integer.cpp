/*
 * ============================================================================
 * Problem: Convert Binary Number in a Linked List to Integer (LeetCode #1290)
 * ============================================================================
 *
 * A number is stored in a singly linked list as binary digits.
 * The head holds the most significant bit (MSB).
 * Return the decimal integer value.
 *
 * Example 1:
 *   List:    1 -> 0 -> 1
 *   Binary:  "101"
 *   Output:  5
 *
 * Example 2:
 *   List:    1 -> 1 -> 1
 *   Binary:  "111"
 *   Output:  7
 *
 * ============================================================================
 * Approach: Bit Shift and OR
 * ============================================================================
 *
 * Traverse the list from head to tail.
 * At each node:
 *   result = (result << 1) | current_bit
 *
 * Left shifting multiplies by 2 (slides all existing bits left by one
 * position), making room for the new bit at the rightmost place.
 * OR then places that new bit.
 *
 * Visualization (list: 1 -> 0 -> 1):
 *   Start:   result = 0
 *   Node 1:  result = (0 << 1) | 1 = 1        (binary: "1")
 *   Node 0:  result = (1 << 1) | 0 = 2        (binary: "10")
 *   Node 1:  result = (2 << 1) | 1 = 5        (binary: "101")
 *   Answer:  5
 *
 * Time:  O(n) - one pass through the list
 * Space: O(1) - only one integer variable used
 * ============================================================================
 */

#include <iostream>
using namespace std;

// ============================================================
// Template Singly Linked List Class
// Used as the core data structure for this problem.
// ============================================================
template <class T>
class SinglyList {
private:

    // Inner node class - holds data and pointer to next node
    class Node {
    public:
        T data;
        Node* next;

        Node(const T& val) {
            data = val;
            next = nullptr;
        }
    };

    Node* head;  // Points to the first node

public:

    // Constructor: empty list
    SinglyList() {
        head = nullptr;
    }

    // Destructor: free all nodes
    ~SinglyList() {
        Node* temp;
        while (head != nullptr) {
            temp = head;
            head = head->next;
            delete temp;
        }
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    // Insert a new value at the tail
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

    // Print all values from head to tail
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
    // Solution: Convert Binary Linked List to Integer
    // ============================================================
    // Traverse each node; shift result left and OR in the current bit.
    // This builds the binary number digit by digit from MSB to LSB.
    int getDecimalValue() const {
        int result = 0;
        Node* curr = head;

        while (curr != nullptr) {
            // Shift existing bits one place left (make room for new bit)
            // OR the current node's bit into the rightmost position
            result = (result << 1) | curr->data;
            curr = curr->next;
        }

        return result;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    // Test 1: 1 -> 0 -> 1  =  binary 101  =  5
    SinglyList<int> list1;
    list1.insertAtEnd(1);
    list1.insertAtEnd(0);
    list1.insertAtEnd(1);

    cout << "List 1: ";
    list1.print();
    cout << "Decimal value: " << list1.getDecimalValue() << endl;
    // Expected output: 5

    cout << "\n------------------------------------------\n" << endl;

    // Test 2: 0  =  binary 0  =  0
    SinglyList<int> list2;
    list2.insertAtEnd(0);

    cout << "List 2: ";
    list2.print();
    cout << "Decimal value: " << list2.getDecimalValue() << endl;
    // Expected output: 0

    cout << "\n------------------------------------------\n" << endl;

    // Test 3: 1 -> 1 -> 1  =  binary 111  =  7
    SinglyList<int> list3;
    list3.insertAtEnd(1);
    list3.insertAtEnd(1);
    list3.insertAtEnd(1);

    cout << "List 3: ";
    list3.print();
    cout << "Decimal value: " << list3.getDecimalValue() << endl;
    // Expected output: 7

    return 0;
}
