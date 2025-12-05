#ifndef AVL_H
#define AVL_H
#include <iostream>
#include <memory>
#include "Data_structureS.h"
#include "Heap.h"

using namespace std;

class AVL : public DataStructureS {
    struct node {
        string key; // title used as key
        shared_ptr<event> ev;
        node* left;
        node* right;

        node(string key, shared_ptr<event> ev) : key(key), ev(ev), left(nullptr), right(nullptr) {}
    };

private:
    node* root = nullptr;
    Heap heap;

public:
    void add(shared_ptr<event> ev) override {
        root = insert(root, ev->keyword, ev);
    }

    void remove(shared_ptr<event> ev) override {
        root = removeNode(root, ev->keyword);
    }

    void display() override {
        printInOrder(root);
    }

    shared_ptr<event> search(shared_ptr<event> ev) override {
        node* found = research(root, ev->keyword);
        if (found) {
            cout << "✅ Found: " << found->ev->title << " (Priority: " << found->ev->priority << ")\n";
            return make_shared<event>(found->ev);
        }
        cout << "❌ No keyword of this type.\n";
        return nullptr;
    }

    node* insert(node* root, string key, shared_ptr<event> ev) {
        if (!root) return new node(key, ev);
        if (key < root->key)
            root->left = insert(root->left, key, ev);
        else if (key > root->key)
            root->right = insert(root->right, key, ev);
        else
            return root; // no duplicates

        return rotate(root);
    }

    node* removeNode(node* root, string key) {
        if (!root) return nullptr;

        if (key < root->key)
            root->left = removeNode(root->left, key);
        else if (key > root->key)
            root->right = removeNode(root->right, key);
        else {
            if (!root->left || !root->right) {
                node* temp = root->left ? root->left : root->right;
                delete root;
                return temp;
            }
            node* temp = minValueNode(root->right);
            root->key = temp->key;
            root->ev = temp->ev;
            root->right = removeNode(root->right, temp->key);
        }

        return rotate(root);
    }

    node* minValueNode(node* n) {
        node* current = n;
        while (current && current->left)
            current = current->left;
        return current;
    }

    node* research(node* root, string key) {
        if (!root) return nullptr;
        if (key == root->key) return root;
        if (key < root->key) return research(root->left, key);
        return research(root->right, key);
    }

    int findHeight(node* n) {
        if (!n) return 0;
        return 1 + max(findHeight(n->left), findHeight(n->right));
    }

    int balancefactor(node* n) {
        return findHeight(n->left) - findHeight(n->right);
    }

    node* rotateRight(node* y) {
        node* x = y->left;
        node* T2 = x->right;
        x->right = y;
        y->left = T2;
        return x;
    }

    node* rotateLeft(node* x) {
        node* y = x->right;
        node* T2 = y->left;
        y->left = x;
        x->right = T2;
        return y;
    }

    node* rotate(node* root) {
        int bf = balancefactor(root);
        if (bf > 1 && balancefactor(root->left) >= 0)
            return rotateRight(root);
        if (bf < -1 && balancefactor(root->right) <= 0)
            return rotateLeft(root);
        if (bf > 1 && balancefactor(root->left) < 0) {
            root->left = rotateLeft(root->left);
            return rotateRight(root);
        }
        if (bf < -1 && balancefactor(root->right) > 0) {
            root->right = rotateRight(root->right);
            return rotateLeft(root);
        }
        return root;
    }

    void printInOrder(node* root) {
        if (!root) return;
        printInOrder(root->left);
        cout << root->ev->title << " (Priority: " << root->ev->priority << ")\n";
        printInOrder(root->right);
    }

    vector<shared_ptr<event>> getFavEvents() override {
        vector<shared_ptr<event>> all;
        inOrderTraversal(root, all);
        return all;
    }
    vector<shared_ptr<event>> getAllEvents() override {
        vector<shared_ptr<event>> all;
        inOrderTraversal(root, all);
        return all;
    }

    void inOrderTraversal(node* node, vector<shared_ptr<event>>& all) {
        if (!node) return;
        inOrderTraversal(node->left, all);
        all.push_back(node->ev);
        inOrderTraversal(node->right, all);
    }
};

#endif
