#include <iostream>
#include "menu.h"
#include "tampilan.h"
#include "data_demo.h"

using namespace std;

int main(){
	// I.S. Data greenhouse, jadwal dan riwayat panen belum diinisialisasi.
	// F.S. Program selesai dan seluruh node MLL serta BST sudah dibebaskan.
	listGreenhouse L;
	adrNodeBST root;
	CatatanPanen riwayatPanen[100];
	int jumlahCatatan = 0;
	int pilihan = -1;

	createListGH(L);
	createTree(root);
	while (pilihan != 0 && cin) {
		cout << endl << "SISTEM GREENHOUSE HIDROPONIK" << endl;
		cout << "1. Kelola Greenhouse" << endl;
		cout << "2. Kelola Batch Tanam" << endl;
		cout << "3. Jadwal Panen" << endl;
		cout << "4. Proses Panen" << endl;
		cout << "5. Statistik Tanaman" << endl;
		cout << "6. Operasi dan Informasi BST" << endl;
		cout << "7. Muat Data Demo" << endl;
		cout << "0. Keluar" << endl;
		pilihMenu(pilihan);

		if (pilihan == 1) {
			menuGreenhouse(L, root);
		} else if (pilihan == 2) {
			menuBatch(L, root);
		} else if (pilihan == 3) {
			menuJadwal(L, root);
		} else if (pilihan == 4) {
			menuPanen(L, root, riwayatPanen, jumlahCatatan, 100);
		} else if (pilihan == 5) {
			tampilkanStatistikTanam(L);
		} else if (pilihan == 6) {
			menuBST(root);
		} else if (pilihan == 7) {
			muatDataDemo(L, root, jumlahCatatan);
		} else if (pilihan != 0) {
			cout << "Pilihan tidak valid." << endl;
		}
	}
	clearTree(root);
	clearListGH(L);
	cout << endl << "Sampai jumpa lagi! Semoga harimu menyenangkan." << endl;
	return 0;
}
