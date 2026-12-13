#include <iostream>
#include <sstream>
#include <string>
#include "menu.h"
#include "tambah_batch.h"
#include "tampilan.h"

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

void menuJadwal(listGreenhouse L, adrNodeBST root){
	// I.S. Terdefinisi list L dan BST root yang mungkin kosong.
	// F.S. Menampilkan jadwal sebelum tanggal batas jika input tanggal valid.
	int batas;
	if (bacaTanggal("Tampilkan jadwal sebelum tanggal (YYYYMMDD): ", batas)) {
		tampilkanSiapPanen(L, root, batas);
	}
}

void prosesPanen(listGreenhouse &L, adrNodeBST &root, CatatanPanen riwayat[], int &jumlah, int kapasitas){
	// I.S. Terdefinisi L, root, array riwayat, jumlah catatan terisi dan kapasitas array.
	// F.S. Jika panen berhasil, batch dan jadwal dihapus dan satu catatan ditambahkan ke riwayat.
	string kodeBatch, teks;
	float hasilKg;
	cout << "Kode batch: ";
	if (!(cin >> kodeBatch)) {
		return;
	}
	cout << "Hasil panen (kg): ";
	if (!(cin >> teks)) {
		return;
	}
	istringstream input(teks);
	input >> hasilKg;
	if (input.fail() || !input.eof()) {
		cout << "Masukkan angka kg yang valid." << endl;
		return;
	}
	if (hasilKg == 0) {
		// Nilai bukan nol yang terlalu kecil untuk float tidak boleh dianggap panen 0 kg.
		if (teks.find_first_of("123456789") < teks.find_first_of("eE")) {
			cout << "Masukkan angka kg yang valid." << endl;
			return;
		}
		hasilKg = 0;
	}
	if (panenBatch(L, root, kodeBatch, hasilKg, riwayat, jumlah, kapasitas)) {
		cout << "Panen " << kodeBatch << " dicatat: " << hasilKg << " kg. Rak kembali tersedia." << endl;
	}
}

void tampilkanRiwayat(CatatanPanen riwayat[], int jumlah){
	// I.S. Terdefinisi array riwayat dengan jumlah catatan yang mungkin nol.
	// F.S. Menampilkan seluruh catatan sesuai urutan panen atau pesan jika kosong.
	if (jumlah == 0) {
		cout << "Belum ada catatan panen." << endl;
	} else {
		cout << "Batch | Greenhouse | Sayur | Hasil" << endl;
		for (int i = 0; i < jumlah; i++) {
			cout << riwayat[i].kodeBatch << " | " << riwayat[i].kodeGH << " | "
				<< riwayat[i].jenisSayur << " | " << riwayat[i].hasilKg << " kg" << endl;
		}
	}
}

void menuPanen(listGreenhouse &L, adrNodeBST &root, CatatanPanen riwayat[], int &jumlah, int kapasitas){
	// I.S. Terdefinisi L, root dan array riwayat yang mungkin kosong.
	// F.S. Panen yang berhasil tersimpan di riwayat dan jumlah bertambah untuk setiap catatan baru.
	int pilihan = -1;
	while (pilihan != 0 && cin) {
		cout << endl << "PROSES PANEN" << endl;
		cout << "1. Panen batch" << endl;
		cout << "2. Tampilkan riwayat panen" << endl;
		cout << "0. Kembali" << endl;
		pilihMenu(pilihan);
		if (pilihan == 1) {
			prosesPanen(L, root, riwayat, jumlah, kapasitas);
		} else if (pilihan == 2) {
			tampilkanRiwayat(riwayat, jumlah);
		} else if (pilihan != 0) {
			cout << "Pilihan tidak valid." << endl;
		}
	}
}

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
