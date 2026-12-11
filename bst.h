#ifndef BST_H
#define BST_H
#include <string>

using namespace std;

typedef struct NodeBST *adrNodeBST;
struct NodeBST {
	int estimasiPanen; // YYYYMMDD
	string kodeBatch;
	adrNodeBST left, right;
};

void createTree(adrNodeBST &root);
adrNodeBST createNode(int estimasiPanen, string kodeBatch);
bool insertNode(adrNodeBST &root, adrNodeBST p);
adrNodeBST searchNode(adrNodeBST root, int estimasiPanen, string kodeBatch);
bool deleteNode(adrNodeBST &root, int estimasiPanen, string kodeBatch);
void traversalInOrder(adrNodeBST root);
void traversalPreOrder(adrNodeBST root);
void traversalPostOrder(adrNodeBST root);
adrNodeBST getMinNode(adrNodeBST root);
adrNodeBST getMaxNode(adrNodeBST root);
int height(adrNodeBST root);
int countNodes(adrNodeBST root);
void clearTree(adrNodeBST &root);

#endif
