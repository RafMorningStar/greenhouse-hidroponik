#include <iostream>
#include <string>
#include "bst.h"

using namespace std;

void createTree(adrNodeBST &root){
	// I.S. Terdefinisi variabel root yang belum diinisialisasi atau tidak menunjuk ke node.
	// F.S. root bernilai nullptr dan pohon kosong.
	root = nullptr;
}
adrNodeBST createNode(int estimasiPanen, string kodeBatch){
	// I.S. Terdefinisi tanggal estimasiPanen dalam format YYYYMMDD dan string kodeBatch.
	// F.S. Mengembalikan alamat node baru yang berisi estimasiPanen dan kodeBatch, dengan left dan right bernilai nullptr.
	adrNodeBST p = new NodeBST;
	p->estimasiPanen = estimasiPanen;
	p->kodeBatch = kodeBatch;
	p->left = nullptr;
	p->right = nullptr;
	return p;
}
bool insertNode(adrNodeBST &root, adrNodeBST p){
	// I.S. Terdefinisi BST root yang mungkin kosong dan node p yang valid serta belum terhubung ke pohon.
	// F.S. p disisipkan dan fungsi mengembalikan true, atau false jika pasangan tanggal dan kode sudah ada. Jika ditolak, p tetap milik pemanggil.
	if (root == nullptr) {
		root = p;
		return true;
	} else if (root->estimasiPanen > p->estimasiPanen) {
		return insertNode(root->left, p);
	} else if (root->estimasiPanen < p->estimasiPanen){
		return insertNode(root->right,p);
	} else {
		if (root->kodeBatch > p->kodeBatch){
			return insertNode(root->left, p);
		} else if (root->kodeBatch < p->kodeBatch){
			return insertNode(root->right, p);
		} else {
			return false;
		}
	}
}

adrNodeBST searchNode(adrNodeBST root, int estimasiPanen, string kodeBatch){
	// I.S. Terdefinisi BST root yang mungkin kosong, tanggal estimasiPanen, dan string kodeBatch.
	// F.S. Mengembalikan alamat node dengan pasangan tanggal dan kode yang ditentukan, atau nullptr jika tidak ditemukan.
	if (root == nullptr) {
		return nullptr;
	} else if (root->estimasiPanen > estimasiPanen) {
		return searchNode(root->left, estimasiPanen, kodeBatch);
	} else if (root->estimasiPanen < estimasiPanen){
		return searchNode(root->right, estimasiPanen, kodeBatch);
	} else {
		if (root->kodeBatch > kodeBatch){
			return searchNode(root->left, estimasiPanen, kodeBatch);
		} else if (root->kodeBatch < kodeBatch){
			return searchNode(root->right, estimasiPanen, kodeBatch);
		} else {
			return root;
		}
	}
}

bool deleteNode(adrNodeBST &root, int estimasiPanen, string kodeBatch){
	// I.S. Terdefinisi BST root yang mungkin kosong, tanggal estimasiPanen, dan string kodeBatch.
	// F.S. Pasangan tanggal dan kode yang ditentukan dihapus dan fungsi mengembalikan true, atau false tanpa perubahan jika tidak ditemukan.
	if (root == nullptr) {
		return false;
	} else if (root->estimasiPanen > estimasiPanen) {
		return deleteNode(root->left, estimasiPanen, kodeBatch);
	} else if (root->estimasiPanen < estimasiPanen){
		return deleteNode(root->right, estimasiPanen, kodeBatch);
	} else {
		if (root->kodeBatch > kodeBatch){
			return deleteNode(root->left, estimasiPanen, kodeBatch);
		} else if (root->kodeBatch < kodeBatch){
			return deleteNode(root->right, estimasiPanen, kodeBatch);
		} else {
			if (root->left == nullptr && root-> right == nullptr){
				delete(root);
				root = nullptr;
				return true;
			} else if (root->left == nullptr){
				adrNodeBST temp = root;
				root = root->right;
				delete(temp);
				return true;
			} else if (root->right == nullptr){
				adrNodeBST temp = root;
				root = root->left;
				delete(temp);
				return true;
			} else {
				adrNodeBST p;
				p = getMinNode(root->right);
				root->estimasiPanen = p->estimasiPanen;
				root->kodeBatch = p->kodeBatch;
				return deleteNode(root->right, p->estimasiPanen, p->kodeBatch);
			}
		}
	}
}

void traversalInOrder(adrNodeBST root){
	// I.S. Terdefinisi BST root yang mungkin kosong.
	// F.S. Menampilkan tanggal estimasi dan kode batch dengan urutan kiri, node, kanan. Pohon kosong tidak menghasilkan keluaran.
	if (root != nullptr){
		traversalInOrder(root->left);
		cout << root->estimasiPanen << " | " << root->kodeBatch << endl;
		traversalInOrder(root->right);
	}
}

void traversalPreOrder(adrNodeBST root){
	// I.S. Terdefinisi BST root yang mungkin kosong.
	// F.S. Menampilkan tanggal estimasi dan kode batch dengan urutan node, kiri, kanan. Pohon kosong tidak menghasilkan keluaran.
	if (root != nullptr){
		cout << root->estimasiPanen << " | " << root->kodeBatch << endl;
		traversalPreOrder(root->left);
		traversalPreOrder(root->right);
	}
}


void traversalPostOrder(adrNodeBST root){
	// I.S. Terdefinisi BST root yang mungkin kosong.
	// F.S. Menampilkan tanggal estimasi dan kode batch dengan urutan kiri, kanan, node. Pohon kosong tidak menghasilkan keluaran.
	if (root != nullptr){
		traversalPostOrder(root->left);
		traversalPostOrder(root->right);
		cout << root->estimasiPanen << " | " << root->kodeBatch << endl;
	}
}

adrNodeBST getMinNode(adrNodeBST root){
	// I.S. Terdefinisi BST root yang mungkin kosong.
	// F.S. Mengembalikan alamat node dengan pasangan tanggal dan kode terkecil, atau nullptr jika pohon kosong.
	if (root == nullptr) {
		return nullptr;
	} else if (root->left == nullptr){
		return root;
	} else {
		return getMinNode(root->left);
	}
}
adrNodeBST getMaxNode(adrNodeBST root){
	// I.S. Terdefinisi BST root yang mungkin kosong.
	// F.S. Mengembalikan alamat node dengan pasangan tanggal dan kode terbesar, atau nullptr jika pohon kosong.
	if (root == nullptr) {
		return nullptr;
	}else if (root->right == nullptr){
		return root;
	} else {
		return getMaxNode(root->right);
	}
}

int height(adrNodeBST root){
	// I.S. Terdefinisi BST root yang mungkin kosong.
	// F.S. Mengembalikan tinggi pohon dalam jumlah sisi dari root ke leaf terjauh, atau 0 jika pohon kosong.
	int heightleft = 0;
	int heightright = 0;
	if ((root == nullptr) || (root->left == nullptr && root->right == nullptr)){
		return 0;
	} else {
		heightleft = height(root->left);
		heightright = height(root->right);
		if (heightleft < heightright) {
			return heightright + 1;
		} else {
			return heightleft + 1;
		}
	}
}
int countNodes(adrNodeBST root){
	// I.S. Terdefinisi BST root yang mungkin kosong.
	// F.S. Mengembalikan jumlah node di pohon, atau 0 jika pohon kosong.
	if (root == nullptr){
		return 0;
	} else {
		return 1 + countNodes(root->left) + countNodes(root->right);
	}
}

void clearTree(adrNodeBST &root){
	// I.S. Terdefinisi BST root yang mungkin kosong.
	// F.S. Seluruh node di pohon dibebaskan dan root bernilai nullptr.
	while (root != nullptr) {
		deleteNode(root, root->estimasiPanen, root->kodeBatch);
	}
}
