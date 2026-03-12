#ifndef MODULE_D_AVLTREE_H
#define MODULE_D_AVLTREE_H

#include "Aircraft.h"

struct AVLNode {
    Aircraft data;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(Aircraft d);
};

class AVLTree {
private:
    AVLNode* root;

    int getHeight(AVLNode* node);
    int getBalance(AVLNode* node);
    int max(int a, int b);
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* insert(AVLNode* node, Aircraft aircraft);
    void inOrderTraversal(AVLNode* node);
    void destroyTree(AVLNode* node);
    int countNodes(AVLNode* node);
    void collectNodes(AVLNode* node, Aircraft* arr, int& index);

public:
    AVLTree();
    ~AVLTree();

    void insertFlight(Aircraft aircraft);
    void printLog();
    bool isEmpty();
    int size();
    void getAllLogs(Aircraft* arr, int& size);
};

#endif