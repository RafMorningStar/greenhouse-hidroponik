#ifndef TAMBAH_BATCH_H
#define TAMBAH_BATCH_H

#include <string>
#include "mll.h"
#include "bst.h"

using namespace std;

bool tanggalValid(string teks, int &tanggal);
void tambahBatchDenganKapasitas(listGreenhouse &L, adrNodeBST &root);

#endif
