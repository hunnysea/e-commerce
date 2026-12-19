#include "bst_pelanggan.h"

void createBST(adrNode &root) {
    /* I.S. root sembarang
       F.S. root menjadi nullptr */
    root = nullptr;
}

adrNode alokasiNodeBST(string keyId, adrParent refParent) {
    /* I.S. keyId dan refParent terdefinisi
       F.S. mengembalikan pointer NodeBST baru */
    adrNode N = new NodeBST;
    N->keyId = normalizeUpper(trimSpasi(keyId));
    N->refParent = refParent;
    N->left = nullptr;
    N->right = nullptr;
    return N;
}

void dealokasiNodeBST(adrNode &N) {
    /* I.S. N terdefinisi
       F.S. memori N didealokasi dan N menjadi nullptr */
    delete N;
    N = nullptr;
}

bool insertBST(adrNode &root, string keyId, adrParent refParent) {
    /* I.S. root, keyId, refParent terdefinisi
       F.S. node tersisipkan bila keyId unik */
    string key = normalizeUpper(trimSpasi(keyId));
    if (key.empty() || refParent == nullptr) {
        return false;
    }
    if (root == nullptr) {
        root = alokasiNodeBST(key, refParent);
        return true;
    }
    if (key < root->keyId) {
        return insertBST(root->left, key, refParent);
    } else if (key > root->keyId) {
        return insertBST(root->right, key, refParent);
    }
    return false;
}

adrNode searchBST(adrNode root, string keyId) {
    /* I.S. root dan keyId terdefinisi
       F.S. mengembalikan node BST dengan keyId jika ada */
    string key = normalizeUpper(trimSpasi(keyId));
    adrNode hasil = nullptr;
    if (root != nullptr) {
        if (key == root->keyId) {
            hasil = root;
        } else if (key < root->keyId) {
            hasil = searchBST(root->left, key);
        } else {
            hasil = searchBST(root->right, key);
        }
    }
    return hasil;
}

adrNode findMinBST(adrNode root) {
    /* I.S. root terdefinisi
       F.S. mengembalikan node dengan keyId terkecil */
    adrNode curr = root;
    while (curr != nullptr && curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}

adrNode findMaxBST(adrNode root) {
    /* I.S. root terdefinisi
       F.S. mengembalikan node dengan keyId terbesar */
    adrNode curr = root;
    while (curr != nullptr && curr->right != nullptr) {
        curr = curr->right;
    }
    return curr;
}

void deleteBST(adrNode &root, string keyId, bool &berhasil) {
    /* I.S. root dan keyId terdefinisi
       F.S. menghapus node dengan keyId (daun, 1 anak, atau 2 anak) */
    string key = normalizeUpper(trimSpasi(keyId));
    berhasil = false;
    if (root != nullptr) {
        if (key < root->keyId) {
            deleteBST(root->left, key, berhasil);
        } else if (key > root->keyId) {
            deleteBST(root->right, key, berhasil);
        } else {
            berhasil = true;
            if (root->left == nullptr && root->right == nullptr) {
                dealokasiNodeBST(root);
            } else if (root->left == nullptr) {
                adrNode temp = root;
                root = root->right;
                dealokasiNodeBST(temp);
            } else if (root->right == nullptr) {
                adrNode temp = root;
                root = root->left;
                dealokasiNodeBST(temp);
            } else {
                adrNode succ = findMinBST(root->right);
                root->keyId = succ->keyId;
                root->refParent = succ->refParent;
                bool dummy = false;
                deleteBST(root->right, succ->keyId, dummy);
            }
        }
    }
}

void inOrderBST(adrNode root) {
    /* I.S. root terdefinisi
       F.S. menampilkan traversal InOrder BST */
    if (root != nullptr) {
        inOrderBST(root->left);
        cout << root->keyId << " (" << root->refParent->info.nama << ") ";
        inOrderBST(root->right);
    }
}

void preOrderBST(adrNode root) {
    /* I.S. root terdefinisi
       F.S. menampilkan traversal PreOrder BST */
    if (root != nullptr) {
        cout << root->keyId << " ";
        preOrderBST(root->left);
        preOrderBST(root->right);
    }
}

void postOrderBST(adrNode root) {
    /* I.S. root terdefinisi
       F.S. menampilkan traversal PostOrder BST */
    if (root != nullptr) {
        postOrderBST(root->left);
        postOrderBST(root->right);
        cout << root->keyId << " ";
    }
}

int heightBST(adrNode root) {
    /* I.S. root terdefinisi
       F.S. mengembalikan tinggi BST */
    if (root == nullptr) {
        return 0;
    }
    int kiri = heightBST(root->left);
    int kanan = heightBST(root->right);
    if (kiri > kanan) {
        return 1 + kiri;
    }
    return 1 + kanan;
}

int countNodeBST(adrNode root) {
    /* I.S. root terdefinisi
       F.S. mengembalikan jumlah node pada BST */
    if (root == nullptr) {
        return 0;
    }
    return 1 + countNodeBST(root->left) + countNodeBST(root->right);
}
