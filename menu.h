#ifndef MENU_H
#define MENU_H
#include "pengelolaan.h"

adrGreenHouse cariGreenhouse(listGreenhouse L);
void menuGreenhouse(listGreenhouse &L, adrNodeBST &root);
void menuBatch(listGreenhouse &L, adrNodeBST &root);
void menuJadwal(listGreenhouse L, adrNodeBST root);
void menuPanen(listGreenhouse &L, adrNodeBST &root, CatatanPanen riwayat[], int &jumlah, int kapasitas);
void menuBST(adrNodeBST root);

#endif
