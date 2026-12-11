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
	adrGreenHouse p;
	adrBatch q;	

	searchBatch(L, q, p, kodeBatch);
	if (q == nullptr) {
	    cout << "Batch " << kodeBatch << " tidak ditemukan." << endl;
	    return false;
	}
	
	if (!deleteNode(root, q->info.estimasiPanen, q->info.kodeBatch)) {
	    cout << "Jadwal panen untuk batch " << kodeBatch << " tidak ditemukan di BST. Batch tidak dihapus." << endl;
	    return false;
	}
	
	deleteBatch(p, q);
	return true;
	
}

bool hapusGreenhouseAktif(listGreenhouse &L, adrNodeBST &root, string kodeGH){
	// I.S. Terdefinisi MLL L, BST root, dan kodeGH tujuan. Pengguna sudah menyetujui penghapusan jika greenhouse berisi batch.
	// F.S. Mengembalikan true jika greenhouse, batch miliknya, dan semua jadwal terkait dihapus, atau false tanpa perubahan jika greenhouse atau salah satu jadwalnya tidak ditemukan.
	adrGreenHouse p;
	adrBatch q;	
	bool semuaAda = true;

	p = searchGreenHouse(L, kodeGH);
	if (p == nullptr){
		cout << "Greenhouse " << kodeGH << " tidak ditemukan." << endl;
		return false;
	}

	q = p->firstBatch;
	while (q != nullptr && semuaAda) {
	    if (searchNode(root, q->info.estimasiPanen, q->info.kodeBatch) == nullptr) {
	        cout << "Greenhouse " << kodeGH << " tidak dihapus: jadwal panen untuk batch "
	             << q->info.kodeBatch << " tidak ditemukan di BST." << endl;
	        semuaAda = false;
	    }
	    q = q->next;
	}
	
	if (!semuaAda) {
	    return false;
	}

	q = p->firstBatch;
	while (q != nullptr) {
	    deleteNode(root, q->info.estimasiPanen, q->info.kodeBatch);
	    q = q->next;
	}
	
	deleteGreenHouse(L, p);

	return true;
}

static bool lepasBatchDanJadwal(adrGreenHouse p, adrBatch q, adrNodeBST &root){
	// I.S. Terdefinisi batch q milik greenhouse p dan BST root yang sudah diinisialisasi.
	// F.S. Menghapus jadwal dan batch q, atau mengembalikan false tanpa perubahan jika jadwal tidak ditemukan.
	if (!deleteNode(root, q->info.estimasiPanen, q->info.kodeBatch)) {
		return false;
	}
	deleteBatch(p, q);
	return true;
}

bool panenBatch(listGreenhouse &L, adrNodeBST &root, string kodeBatch, float hasilKg, CatatanPanen riwayatPanen[], int &jumlahCatatan, int kapasitasCatatan){
	// I.S. Terdefinisi MLL L, BST root, kodeBatch, hasilKg, serta array riwayatPanen berkapasitas kapasitasCatatan dengan jumlahCatatan entri terisi.
	// F.S. Mengembalikan true jika batch dan jadwalnya dihapus, catatan ditambahkan, dan jumlahCatatan bertambah satu; atau false tanpa perubahan jika panen ditolak.
	adrBatch q;
	adrGreenHouse p;
	if (hasilKg < 0.0) {
		cout << "Hasil panen tidak boleh kurang dari 0 kg." << endl;
		return false;
	}
	if (riwayatPanen == nullptr || jumlahCatatan < 0 || jumlahCatatan >= kapasitasCatatan) {
		cout << "Riwayat panen tidak memiliki slot yang bisa dipakai." << endl;
		return false;
	}
	
	searchBatch(L, q, p, kodeBatch);
	if (q == nullptr) {
		cout << "Batch " << kodeBatch << " tidak ditemukan." << endl;
		return false;
	}
	CatatanPanen catatan{q->info.kodeBatch, p->info.kodeGH, q->info.jenisSayur, hasilKg};
	if (!lepasBatchDanJadwal(p, q, root)) {
		cout << "Jadwal panen untuk batch " << kodeBatch << " tidak ditemukan di BST. Panen tidak dicatat." << endl;
		return false;
	}
	riwayatPanen[jumlahCatatan] = catatan;
	jumlahCatatan += 1;

	return true;	
}
