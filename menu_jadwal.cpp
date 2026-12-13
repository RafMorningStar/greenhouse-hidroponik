#include <iostream>
#include "menu.h"
#include "input.h"
#include "tampilan.h"

using namespace std;

void menuJadwal(listGreenhouse L, adrNodeBST root){
	// I.S. Terdefinisi list L dan BST root yang mungkin kosong.
	// F.S. Menampilkan jadwal sebelum tanggal batas jika input tanggal valid.
	int batas;
	if (bacaTanggal("Tampilkan jadwal sebelum tanggal (YYYYMMDD): ", batas)) {
		tampilkanSiapPanen(L, root, batas);
	}
}
