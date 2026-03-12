#include "ModuleD_AVLTree.h"
#include <iostream>
using namespace std;

AVLNode::AVLNode(Aircraft d) : data(d), left(nullptr), right(nullptr), height(1) {}

AVLTree::AVLTree() : root(nullptr) {}

AVLTree::~AVLTree() {
    destroyTree(root);
}

int AVLTree::getHeight(AVLNode* node) {
    if (node == nullptr) 
        return 0;
    return node->height;
}

int AVLTree::getBalance(AVLNode* node) {
    if (node == nullptr) 
        return 0;
    return getHeight(node->left) - getHeight(node->right);
}

int AVLTree::max(int a, int b) {
    return (a > b) ? a : b;
}

AVLNode* AVLTree::rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

AVLNode* AVLTree::rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

AVLNode* AVLTree::insert(AVLNode* node, Aircraft aircraft) {
    if (node == nullptr) {
        return new AVLNode(aircraft);
    }

    if (aircraft.timestamp < node->data.timestamp) {
        node->left = insert(node->left, aircraft);
    }
    else if (aircraft.timestamp > node->data.timestamp) {
        node->right = insert(node->right, aircraft);
    }
    else {
        return node;
    }

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && aircraft.timestamp < node->left->data.timestamp) {
        return rotateRight(node);
    }

    if (balance < -1 && aircraft.timestamp > node->right->data.timestamp) {
        return rotateLeft(node);
    }

    if (balance > 1 && aircraft.timestamp > node->left->data.timestamp) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && aircraft.timestamp < node->right->data.timestamp) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void AVLTree::inOrderTraversal(AVLNode* node) {
    if (node == nullptr) 
        return;

    inOrderTraversal(node->left);

    cout << "timestamp: " << node->data.timestamp << endl;
    cout << "flight id: " << node->data.flightID << endl;
    cout << "status: " << node->data.status << endl;
    cout << "origin: " << node->data.origin << endl;
    cout << "destination: " << node->data.destination << endl;
    cout << "------------------------" << endl;

    inOrderTraversal(node->right);
}

void AVLTree::destroyTree(AVLNode* node) {
    if (node) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

int AVLTree::countNodes(AVLNode* node) {
    if (node == nullptr) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

void AVLTree::collectNodes(AVLNode* node, Aircraft* arr, int& index) {
    if (node == nullptr) return;
    collectNodes(node->left, arr, index);
    arr[index++] = node->data;
    collectNodes(node->right, arr, index);
}

void AVLTree::insertFlight(Aircraft aircraft) {
    root = insert(root, aircraft);
    cout << "flight " << aircraft.flightID << " logged successfully." << endl;
}

void AVLTree::printLog() {
    if (root == nullptr) {
        cout << "no flight logs available." << endl;
        return;
    }

    cout << "=== flight log history (chronological) ===" << endl;
    inOrderTraversal(root);
}

bool AVLTree::isEmpty() {
    return root == nullptr;
}

int AVLTree::size() {
    return countNodes(root);
}

void AVLTree::getAllLogs(Aircraft* arr, int& size) {
    size = 0;
    collectNodes(root, arr, size);
}