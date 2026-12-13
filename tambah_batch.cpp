#include <iostream>
#include <string>
#include "tambah_batch.h"
#include "pengelolaan.h"

int umurPanen(string &jenisSayur){
	// I.S. Terdefinisi jenisSayur dari input pengguna.
	// F.S. Menyeragamkan nama jenis yang dikenal dan mengembalikan umur panennya, atau 0 untuk jenis lain.
	string teks = jenisSayur;
	int i = 0;
	while (i < (int)teks.length()) {
		if (teks[i] >= 'A' && teks[i] <= 'Z') {
			teks[i] = teks[i] - 'A' + 'a';
		}
		i = i + 1;
	}

	int umur = 0;
	if (teks == "bayam") {
		jenisSayur = "Bayam";
		umur = 30;
	} else if (teks == "kangkung") {
		jenisSayur = "Kangkung";
		umur = 25;
	} else if (teks == "pakcoy") {
		jenisSayur = "Pakcoy";
		umur = 35;
	}

	return umur;
}

bool tambahHari(int tanggal, int hari, int &hasil){
	// I.S. Terdefinisi tanggal dalam bentuk angka, jumlah hari dan variabel hasil.
	// F.S. Mengisi hasil jika tanggal dan hari valid, atau mengembalikan false jika input salah atau melewati tahun 9999.
	bool berhasil = false;

	if (hari >= 0 && tanggal >= 10101 && tanggal <= 99991231) {
		int tahun = tanggal / 10000;
		int bulan = (tanggal / 100) % 100;
		int tgl = tanggal % 100;

		bool kabisatAwal = ((tahun % 400 == 0) || ((tahun % 4 == 0) && (tahun % 100 != 0)));
		int maxHariAwal = 0;
		if (bulan == 1 || bulan == 3 || bulan == 5 || bulan == 7 || bulan == 8 || bulan == 10 || bulan == 12) {
			maxHariAwal = 31;
		} else if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
			maxHariAwal = 30;
		} else if (bulan == 2) {
			if (kabisatAwal) {
				maxHariAwal = 29;
			} else {
				maxHariAwal = 28;
			}
		}

		if (bulan >= 1 && bulan <= 12 && tgl >= 1 && tgl <= maxHariAwal) {
			int sisaHari = hari;
			bool lewatBatas = false;

			while (sisaHari > 0 && !lewatBatas) {
				bool kabisat = ((tahun % 400 == 0) || ((tahun % 4 == 0) && (tahun % 100 != 0)));
				int maxHari = 0;
				if (bulan == 1 || bulan == 3 || bulan == 5 || bulan == 7 || bulan == 8 || bulan == 10 || bulan == 12) {
					maxHari = 31;
				} else if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
					maxHari = 30;
				} else if (bulan == 2) {
					if (kabisat) {
						maxHari = 29;
					} else {
						maxHari = 28;
					}
				}

				int sisaDiBulanIni = maxHari - tgl;
				if (sisaHari <= sisaDiBulanIni) {
					tgl = tgl + sisaHari;
					sisaHari = 0;
				} else {
					sisaHari = sisaHari - (sisaDiBulanIni + 1);
					tgl = 1;
					bulan = bulan + 1;
					if (bulan > 12) {
						bulan = 1;
						tahun = tahun + 1;
						if (tahun > 9999) {
							lewatBatas = true;
						}
					}
				}
			}

			if (!lewatBatas) {
				hasil = (tahun * 10000) + (bulan * 100) + tgl;
				berhasil = true;
			}
		}
	}

	return berhasil;
}

bool tanggalValid(string teks, int &tanggal){
	// I.S. Terdefinisi teks input dan variabel tanggal.
	// F.S. Mengisi tanggal jika teks berisi delapan digit tanggal kalender yang valid, atau mengembalikan false.
	int i = 0;
	int angka = 0;
	bool valid = teks.length() == 8;
	while (i < 8 && valid) {
		if (teks[i] >= '0' && teks[i] <= '9') {
			angka = angka * 10 + (teks[i] - '0');
		} else {
			valid = false;
		}
		i++;
	}
	return valid && tambahHari(angka, 0, tanggal);
}

void tambahBatchDenganKapasitas(listGreenhouse &L, adrNodeBST &root){
	// I.S. Terdefinisi MLL L dan BST root yang sinkron dan mungkin kosong.
	// F.S. Menyimpan batch dan jadwal valid atau menampilkan alasan penolakan tanpa mengubah data.
	string kodeGH;
	cout << "Masukkan kode greenhouse: ";
	cin >> kodeGH;

	adrGreenHouse gh = searchGreenHouse(L, kodeGH);
	if (gh == nullptr) {
		cout << "Greenhouse dengan kode '" << kodeGH << "' tidak ditemukan." << endl;
	} else {
		int sisaRak = hitungSisaRak(gh);
		cout << "Sisa rak tersedia: " << sisaRak << endl;

		DataBatch dataBaru;
		string strTanggalTanam;
		string strBibit;
		string strRak;

		cout << "Masukkan kode batch: ";
		cin >> dataBaru.kodeBatch;
		cout << "Masukkan jenis sayur: ";
		cin >> dataBaru.jenisSayur;
		cout << "Masukkan tanggal tanam (YYYYMMDD): ";
		cin >> strTanggalTanam;
		cout << "Masukkan jumlah bibit: ";
		cin >> strBibit;
		cout << "Masukkan jumlah rak yang dibutuhkan: ";
		cin >> strRak;

		bool bibitDigit = (strBibit.length() > 0);
		int idx = 0;
		while (idx < (int)strBibit.length()) {
			if (strBibit[idx] < '0' || strBibit[idx] > '9') {
				bibitDigit = false;
			}
			idx = idx + 1;
		}

		int batasInt = 2147483647;
		long long tempBibit = 0;
		bool bibitOverflow = false;
		idx = 0;
		while (idx < (int)strBibit.length() && bibitDigit) {
			int d = strBibit[idx] - '0';
			if (tempBibit > (batasInt - d) / 10) {
				bibitOverflow = true;
			} else {
				tempBibit = tempBibit * 10 + d;
			}
			idx = idx + 1;
		}

		bool rakDigit = (strRak.length() > 0);
		idx = 0;
		while (idx < (int)strRak.length()) {
			if (strRak[idx] < '0' || strRak[idx] > '9') {
				rakDigit = false;
			}
			idx = idx + 1;
		}

		long long tempRak = 0;
		bool rakOverflow = false;
		idx = 0;
		while (idx < (int)strRak.length() && rakDigit) {
			int d = strRak[idx] - '0';
			if (tempRak > (batasInt - d) / 10) {
				rakOverflow = true;
			} else {
				tempRak = tempRak * 10 + d;
			}
			idx = idx + 1;
		}

		if (!bibitDigit) {
			cout << "Jumlah bibit harus berupa angka bulat positif tanpa karakter tambahan." << endl;
		} else if (bibitOverflow || tempBibit <= 0) {
			cout << "Jumlah bibit tidak valid atau melebihi batas int." << endl;
		} else if (!rakDigit) {
			cout << "Jumlah rak yang dibutuhkan harus berupa angka bulat positif tanpa karakter tambahan." << endl;
		} else if (rakOverflow || tempRak <= 0) {
			cout << "Jumlah rak yang dibutuhkan tidak valid atau melebihi batas int." << endl;
		} else {
			dataBaru.jumlahBibit = (int)tempBibit;
			dataBaru.rakTerpakai = (int)tempRak;

			if (!tanggalValid(strTanggalTanam, dataBaru.tanggalTanam)) {
				cout << "Tanggal tanam tidak valid (gunakan format YYYYMMDD dengan tanggal kalender yang ada)." << endl;
			} else {
				int umur = umurPanen(dataBaru.jenisSayur);
				bool jadwalValid = false;

				if (umur > 0) {
					jadwalValid = tambahHari(dataBaru.tanggalTanam, umur, dataBaru.estimasiPanen);
					if (!jadwalValid) {
						cout << "Estimasi panen melewati tahun 9999." << endl;
					}
				} else {
					string strEstimasi;
					cout << "Masukkan tanggal estimasi panen manual (YYYYMMDD): ";
					cin >> strEstimasi;

					int estAngka;
					if (!tanggalValid(strEstimasi, estAngka)) {
						cout << "Tanggal estimasi panen manual tidak valid (gunakan format YYYYMMDD dengan tanggal kalender yang ada)." << endl;
					} else if (estAngka < dataBaru.tanggalTanam) {
						cout << "Tanggal estimasi panen tidak boleh mendahului tanggal tanam." << endl;
					} else {
						dataBaru.estimasiPanen = estAngka;
						jadwalValid = true;
					}
				}

				if (jadwalValid) {
					int sisaRakCek = hitungSisaRak(gh);
					if (dataBaru.rakTerpakai > sisaRakCek) {
						cout << "Jumlah rak yang dibutuhkan melebihi sisa rak tersedia (" << sisaRakCek << ")." << endl;
					} else {
						bool tersimpan = simpanBatch(L, root, kodeGH, dataBaru);
						if (tersimpan) {
							int sisaRakTerbaru = hitungSisaRak(gh);
							cout << "Batch berhasil ditambahkan." << endl;
							cout << "Kode Batch      : " << dataBaru.kodeBatch << endl;
							cout << "Estimasi Panen  : " << dataBaru.estimasiPanen << endl;
							cout << "Sisa Rak Terbaru: " << sisaRakTerbaru << endl;
						}
					}
				}
			}
		}
	}
}
