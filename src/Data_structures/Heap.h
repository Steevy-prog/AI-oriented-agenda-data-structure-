#ifndef HEAP_H
#define HEAP_H
#include <iostream>
#include <queue>
#include "Data_structureS.h"

using namespace std;

class Heap : public DataStructureS {

    struct node {
    int data;        // Priority of the event (this becomes the identity of the node)
    shared_ptr<event> ev;        // The event itself
    node* left;
    node* right;

    node(shared_ptr<event> ev) : ev(ev), data(ev->priority), left(nullptr), right(nullptr) {}
    };
private:
    vector<shared_ptr<event>> heapEvents;
    node* root = nullptr;

    // Swap event and priority between two nodes
    void swapNodeData(node* a, node* b) {
        swap(a->data, b->data);
        swap(a->ev, b->ev);
    }

    // Heapify down from a given node to maintain min-heap property
    void heapifyDown(node* root) {
        if (!root) return;

        node* smallest = root;

        if (root->left && root->left->data < smallest->data)
            smallest = root->left;
        if (root->right && root->right->data < smallest->data)
            smallest = root->right;

        if (smallest != root) {
            swapNodeData(root, smallest);
            heapifyDown(smallest);  // Recursively heapify the subtree
        }
    }

    // Find the last inserted node for removal (used in heap deletion)
    node* getLastNode(node*& parent) {
        queue<node*> q;
        q.push(root);
        node* last = nullptr;

        while (!q.empty()) {
            last = q.front();
            q.pop();
            if (last->left) {
                parent = last;
                q.push(last->left);
            }
            if (last->right) {
                parent = last;
                q.push(last->right);
            }
        }

        return last;
    }

public:
    // Add a new event to the heap
    void add(shared_ptr<event> ev) override {
        node* newNode = new node(ev);

        if (!root) {
            root = newNode;
            return;
        }

        queue<node*> q;
        q.push(root);

        // Perform level-order traversal to insert new node in complete tree form
        while (!q.empty()) {
            node* temp = q.front();
            q.pop();

            if (!temp->left) {
                temp->left = newNode;
                break;
            } else {
                q.push(temp->left);
            }

            if (!temp->right) {
                temp->right = newNode;
                break;
            } else {
                q.push(temp->right);
            }
        }

        // Restore heap property (min-heap) from root
        heapifyDown(root);
    }

    // Remove the root (highest priority) event from the heap
    void remove(shared_ptr<event> ev) override {
        if (!root) return;

        node* parent = nullptr;
        node* last = getLastNode(parent);

        if (!last) return;

        if (last == root) {
            delete root;
            root = nullptr;
            return;
        }

        // Swap the last node's data into root and remove the last node
        swapNodeData(root, last);

        if (parent->right == last)
            parent->right = nullptr;
        else
            parent->left = nullptr;

        delete last;

        // Re-heapify to maintain heap property
        heapifyDown(root);
    }
    vector<shared_ptr<event>> getFavEvents() override {
        return heapEvents;
    }
    vector<shared_ptr<event>> getAllEvents() override {
        return heapEvents;
    }
    // Display the binary heap as a tree structure
    void display() override {
        cout << "🗂️ Heap Tree View (by priority):" << endl;
        printTree(root);
    }

    // Helper to print the tree in structured format
    void printTree(node* root, string prefix = "", bool isLeft = true) {
        if (!root) return;

        cout << prefix;
        cout << (isLeft ? "|-- " : "|-- ");
        cout << root->data << " (" << root->ev->title << ")" << endl;

        string newPrefix = prefix + (isLeft ? "|   " : "    ");
        printTree(root->left, newPrefix, true);
        printTree(root->right, newPrefix, false);
    }

    // Search for an event by its title
    shared_ptr<event> search(shared_ptr<event> ev) override {
        queue<node*> q;
        q.push(root);

        while (!q.empty()) {
            node* temp = q.front();
            q.pop();

            if (temp->ev->title == ev->title) {
                cout << "✅ Found: " << temp->ev->title << " with priority " << temp->data << endl;
                return make_shared<event>(*(temp->ev));
            }

            if (temp->left) q.push(temp->left);
            if (temp->right) q.push(temp->right);
        }

        cout << "❌ Event not found.\n";
        return nullptr;
    }
    vector<shared_ptr<event>> getSortedByPriorityFromCopy(Heap* copy) {
    vector<shared_ptr<event>> sorted;

    while (copy->root != nullptr) {
        sorted.push_back(copy->root->ev);
        copy->remove(copy->root->ev);  // Remove root each time
    }

    return sorted;
}

};

#endif
