/*
 * ============================================================================
 * Problem: Linked List Random Node (LeetCode #382)
 * ============================================================================
 *
 * Given a singly linked list, implement a method getRandom() that returns
 * the value of a random node, where each node has an EQUAL probability of
 * being chosen.
 *
 * You may NOT use extra space proportional to the list length.
 * You also don't know the list length in advance.
 *
 * Example:
 *   List: 1 -> 2 -> 3
 *   Random calls may return: 1 (33%), 2 (33%), 3 (33%)
 *
 * ============================================================================
 * Approach: Reservoir Sampling (Algorithm R, k=1)
 * ============================================================================
 *
 * Reservoir Sampling solves: "pick k items from a stream of unknown length
 * with equal probability, using O(k) space."
 *
 * For k=1 (pick ONE element):
 *
 *   Walk the list. Keep a counter i (1-indexed).
 *   For each node, pick it with probability (1/i).
 *   This means: generate a random number in [0, i-1].
 *   If it is 0 (i.e., equals 0) → update the result to curr->data.
 *
 * Why does this give equal probability?
 *
 *   Node 1 (i=1): picked with prob 1/1 = 1. Then replaced by node 2 with
 *                 prob 1/2, and by node 3 with prob 1/3.
 *                 Final prob = 1 * (1 - 1/2) * (1 - 1/3)
 *                            = 1 * (1/2) * (2/3) = 1/3 ✓
 *
 *   Node 2 (i=2): picked with prob 1/2. Not replaced by node 3 (prob 2/3).
 *                 Final prob = (1/2) * (2/3) = 1/3 ✓
 *
 *   Node 3 (i=3): picked with prob 1/3. No further nodes.
 *                 Final prob = 1/3 ✓
 *
 * Each node gets equal probability 1/n regardless of n! No need to know n.
 *
 * Time:  O(n) per call to getRandom() — full list traversal
 * Space: O(1) — only one candidate stored at a time
 * ============================================================================
 */

#include <iostream>
#include <cstdlib>    // for rand(), srand()
#include <ctime>      // for time()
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
        srand(static_cast<unsigned int>(time(nullptr)));   // Seed RNG once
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
    // Solution: Reservoir sampling — return a random node's value
    // ============================================================
    T getRandom() const {
        T result = head->data;    // Default to first element
        Node* curr = head->next;
        int i = 2;                // Current position (1-indexed; head was i=1)

        while (curr != nullptr) {
            // Pick current node with probability 1/i
            int randomIndex = rand() % i;   // Random number in [0, i-1]

            if (randomIndex == 0) {
                // This node is chosen
                result = curr->data;
            }

            curr = curr->next;
            i++;
        }

        return result;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    SinglyList<int> list;
    list.insertAtEnd(1);
    list.insertAtEnd(2);
    list.insertAtEnd(3);

    cout << "List: ";
    list.print();
    cout << "Each node should appear roughly 1/3 of the time.\n" << endl;

    // Count how many times each value is returned over many trials
    int count[4] = {0, 0, 0, 0};   // index 1, 2, 3 (index 0 unused)
    int trials = 9000;

    for (int t = 0; t < trials; t++) {
        int val = list.getRandom();
        if (val >= 1 && val <= 3) {
            count[val]++;
        }
    }

    cout << "After " << trials << " getRandom() calls:" << endl;
    cout << "  Value 1 picked: " << count[1] << " times (~" << count[1] * 100 / trials << "%)" << endl;
    cout << "  Value 2 picked: " << count[2] << " times (~" << count[2] * 100 / trials << "%)" << endl;
    cout << "  Value 3 picked: " << count[3] << " times (~" << count[3] * 100 / trials << "%)" << endl;
    cout << "  (Expected ~33% each)" << endl;

    return 0;
}
