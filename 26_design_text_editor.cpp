/*
 * ============================================================================
 * Problem: Design Text Editor (LeetCode #2296)
 * ============================================================================
 *
 * Implement a text editor with a cursor. Support:
 *
 *   addText(text):       Insert 'text' at cursor position.
 *   deleteText(k):       Delete up to k characters to the LEFT of cursor.
 *                        Return the number of characters actually deleted.
 *   cursorLeft(k):       Move cursor k steps left. Return last min(10, pos) chars.
 *   cursorRight(k):      Move cursor k steps right. Return last min(10, pos) chars.
 *
 * The cursor is always BETWEEN two characters (or at start/end).
 *
 * Example:
 *   addText("leetcode") → cursor after 'e': "leetcode|"
 *   deleteText(4)        → "leet|", deleted 4 chars, returns 4
 *   addText("practice")  → "leetpractice|"
 *   cursorLeft(3)        → "leetpracti|ce", returns "leetpracti" (last 10 chars)
 *   deleteText(4)        → "leetpra|ce", returns 4
 *   cursorLeft(2)        → "leetp|race", returns "leetp" (last 5 chars... wait min(10,5)=5)
 *   cursorRight(6)       → "leetprac|tice"... (moves 6 right), returns "leetprac"
 *
 * ============================================================================
 * Approach: Doubly Linked List with Cursor Node
 * ============================================================================
 *
 * Store each character in a doubly linked list node.
 * The cursor is represented as a pointer to the node just to the LEFT of the
 * cursor position (or a dummy head if cursor is at the very start).
 *
 *   "leet|code"  → dummy <-> l <-> e <-> e <-> t <-> c <-> o <-> d <-> e
 *                   cursor points to 't' node (char to the left of |)
 *
 * addText(text):
 *   For each character: insert new node AFTER cursor, advance cursor.
 *
 * deleteText(k):
 *   Remove up to k nodes immediately to the LEFT of cursor (cursor->prev chain).
 *   Actually cursor itself is the left boundary; delete cursor moving left.
 *   Wait — let me re-clarify: cursor pointer points to the node JUST LEFT of gap.
 *   Deleting = removing cursor node and moving cursor = cursor->prev.
 *
 * cursorLeft(k):
 *   Move cursor left k times (stop at dummy head).
 *
 * cursorRight(k):
 *   Move cursor right k times (stop at tail).
 *
 * getText():
 *   Walk up to 10 chars to the LEFT of cursor, collect as string.
 *
 * Time:  O(k) per operation
 * Space: O(n) where n = total characters added
 * ============================================================================
 */

#include <iostream>
#include <string>
using namespace std;

// ============================================================
// Node for the text editor doubly linked list
// ============================================================
class CharNode {
public:
    char ch;
    CharNode* prev;
    CharNode* next;

    CharNode(char c) {
        ch   = c;
        prev = nullptr;
        next = nullptr;
    }
};

// ============================================================
// TextEditor class using doubly linked list
// ============================================================
class TextEditor {
private:
    CharNode* dummyHead;   // Sentinel node before all text
    CharNode* cursor;      // Node to the immediate LEFT of the cursor gap

    // Get up to 10 characters to the left of cursor
    string getLeft10() const {
        string result = "";
        CharNode* it = cursor;
        int count = 0;

        while (it != dummyHead && count < 10) {
            result = it->ch + result;    // Prepend character
            it = it->prev;
            count++;
        }

        return result;
    }

public:
    TextEditor() {
        dummyHead = new CharNode('\0');   // Sentinel: no real character
        cursor = dummyHead;               // Cursor starts at the very beginning
    }

    ~TextEditor() {
        CharNode* curr = dummyHead;
        while (curr != nullptr) {
            CharNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    // ----------------------------------------------------------
    // Insert 'text' at the current cursor position
    // ----------------------------------------------------------
    void addText(const string& text) {
        for (int i = 0; i < (int)text.size(); i++) {
            CharNode* newNode = new CharNode(text[i]);

            // Insert newNode between cursor and cursor->next
            newNode->prev = cursor;
            newNode->next = cursor->next;

            if (cursor->next != nullptr) {
                cursor->next->prev = newNode;
            }

            cursor->next = newNode;

            // Advance cursor to the newly inserted node
            cursor = newNode;
        }
    }

    // ----------------------------------------------------------
    // Delete up to k characters to the LEFT of cursor.
    // Returns the number of characters actually deleted.
    // ----------------------------------------------------------
    int deleteText(int k) {
        int deleted = 0;

        while (k > 0 && cursor != dummyHead) {
            CharNode* toDelete = cursor;

            // Move cursor one step left
            cursor = cursor->prev;

            // Unlink toDelete
            cursor->next = toDelete->next;
            if (toDelete->next != nullptr) {
                toDelete->next->prev = cursor;
            }

            delete toDelete;
            deleted++;
            k--;
        }

        return deleted;
    }

    // ----------------------------------------------------------
    // Move cursor k steps left. Return last min(10, pos) chars.
    // ----------------------------------------------------------
    string cursorLeft(int k) {
        while (k > 0 && cursor != dummyHead) {
            cursor = cursor->prev;
            k--;
        }
        return getLeft10();
    }

    // ----------------------------------------------------------
    // Move cursor k steps right. Return last min(10, pos) chars.
    // ----------------------------------------------------------
    string cursorRight(int k) {
        while (k > 0 && cursor->next != nullptr) {
            cursor = cursor->next;
            k--;
        }
        return getLeft10();
    }

    // ----------------------------------------------------------
    // Helper: Print the entire text with cursor marker '|'
    // ----------------------------------------------------------
    void printWithCursor() const {
        CharNode* it = dummyHead->next;
        while (it != nullptr && it != cursor->next) {
            cout << it->ch;
            it = it->next;
        }
        cout << "|";
        while (it != nullptr) {
            cout << it->ch;
            it = it->next;
        }
        cout << endl;
    }
};

// ============================================================
// Main
// ============================================================
int main() {
    TextEditor editor;

    editor.addText("leetcode");
    cout << "After addText(\"leetcode\"): ";
    editor.printWithCursor();
    // Expected: leetcode|

    int deleted = editor.deleteText(4);
    cout << "After deleteText(4) → " << deleted << " deleted: ";
    editor.printWithCursor();
    // Expected (cursor): leet|

    editor.addText("practice");
    cout << "After addText(\"practice\"): ";
    editor.printWithCursor();
    // Expected: leetpractice|

    string s1 = editor.cursorLeft(3);
    cout << "cursorLeft(3) → \"" << s1 << "\" : ";
    editor.printWithCursor();
    // Expected return: "leetpracti", cursor: leetpracti|ce

    int del2 = editor.deleteText(4);
    cout << "deleteText(4) → " << del2 << " deleted: ";
    editor.printWithCursor();
    // Expected: leetpra|ce

    string s2 = editor.cursorLeft(2);
    cout << "cursorLeft(2) → \"" << s2 << "\" : ";
    editor.printWithCursor();
    // Expected return: "leetp", cursor: leetp|race

    string s3 = editor.cursorRight(6);
    cout << "cursorRight(6) → \"" << s3 << "\" : ";
    editor.printWithCursor();
    // Expected return: "leetprac", cursor: leetprac|tice... 
    // (6 right from 'p' pos: p->r->a->c = only 4 chars to go to 'c')
    // Actually after "leetp|race": right 6 would go past 'r','a','c','e' = 4 only → "leetprac"

    return 0;
}
