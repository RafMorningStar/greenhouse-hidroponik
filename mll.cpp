#include <iostream>
#include <string>
#include "mll.h"

using namespace std;

void createListGH(listGreenhouse &L){
	// I.S. Terdefinisi list greenhouse L yang belum diinisialisasi atau sudah kosong.
	// F.S. L menjadi list kosong dengan first dan last bernilai nullptr.
	L.first = nullptr;
	L.last = nullptr;
}

bool isEmptyGH(listGreenhouse L){
	// I.S. Terdefinisi list greenhouse L yang mungkin kosong.
	// F.S. Mengembalikan true jika L kosong dan false jika tidak kosong.
	return L.first == nullptr && L.last == nullptr;
}

bool isEmptyBatch(adrGreenHouse p){
	// I.S. Terdefinisi pointer p yang menunjuk ke elemen greenhouse yang mungkin tidak memiliki batch.
	// F.S. Mengembalikan true jika list batch milik p kosong dan false jika tidak kosong.
	return p->firstBatch == nullptr && p->lastBatch == nullptr;
}

adrGreenHouse createElemenGH(DataGreenhouse info){
	// I.S. Terdefinisi data greenhouse info.
	// F.S. Mengembalikan alamat elemen greenhouse baru yang berisi info, belum terhubung ke list, dan tidak memiliki batch.
	adrGreenHouse p = new ElmGreenhouse;
	p->info = info;
	p->firstBatch = nullptr;
	p->lastBatch = nullptr;
	p->prev = nullptr;
	p->next = nullptr;
	return p;
}

adrBatch createElemenBatch(DataBatch info){
	// I.S. Terdefinisi data batch info.
	// F.S. Mengembalikan alamat elemen batch baru yang berisi info dan belum terhubung ke list.
	adrBatch p = new ElmBatch;
	p->info = info;
	p->next = nullptr;
	p->prev = nullptr;
	return p;
}

void addGreenHouse(listGreenhouse &L, adrGreenHouse p){
	// I.S. Terdefinisi list greenhouse L yang mungkin kosong dan elemen greenhouse p yang belum terhubung ke list.
	// F.S. Elemen p ditambahkan ke dalam L sebagai elemen pertama.
	if (isEmptyGH(L)) {
		L.first = p;
		L.last = p;
	} else {
		(L.first)->prev = p;
		p->next = L.first;
		L.first = p;
	}
}

void addBatch(adrGreenHouse p, adrBatch q){
	// I.S. Terdefinisi elemen greenhouse p yang mungkin tidak memiliki batch dan elemen batch q yang belum terhubung ke list.
	// F.S. Elemen q ditambahkan ke dalam list batch milik p sebagai elemen terakhir.
	if (isEmptyBatch(p)){
		p->firstBatch = q;
		p->lastBatch = q;
	} else {
		(p->lastBatch)->next = q;
		q->prev = p->lastBatch;
		p->lastBatch = q;
	}
}

adrGreenHouse searchGreenHouse(listGreenhouse L, string kodeGH){
	// I.S. Terdefinisi list greenhouse L yang mungkin kosong dan string kodeGH.
	// F.S. Mengembalikan alamat elemen greenhouse dengan kodeGH yang ditentukan apabila ada, atau nullptr jika tidak ada.
	adrGreenHouse p = L.first;
	while (p != nullptr && p->info.kodeGH != kodeGH){
		p = p->next;
	}
	return p;
}

void searchBatch(listGreenhouse L, adrBatch &hasilChild, adrGreenHouse &hasilParent, string kodeBatch){
	// I.S. Terdefinisi list greenhouse L yang mungkin kosong dan string kodeBatch.
	// F.S. hasilChild dan hasilParent berisi alamat batch yang dicari dan pemiliknya, atau keduanya nullptr jika tidak ditemukan.
	adrGreenHouse p;
	adrBatch q;
	hasilChild = nullptr;
	hasilParent = nullptr;
	if (isEmptyGH(L)){
		hasilChild = nullptr;
		hasilParent = nullptr;
	} else {
		p = L.first;
		while (p != nullptr && hasilChild == nullptr) {
			q = p->firstBatch;
			if (!isEmptyBatch(p)){
				while (q != nullptr && q->info.kodeBatch != kodeBatch) {
					q = q->next;
				}
				if (q != nullptr){
					hasilChild = q;
					hasilParent = p;
				}
			}
			p = p->next;
		}
	}
}

bool cekRelasi(adrGreenHouse p, string kodeBatch){
	// I.S. Terdefinisi elemen greenhouse p yang mungkin tidak memiliki batch dan string kodeBatch.
	// F.S. Mengembalikan true jika p memiliki batch dengan kodeBatch yang ditentukan dan false jika tidak.
	adrBatch q;
	bool hasil = false;
	if (isEmptyBatch(p)){
		return hasil;
	} else {
		q = p->firstBatch;
		while (q != nullptr && hasil == false){
			if (q->info.kodeBatch == kodeBatch){
				hasil = true;
			}
			q = q->next;
		}
	}
	return hasil;
}

int hitungBatch(adrGreenHouse p){
	// I.S. Terdefinisi elemen greenhouse p yang mungkin tidak memiliki batch.
	// F.S. Mengembalikan jumlah batch aktif milik p, atau 0 jika list batch kosong.
	adrBatch q;
	int hasil = 0;
	if (isEmptyBatch(p)) {
		return 0;
	} else {
		q = p->firstBatch;
		while (q != nullptr) {
			hasil += 1;
			q = q->next;
		}
	}
	return hasil;
}

int hitungGreenhousePemilik(listGreenhouse L, string kodeBatch){
	// I.S. Terdefinisi list greenhouse L yang mungkin kosong dan string kodeBatch.
	// F.S. Mengembalikan 1 jika batch dengan kodeBatch ditemukan di L, atau 0 jika tidak ada.
	adrBatch hasilChild;
	adrGreenHouse hasilParent;
	searchBatch(L, hasilChild, hasilParent, kodeBatch);
	if (hasilChild == nullptr){
		return 0;
	} else {
		return 1;
	}
}

void displayList(listGreenhouse L){
	// I.S. Terdefinisi list greenhouse L yang mungkin kosong.
	// F.S. Menampilkan setiap greenhouse beserta batch-nya, atau pesan jika L kosong.
	adrGreenHouse p;
	adrBatch q;
	cout << "Daftar greenhouse dan batch" << endl;
	if (isEmptyGH(L)){
		cout << endl << "Belum ada greenhouse." << endl;
	} else {
		p = L.first;
		while (p != nullptr) {
			cout << endl << "Greenhouse " << p->info.kodeGH << endl;
			cout << "Lokasi: " << p->info.lokasi << endl;
			cout << "Kapasitas rak: " << p->info.kapasitasRak << endl;
			q = p->firstBatch;
			if (!isEmptyBatch(p)){
				cout << "Batch:" << endl;
				while (q != nullptr) {
					cout << "  " << q->info.kodeBatch
						 << " | " << q->info.jenisSayur
						 << " | " << q->info.jumlahBibit << " bibit"
						 << " | " << q->info.rakTerpakai << " rak"
						 << " | Estimasi panen: " << q->info.estimasiPanen << endl;
					q = q->next;
				}
			} else {
				cout << "Batch: belum ada" << endl;
			}
			p = p->next;
		}
	}
}

void tampilkanBatchDanGreenhouse(listGreenhouse L){
	// I.S. Terdefinisi list greenhouse L yang mungkin kosong.
	// F.S. Menampilkan setiap batch beserta greenhouse pemiliknya, atau pesan jika tidak ada batch aktif.
	adrGreenHouse p = L.first;
	bool adaBatch = false;

	cout << "Daftar batch dan greenhouse pemilik" << endl << endl;
	while (p != nullptr) {
		adrBatch q = p->firstBatch;
		while (q != nullptr) {
			if (!adaBatch) {
				cout << "Kode batch | Jenis | Greenhouse | Lokasi" << endl;
				adaBatch = true;
			}
			cout << q->info.kodeBatch
				 << " | " << q->info.jenisSayur
				 << " | " << p->info.kodeGH
				 << " | " << p->info.lokasi << endl;
			q = q->next;
		}
		p = p->next;
	}
	if (!adaBatch) {
		cout << "Belum ada batch aktif." << endl;
	}
}

void deleteBatch(adrGreenHouse p, adrBatch q){
	// I.S. Jika p dan q bukan nullptr, elemen batch q merupakan anggota list batch milik p.
	// F.S. Elemen q dilepas dan dibebaskan tanpa mengubah BST. Jika p atau q bernilai nullptr, tidak ada perubahan.
	if (p != nullptr && q != nullptr) {
		if (q == p->firstBatch && q == p->lastBatch) {
			p->firstBatch = nullptr;
			p->lastBatch = nullptr;
		} else if (q == p->firstBatch) {
			p->firstBatch = q->next;
			(q->next)->prev = nullptr;
			q->next = nullptr;
		} else if (q == p->lastBatch) {
			p->lastBatch = q -> prev;
			(q->prev)->next = nullptr;
			q->prev = nullptr;
		} else {
			(q->next)->prev = q->prev;
			(q->prev)->next = q->next;
			q->next = nullptr;
			q->prev = nullptr;
		}
			delete(q);
	}
}

void deleteGreenHouse(listGreenhouse &L, adrGreenHouse &p){
// I.S. Terdefinisi list greenhouse L dan variabel p yang menunjuk ke anggota L, bukan field pointer list.
// F.S. Elemen p dilepas dari L dan dibebaskan beserta seluruh batch-nya. p menjadi nullptr dan BST tidak berubah.
	if (!isEmptyGH(L)) {
		if (p == L.first && p == L.last){
			L.first = nullptr;
			L.last = nullptr;
		} else if (p == L.first){
			L.first = p->next;
			(p->next)->prev = nullptr;
			p->next = nullptr;
		} else if (p == L.last){
			L.last = p->prev;
			(p->prev)->next = nullptr;
			p->prev = nullptr;
		} else {
			(p->next)->prev = p->prev;
			(p->prev)->next = p->next;
			p->next = nullptr;
			p->prev = nullptr;
		}
		while (p->firstBatch != nullptr) {
		    deleteBatch(p, p->firstBatch);
		}
		delete p;
		p = nullptr;
	}
}

void clearListGH(listGreenhouse &L){
// I.S. Terdefinisi list greenhouse L yang mungkin kosong.
// F.S. Seluruh elemen greenhouse dan batch dibebaskan, sehingga L menjadi kosong.
	adrGreenHouse p;
	while (L.first != nullptr) {
		p = L.first;
		deleteGreenHouse(L, p);
	}
}
