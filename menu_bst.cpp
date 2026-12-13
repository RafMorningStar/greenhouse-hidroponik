#include <iostream>
#include "menu.h"
#include "input.h"

using namespace std;

void cariJadwal(adrNodeBST root){
	// I.S. Terdefinisi BST root yang mungkin kosong.
	// F.S. Menampilkan hasil pencarian pasangan tanggal estimasi dan kode batch.
	int tanggal;
	string kodeBatch;
	if (bacaTanggal("Estimasi panen (YYYYMMDD): ", tanggal)) {
		cout << "Kode batch: ";
		if (cin >> kodeBatch) {
			adrNodeBST p = searchNode(root, tanggal, kodeBatch);
			if (p == nullptr) {
				cout << "Jadwal tidak ditemukan." << endl;
			} else {
				cout << "Jadwal ditemukan: " << p->estimasiPanen << " | " << p->kodeBatch << endl;
			}
		}
	}
}

void menuBST(adrNodeBST root){
	// I.S. Terdefinisi BST root yang mungkin kosong.
	// F.S. Menampilkan hasil pencarian, traversal atau informasi BST tanpa mengubah root.
	int pilihan = -1;
	while (pilihan != 0 && cin) {
		cout << endl << "OPERASI DAN INFORMASI BST" << endl;
		cout << "1. Cari jadwal" << endl;
		cout << "2. In-order" << endl;
		cout << "3. Pre-order" << endl;
		cout << "4. Post-order" << endl;
		cout << "5. Minimum, maksimum, tinggi dan jumlah node" << endl;
		cout << "0. Kembali" << endl;
		pilihMenu(pilihan);

		if (pilihan < 0 || pilihan > 5) {
			cout << "Pilihan tidak valid." << endl;
		} else if (pilihan == 1) {
			cariJadwal(root);
		} else if (pilihan != 0 && root == nullptr) {
			cout << "BST kosong." << endl;
		} else if (pilihan == 2) {
			traversalInOrder(root);
		} else if (pilihan == 3) {
			traversalPreOrder(root);
		} else if (pilihan == 4) {
			traversalPostOrder(root);
		} else if (pilihan == 5) {
			adrNodeBST kecil = getMinNode(root);
			adrNodeBST besar = getMaxNode(root);
			cout << "Minimum: " << kecil->estimasiPanen << " | " << kecil->kodeBatch << endl;
			cout << "Maksimum: " << besar->estimasiPanen << " | " << besar->kodeBatch << endl;
			cout << "Tinggi: " << height(root) << " sisi | Jumlah node: " << countNodes(root) << endl;
		}
	}
}
