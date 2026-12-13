#include <iostream>
#include "menu.h"
#include "input.h"
#include "tambah_batch.h"

using namespace std;

void cariBatch(listGreenhouse L, string kodeBatch){
	// I.S. Terdefinisi list L dan kodeBatch yang dicari.
	// F.S. Menampilkan data batch dan pemiliknya atau pesan jika tidak ditemukan.
	adrGreenHouse p;
	adrBatch q;
	searchBatch(L, q, p, kodeBatch);
	if (q == nullptr) {
		cout << "Batch " << kodeBatch << " tidak ditemukan." << endl;
	} else {
		cout << kodeBatch << " | " << q->info.jenisSayur << " | " << p->info.kodeGH << " (" << p->info.lokasi << ")" << endl;
		cout << "Tanggal tanam: " << q->info.tanggalTanam << " | Estimasi panen: " << q->info.estimasiPanen << endl;
		cout << "Jumlah bibit: " << q->info.jumlahBibit << " | Rak terpakai: " << q->info.rakTerpakai << endl;
	}
}

void kelolaBatch(listGreenhouse &L, adrNodeBST &root, int pilihan){
	// I.S. Terdefinisi L, root dan pilihan operasi yang memerlukan kode batch.
	// F.S. Menampilkan hasil pencarian, relasi atau jumlah pemilik, atau menghapus batch beserta jadwalnya.
	string kodeBatch;
	cout << "Kode batch: ";
	if (!(cin >> kodeBatch)) {
		return;
	}
	if (pilihan == 2) {
		cariBatch(L, kodeBatch);
	} else if (pilihan == 4) {
		if (hapusBatchAktif(L, root, kodeBatch)) {
			cout << "Batch " << kodeBatch << " dan jadwalnya dihapus tanpa mencatat panen." << endl;
		}
	} else if (pilihan == 5) {
		adrGreenHouse p = cariGreenhouse(L);
		if (p != nullptr) {
			if (cekRelasi(p, kodeBatch)) {
				cout << "Batch " << kodeBatch << " milik " << p->info.kodeGH << "." << endl;
			} else {
				cout << "Batch " << kodeBatch << " bukan milik " << p->info.kodeGH << "." << endl;
			}
		}
	} else if (pilihan == 6) {
		cout << "Jumlah greenhouse pemilik: " << hitungGreenhousePemilik(L, kodeBatch) << endl;
	}
}

void menuBatch(listGreenhouse &L, adrNodeBST &root){
	// I.S. Terdefinisi list L dan BST root yang sinkron dan mungkin kosong.
	// F.S. Batch dan jadwal tetap sinkron setelah operasi yang dipilih, tanpa mencatat panen.
	int pilihan = -1;
	while (pilihan != 0 && cin) {
		cout << endl << "KELOLA BATCH TANAM" << endl;
		cout << "1. Tambah batch" << endl;
		cout << "2. Cari batch" << endl;
		cout << "3. Tampilkan semua batch dan greenhouse pemilik" << endl;
		cout << "4. Hapus batch tanpa mencatat panen" << endl;
		cout << "5. Cek relasi batch dan greenhouse" << endl;
		cout << "6. Hitung greenhouse pemilik" << endl;
		cout << "0. Kembali" << endl;
		pilihMenu(pilihan);

		if (pilihan == 1) {
			tambahBatchDenganKapasitas(L, root);
		} else if (pilihan == 3) {
			tampilkanBatchDanGreenhouse(L);
		} else if (pilihan == 2 || pilihan == 4 || pilihan == 5 || pilihan == 6) {
			kelolaBatch(L, root, pilihan);
		} else if (pilihan != 0) {
			cout << "Pilihan tidak valid." << endl;
		}
	}
}
