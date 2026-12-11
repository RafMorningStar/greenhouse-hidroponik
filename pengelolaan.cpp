#include <iostream>
#include "pengelolaan.h"
#include "mll.h"
#include "bst.h"


int hitungSisaRak(adrGreenHouse p){
	// I.S. Terdefinisi elemen greenhouse p yang mungkin tidak memiliki batch.
	// F.S. Mengembalikan kapasitas rak p dikurangi jumlah rak yang dipakai semua batch aktif miliknya.
	int totalTerpakai = 0;
	adrBatch q;
	if (isEmptyBatch(p)) {
		return p->info.kapasitasRak;
	} else {
		q = p->firstBatch;
		while (q != nullptr){
			totalTerpakai += q->info.rakTerpakai;
			q = q->next;
		}
		return p->info.kapasitasRak - totalTerpakai;
	}
}

bool simpanBatch(listGreenhouse &L, adrNodeBST &root, string kodeGH, DataBatch data){
	// I.S. Terdefinisi MLL L dan BST root yang sinkron, kodeGH tujuan, serta data batch dengan estimasi panen yang sudah ditentukan.
	// F.S. Mengembalikan true jika batch dan jadwalnya masuk ke MLL dan BST, atau false tanpa mengubah keduanya jika penyimpanan ditolak.
	adrGreenHouse p = searchGreenHouse(L, kodeGH);
	adrGreenHouse tempGH;	
	adrBatch q;
	
	searchBatch(L, q, tempGH, data.kodeBatch);
	if (p == nullptr) {
		cout << "Greenhouse " << kodeGH << " tidak ditemukan.\n";
		return false;
	} else if (q != nullptr) {
		cout << "Kode batch " << data.kodeBatch << " sudah dipakai di greenhouse " << tempGH->info.kodeGH << ".\n";
		return false;
	} else if (data.jumlahBibit <= 0) {
		cout << "Jumlah bibit harus lebih dari 0.\n";
		return false;
	} else if (data.rakTerpakai <= 0) {
		cout << "Jumlah rak yang dibutuhkan harus lebih dari 0.\n";
		return false;
	} else if (hitungSisaRak(p) < data.rakTerpakai) {
		cout << "Rak di " << kodeGH << " tidak cukup: butuh " << data.rakTerpakai
		     << " rak, tersedia " << hitungSisaRak(p) << " rak.\n";
		return false;
	} else {
		adrNodeBST r = createNode(data.estimasiPanen, data.kodeBatch);
		q = createElemenBatch(data);

		if (insertNode(root, r)) {
			addBatch(p, q);
			return true;
		} else {

			delete(q);
			delete(r);
			cout << "Jadwal untuk batch " << data.kodeBatch << " pada " << data.estimasiPanen
			     << " sudah ada di BST. Batch tidak disimpan.\n";
			return false;
		}
	}
	
}

bool hapusBatchAktif(listGreenhouse &L, adrNodeBST &root, string kodeBatch){
	// I.S. Terdefinisi MLL L dan BST root yang sudah diinisialisasi serta kodeBatch yang akan dihapus.
	// F.S. Mengembalikan true jika batch dan jadwalnya dihapus tanpa mencatat panen, atau false tanpa perubahan jika salah satunya tidak ditemukan.
}

bool hapusGreenhouseAktif(listGreenhouse &L, adrNodeBST &root, string kodeGH){
	// I.S. Terdefinisi MLL L, BST root, dan kodeGH tujuan. Pengguna sudah menyetujui penghapusan jika greenhouse berisi batch.
	// F.S. Mengembalikan true jika greenhouse, batch miliknya, dan semua jadwal terkait dihapus, atau false tanpa perubahan jika greenhouse atau salah satu jadwalnya tidak ditemukan.
}

bool panenBatch(listGreenhouse &L, adrNodeBST &root, string kodeBatch,
		float hasilKg, CatatanPanen riwayatPanen[], int &jumlahCatatan, int kapasitasCatatan){
	// I.S. Terdefinisi MLL L, BST root, kodeBatch, hasilKg, serta array riwayatPanen berkapasitas kapasitasCatatan dengan jumlahCatatan entri terisi.
	// F.S. Mengembalikan true jika batch dan jadwalnya dihapus, catatan ditambahkan, dan jumlahCatatan bertambah satu; atau false tanpa perubahan jika panen ditolak.
}
