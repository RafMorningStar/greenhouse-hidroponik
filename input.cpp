#include <iostream>
#include <sstream>
#include "input.h"
#include "tambah_batch.h"

using namespace std;

bool bacaAngka(string pesan, int &angka){
	// I.S. Terdefinisi pesan dan variabel angka.
	// F.S. Mengisi angka jika input berupa satu bilangan bulat yang valid.
	string teks;
	cout << pesan;
	if (!(cin >> teks)) {
		return false;
	}
	istringstream input(teks);
	input >> angka;
	if (input.fail() || !input.eof()) {
		cout << "Masukkan bilangan bulat yang valid." << endl;
		return false;
	}
	return true;
}

void pilihMenu(int &pilihan){
	// I.S. Terdefinisi variabel pilihan pada menu yang sedang ditampilkan.
	// F.S. pilihan berisi nomor menu, atau 0 jika input berakhir.
	bool valid = bacaAngka("Pilih menu: ", pilihan);
	while (!valid && cin) {
		valid = bacaAngka("Pilih menu: ", pilihan);
	}
	if (!valid) {
		pilihan = 0;
	}
}

bool bacaTanggal(string pesan, int &tanggal){
	// I.S. Terdefinisi pesan dan variabel tanggal.
	// F.S. Mengisi tanggal jika input valid dan mengembalikan false jika gagal.
	string teks;
	cout << pesan;
	if (!(cin >> teks)) {
		return false;
	}
	if (!tanggalValid(teks, tanggal)) {
		cout << "Tanggal tidak valid. Gunakan tanggal kalender dalam format YYYYMMDD." << endl;
		return false;
	}
	return true;
}
