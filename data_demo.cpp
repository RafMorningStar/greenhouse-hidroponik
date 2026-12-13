#include <iostream>
#include "data_demo.h"
#include "pengelolaan.h"

using namespace std;

void muatDataDemo(listGreenhouse &L, adrNodeBST &root, int jumlahCatatan){
	// I.S. Terdefinisi list L, BST root, dan jumlahCatatan panen selama program berjalan.
	// F.S. Data contoh dimuat jika semua data kosong, atau data semula tetap jika pemuatan gagal.
	if (!isEmptyGH(L) || root != nullptr || jumlahCatatan != 0) {
		cout << "Data demo hanya bisa dimuat saat data kosong." << endl;
		return;
	}

	DataGreenhouse gh1 = {"GH01", "Blok A Utara", 6};
	DataGreenhouse gh2 = {"GH02", "Blok B", 5};
	DataBatch b02 = {"B02", "Bayam", 20261112, 60, 2, 20261212};
	DataBatch b03 = {"B03", "Kangkung", 20261117, 40, 3, 20261212};
	DataBatch b04 = {"B04", "Kangkung", 20261118, 80, 2, 20261213};

	addGreenHouse(L, createElemenGH(gh1));
	addGreenHouse(L, createElemenGH(gh2));
	if (simpanBatch(L, root, gh1.kodeGH, b02) && simpanBatch(L, root, gh1.kodeGH, b03)
		&& simpanBatch(L, root, gh2.kodeGH, b04)) {
		cout << "Data demo dimuat. GH01 berisi B02 dan B03, GH02 berisi B04." << endl;
	} else {
		clearTree(root);
		clearListGH(L);
		cout << "Data demo gagal dimuat." << endl;
	}
}
