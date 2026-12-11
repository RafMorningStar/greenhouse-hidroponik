#include <iostream>
#include "tampilan.h"

typedef struct RekapSayur *adrRekapSayur;
struct RekapSayur {
	string jenis, kunci;
	long long jumlahBibit;
	adrRekapSayur next;
};

static void telusuriJadwal(listGreenhouse L, adrNodeBST root, int batas, bool &adaJadwal){
	// I.S. Terdefinisi MLL L, subtree root, batas tanggal, dan status adaJadwal.
	// F.S. Menampilkan jadwal sebelum batas secara in-order dan menandai jika ada yang ditampilkan.

}

void tampilkanSiapPanen(listGreenhouse L, adrNodeBST root, int batas){
	// I.S. Terdefinisi MLL L, BST root, dan tanggal batas yang valid.
	// F.S. Menampilkan jadwal sebelum batas tanpa mengubah MLL atau BST.

}

static void tambahRekap(adrRekapSayur &daftar, string jenis, int jumlahBibit){
	// I.S. Terdefinisi daftar rekap yang mungkin kosong, nama jenis, dan jumlah bibit satu batch.
	// F.S. Menambahkan jumlah bibit ke jenis yang sama tanpa membedakan huruf besar A-Z.

}

static long long hitungBibitGreenhouse(adrGreenHouse p){
	// I.S. Terdefinisi greenhouse p yang mungkin tidak memiliki batch aktif.
	// F.S. Mengembalikan jumlah bibit dari semua batch aktif milik p.

}

static void hapusRekap(adrRekapSayur &daftar){
	// I.S. Terdefinisi daftar rekap yang mungkin kosong.
	// F.S. Semua node rekap dibebaskan dan daftar bernilai nullptr.

}

void tampilkanStatistikTanam(listGreenhouse L){
	// I.S. Terdefinisi MLL L yang mungkin tidak memiliki batch aktif.
	// F.S. Menampilkan semua greenhouse dan jenis sayur yang mencapai total bibit tertinggi masing-masing.

}
