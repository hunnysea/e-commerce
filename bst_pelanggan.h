#ifndef BST_PELANGGAN_H
#define BST_PELANGGAN_H

#include <iostream>
#include <string>
#include "mll_ecommerce.h"

using namespace std;

typedef struct NodeBST *adrNode;

struct NodeBST {
    string keyId;
    adrParent refParent;
    adrNode left;
    adrNode right;
};

void createBST(adrNode &root);
adrNode alokasiNodeBST(string keyId, adrParent refParent);
void dealokasiNodeBST(adrNode &N);
bool insertBST(adrNode &root, string keyId, adrParent refParent);
adrNode searchBST(adrNode root, string keyId);
adrNode findMinBST(adrNode root);
adrNode findMaxBST(adrNode root);
void deleteBST(adrNode &root, string keyId, bool &berhasil);

void inOrderBST(adrNode root);
void preOrderBST(adrNode root);
void postOrderBST(adrNode root);

int heightBST(adrNode root);
int countNodeBST(adrNode root);

#endif
