/*
 * ============================================================================
 * Problem: Flattening a Linked List
 * ============================================================================
 *
 * You are given a linked list where every node has:
 *   - next:   points to the next node (horizontal list)
 *   - bottom: points to a vertical sub-list of values (sorted)
 *
 * All vertical lists are individually sorted in ascending order.
 * Flatten the list so all nodes are in a single sorted list using the
 * 'bottom' pointer.
 *
 * Example:
 *
 *   5 -> 10 -> 19 -> 28
 *   |     |     |     |
 *   7    20    22    35
 *   |          |     |
 *   8         50    40
 *   |               |
 *   30              45
 *
 *   Output: 5 -> 7 -> 8 -> 10 -> 19 -> 20 -> 22 -> 28 -> 30 -> 35 -> 40 -> 45 -> 50
 *
 * ============================================================================
 * Approach: Merge Sorted Lists Iteratively (left to right)
 * ============================================================================
 *
 * Since each vertical list is already sorted, we can use the same logic
 * as merging two sorted linked lists.
 *
 * Step-by-step:
 *   1. Start with the first column as the "result so far."
 *   2. Merge result with the second column (merge two sorted lists).
 *   3. Merge result with the third column.
 *   4. Continue until all columns are merged.
 *
 * This progressively builds a fully merged sorted flat list.
 *
 * Merge sub-function:
 *   Compare heads of the two lists. Take the smaller node.
 *   Continue until one list is empty. Attach the remaining.
 *   All connections use the 'bottom' pointer (not 'next').
 *
 * Time:  O(n * m) where n = number of columns, m = average column height
 * Space: O(1) - in-place relinking
 * ============================================================================
 */

#include <iostream>
using namespace std;

// ============================================================
// Special Node class for this problem (has bottom pointer)
// ============================================================
class ListNode {
public:
    int data;
    ListNode* next;
    ListNode* bottom;

    ListNode(int val) {
        data   = val;
        next   = nullptr;
        bottom = nullptr;
    }
};

// ============================================================
// Flattening Linked List class
// ============================================================
class FlatList {
private:
    ListNode* head;

    // -------------------------------------------------------
    // Private helper: Merge two sorted vertical lists.
    // Uses 'bottom' pointers for the result chain.
    // Returns the head of the merged list.
    // -------------------------------------------------------
    ListNode* mergeSortedLists(ListNode* a, ListNode* b) {
        if (a == nullptr) {
            return b;
        }
        if (b == nullptr) {
            return a;
        }

        ListNode* result = nullptr;

        if (a->data <= b->data) {
            result = a;
            result->bottom = mergeSortedLists(a->bottom, b);
        } else {
            result = b;
            result->bottom = mergeSortedLists(a, b->bottom);
        }

        return result;
    }

public:
    FlatList() {
        head = nullptr;
    }

    ListNode* getHead() const {
        return head;
    }

    // Add a new column to the right of the horizontal list.
    // 'values' is a sorted array for the vertical sub-list.
    void addColumn(int values[], int size) {
        if (size == 0) {
            return;
        }

        // Build the vertical chain for this column
        ListNode* colHead = new ListNode(values[0]);
        ListNode* curr = colHead;
        for (int i = 1; i < size; i++) {
            curr->bottom = new ListNode(values[i]);
            curr = curr->bottom;
        }

        // Attach as a new column at the end of the horizontal list
        if (head == nullptr) {
            head = colHead;
            return;
        }

        ListNode* hCurr = head;
        while (hCurr->next != nullptr) {
            hCurr = hCurr->next;
        }
        hCurr->next = colHead;
    }

    // Print the structure before flattening (horizontal with vertical sub-lists)
    void printStructure() const {
        ListNode* col = head;
        while (col != nullptr) {
            ListNode* row = col;
            cout << row->data;
            row = row->bottom;
            while (row != nullptr) {
                cout << " -> " << row->data;
                row = row->bottom;
            }
            cout << endl;
            col = col->next;
        }
    }

    // Print the flat list (follows 'bottom' pointers only)
    void printFlat() const {
        ListNode* curr = head;
        while (curr != nullptr) {
            cout << curr->data;
            if (curr->bottom != nullptr) {
                cout << " -> ";
            }
            curr = curr->bottom;
        }
        cout << endl;
    }

    // ============================================================
    // Solution: Flatten the linked list into a single sorted list
    // (using 'bottom' pointers)
    // ============================================================
    void flatten() {
        if (head == nullptr || head->next == nullptr) {
            return;
        }

        // Start from the first column; merge each subsequent column into it
        ListNode* result = head;
        ListNode* next = result->next;

        while (next != nullptr) {
            ListNode* upcoming = next->next;    // Save before merge overwrites next ptr
            result = mergeSortedLists(result, next);
            next = upcoming;
        }

        head = result;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    FlatList fl;

    // Column 1:  5, 7, 8, 30
    int col1[] = {5, 7, 8, 30};
    fl.addColumn(col1, 4);

    // Column 2:  10, 20
    int col2[] = {10, 20};
    fl.addColumn(col2, 2);

    // Column 3:  19, 22, 50
    int col3[] = {19, 22, 50};
    fl.addColumn(col3, 3);

    // Column 4:  28, 35, 40, 45
    int col4[] = {28, 35, 40, 45};
    fl.addColumn(col4, 4);

    cout << "Structure before flattening:" << endl;
    fl.printStructure();
    cout << endl;

    fl.flatten();

    cout << "After flattening:" << endl;
    fl.printFlat();
    // Expected: 5 -> 7 -> 8 -> 10 -> 19 -> 20 -> 22 -> 28 -> 30 -> 35 -> 40 -> 45 -> 50

    return 0;
}
