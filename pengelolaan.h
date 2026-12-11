#ifndef PENGELOLAAN_H
#define PENGELOLAAN_H
#include <string>
#include "mll.h"
#include "bst.h"

using namespace std;

struct CatatanPanen {
	string kodeBatch, kodeGH, jenisSayur;
	float hasilKg;
};

int hitungSisaRak(adrGreenHouse p);
bool simpanBatch(listGreenhouse &L, adrNodeBST &root, string kodeGH, DataBatch data);
bool hapusBatchAktif(listGreenhouse &L, adrNodeBST &root, string kodeBatch);
bool hapusGreenhouseAktif(listGreenhouse &L, adrNodeBST &root, string kodeGH);
bool panenBatch(listGreenhouse &L, adrNodeBST &root, string kodeBatch, float hasilKg, CatatanPanen riwayatPanen[], int &jumlahCatatan, int kapasitasCatatan);

#endif
