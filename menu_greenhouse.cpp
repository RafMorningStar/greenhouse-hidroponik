#include <iostream>
#include "menu.h"
#include "input.h"

using namespace std;

void tambahGreenhouse(listGreenhouse &L){
	// I.S. Terdefinisi list greenhouse L yang mungkin kosong.
	// F.S. Greenhouse baru masuk ke awal L jika kode unik, lokasi terisi dan kapasitas positif.
	DataGreenhouse data;
	cout << "Kode greenhouse: ";
	if (!(cin >> data.kodeGH)) {
		return;
	}
	if (searchGreenHouse(L, data.kodeGH) != nullptr) {
		cout << "Kode greenhouse " << data.kodeGH << " sudah dipakai." << endl;
		return;
	}
	string sisa;
	getline(cin, sisa);
	cout << "Lokasi: ";
	if (!getline(cin, data.lokasi)) {
		return;
	}
	if (data.lokasi.find_first_not_of(" \t\r") == string::npos) {
		cout << "Lokasi tidak boleh kosong." << endl;
		return;
	}
	if (bacaAngka("Kapasitas rak: ", data.kapasitasRak)) {
		if (data.kapasitasRak <= 0) {
			cout << "Kapasitas rak harus lebih dari 0." << endl;
		} else {
			adrGreenHouse p = createElemenGH(data);
			addGreenHouse(L, p);
			cout << "Greenhouse " << data.kodeGH << " ditambahkan." << endl;
		}
	}
}

adrGreenHouse cariGreenhouse(listGreenhouse L){
	// I.S. Terdefinisi list greenhouse L yang mungkin kosong.
	// F.S. Mengembalikan alamat greenhouse sesuai kode yang dimasukkan, atau nullptr jika tidak ada.
	string kodeGH;
	cout << "Kode greenhouse: ";
	if (!(cin >> kodeGH)) {
		return nullptr;
	}
	adrGreenHouse p = searchGreenHouse(L, kodeGH);
	if (p == nullptr) {
		cout << "Greenhouse " << kodeGH << " tidak ditemukan." << endl;
	}
	return p;
}

void hapusGreenhouse(listGreenhouse &L, adrNodeBST &root){
	// I.S. Terdefinisi list L dan BST root yang sinkron.
	// F.S. Greenhouse berisi batch hanya dihapus bersama jadwalnya jika pengguna setuju.
	adrGreenHouse p = cariGreenhouse(L);
	if (p == nullptr) {
		return;
	}
	string kodeGH = p->info.kodeGH;
	if (!isEmptyBatch(p)) {
		string jawaban;
		cout << "Greenhouse " << kodeGH << " berisi " << hitungBatch(p) << " batch aktif." << endl;
		cout << "Semua batch dan jadwalnya ikut dihapus. Lanjutkan? (y/t): ";
		cin >> jawaban;
		if (jawaban != "y" && jawaban != "Y") {
			cout << "Penghapusan dibatalkan." << endl;
			return;
		}
	}
	if (hapusGreenhouseAktif(L, root, kodeGH)) {
		cout << "Greenhouse " << kodeGH << " dihapus." << endl;
	}
}

void menuGreenhouse(listGreenhouse &L, adrNodeBST &root){
	// I.S. Terdefinisi list L dan BST root yang mungkin kosong.
	// F.S. Data greenhouse dan jadwal terkait sesuai dengan operasi yang dipilih.
	int pilihan = -1;
	adrGreenHouse p;
	while (pilihan != 0 && cin) {
		cout << endl << "KELOLA GREENHOUSE" << endl;
		cout << "1. Tambah greenhouse" << endl;
		cout << "2. Cari greenhouse" << endl;
		cout << "3. Tampilkan semua greenhouse dan batch" << endl;
		cout << "4. Hapus greenhouse" << endl;
		cout << "5. Hitung batch aktif" << endl;
		cout << "0. Kembali" << endl;
		pilihMenu(pilihan);

		if (pilihan == 1) {
			tambahGreenhouse(L);
		} else if (pilihan == 2) {
			p = cariGreenhouse(L);
			if (p != nullptr) {
				cout << p->info.kodeGH << " | " << p->info.lokasi << " | " << hitungBatch(p)
					<< " batch aktif | Sisa rak: " << hitungSisaRak(p) << "/" << p->info.kapasitasRak << endl;
			}
		} else if (pilihan == 3) {
			displayList(L);
		} else if (pilihan == 4) {
			hapusGreenhouse(L, root);
		} else if (pilihan == 5) {
			p = cariGreenhouse(L);
			if (p != nullptr) {
				cout << "Jumlah batch aktif: " << hitungBatch(p) << endl;
			}
		} else if (pilihan != 0) {
			cout << "Pilihan tidak valid." << endl;
		}
	}
}
