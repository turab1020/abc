/*
 * ============================================================================
 * Problem: Design Browser History (LeetCode #1472)
 * ============================================================================
 *
 * Implement a BrowserHistory class that simulates a web browser's history:
 *
 *   BrowserHistory(homepage): Start on the homepage. History is cleared.
 *   visit(url):               Visit a new URL. All FORWARD history is cleared.
 *   back(steps):              Move back 'steps' in history. Return current URL.
 *                             Stop if beginning of history is reached.
 *   forward(steps):           Move forward 'steps' in history. Return current URL.
 *                             Stop if end of history is reached.
 *
 * Example:
 *   BrowserHistory(homepage="leetcode.com")
 *   visit("google.com")
 *   visit("facebook.com")
 *   visit("youtube.com")
 *   back(1)      → "facebook.com"
 *   back(1)      → "google.com"
 *   forward(1)   → "facebook.com"
 *   visit("linkedin.com")    (clears youtube.com forward history)
 *   forward(2)   → "linkedin.com"  (nothing after linkedin)
 *   back(2)      → "google.com"
 *   back(7)      → "leetcode.com"  (clamps to beginning)
 *
 * ============================================================================
 * Approach: Doubly Linked List with Current Pointer
 * ============================================================================
 *
 * Each visited page is a node in a doubly linked list:
 *   prev = go back one page, next = go forward one page
 *
 * Keep a `current` pointer that tracks where we are NOW.
 *
 * visit(url):
 *   Create new node. Link: current->next = newNode, newNode->prev = current.
 *   Set current = newNode.
 *   CUT forward history by nullifying newNode->next
 *   (Any nodes ahead of current are now orphaned and freed.)
 *
 * back(steps):
 *   Move current = current->prev, up to 'steps' times (stop at nullptr).
 *
 * forward(steps):
 *   Move current = current->next, up to 'steps' times (stop at nullptr).
 *
 * Memory management:
 *   When visit() is called and current is NOT the tail, we must delete all
 *   nodes ahead of current to avoid memory leaks.
 *
 * Time:  O(steps) per back/forward, O(n) for visit when trimming forward history
 * Space: O(n) where n is the number of pages visited
 * ============================================================================
 */

#include <iostream>
#include <string>
using namespace std;

// ============================================================
// Node for the browser history doubly linked list
// ============================================================
class PageNode {
public:
    string url;
    PageNode* prev;
    PageNode* next;

    PageNode(const string& u) {
        url  = u;
        prev = nullptr;
        next = nullptr;
    }
};

// ============================================================
// BrowserHistory class using doubly linked list
// ============================================================
class BrowserHistory {
private:
    PageNode* current;   // Pointer to the currently displayed page

    // Helper: delete all nodes ahead of current (forward history)
    void clearForward() {
        PageNode* ahead = current->next;
        while (ahead != nullptr) {
            PageNode* temp = ahead;
            ahead = ahead->next;
            delete temp;
        }
        current->next = nullptr;
    }

public:
    BrowserHistory(const string& homepage) {
        current = new PageNode(homepage);
    }

    ~BrowserHistory() {
        // Walk backward to the beginning, then forward deleting all
        while (current->prev != nullptr) {
            current = current->prev;
        }
        PageNode* temp;
        while (current != nullptr) {
            temp = current;
            current = current->next;
            delete temp;
        }
    }

    // ----------------------------------------------------------
    // Visit a new URL (clears all forward history)
    // ----------------------------------------------------------
    void visit(const string& url) {
        // Delete any forward nodes beyond current
        clearForward();

        // Create and link the new page
        PageNode* newPage = new PageNode(url);
        newPage->prev = current;
        current->next = newPage;

        // Move current to the new page
        current = newPage;
    }

    // ----------------------------------------------------------
    // Move back 'steps' pages; return the URL we land on
    // ----------------------------------------------------------
    string back(int steps) {
        int moved = 0;
        while (moved < steps && current->prev != nullptr) {
            current = current->prev;
            moved++;
        }
        return current->url;
    }

    // ----------------------------------------------------------
    // Move forward 'steps' pages; return the URL we land on
    // ----------------------------------------------------------
    string forward(int steps) {
        int moved = 0;
        while (moved < steps && current->next != nullptr) {
            current = current->next;
            moved++;
        }
        return current->url;
    }

    // ----------------------------------------------------------
    // Helper: Print the entire history
    // (goes back to start, prints all urls, marks current)
    // ----------------------------------------------------------
    void printHistory() const {
        PageNode* start = current;
        while (start->prev != nullptr) {
            start = start->prev;
        }

        PageNode* it = start;
        while (it != nullptr) {
            if (it == current) {
                cout << "[" << it->url << "]";
            } else {
                cout << it->url;
            }
            if (it->next != nullptr) {
                cout << " <-> ";
            }
            it = it->next;
        }
        cout << endl;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    BrowserHistory browser("leetcode.com");

    browser.visit("google.com");
    browser.visit("facebook.com");
    browser.visit("youtube.com");

    cout << "History after visiting 4 pages:" << endl;
    browser.printHistory();
    // leetcode.com <-> google.com <-> facebook.com <-> [youtube.com]

    cout << "\nback(1): " << browser.back(1) << endl;
    // Expected: "facebook.com"

    cout << "back(1): " << browser.back(1) << endl;
    // Expected: "google.com"

    cout << "forward(1): " << browser.forward(1) << endl;
    // Expected: "facebook.com"

    browser.visit("linkedin.com");
    cout << "\nAfter visit(linkedin.com) - forward history cleared:" << endl;
    browser.printHistory();
    // leetcode.com <-> google.com <-> facebook.com <-> [linkedin.com]

    cout << "\nforward(2): " << browser.forward(2) << endl;
    // Expected: "linkedin.com" (clamped, nothing ahead)

    cout << "back(2): " << browser.back(2) << endl;
    // Expected: "google.com"

    cout << "back(7): " << browser.back(7) << endl;
    // Expected: "leetcode.com" (clamped at beginning)

    return 0;
}
