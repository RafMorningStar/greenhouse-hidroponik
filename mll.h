#ifndef MLL_H
#define MLL_H
#include <string>

using namespace std;

typedef struct ElmBatch *adrBatch;
typedef struct ElmGreenhouse *adrGreenHouse;
struct DataGreenhouse {
	string kodeGH, lokasi;
	int kapasitasRak;
};

struct DataBatch {
	string kodeBatch, jenisSayur;
	int tanggalTanam, jumlahBibit, rakTerpakai;
	int estimasiPanen; // YYYYMMDD
};

struct ElmBatch {
	DataBatch info;
	adrBatch prev, next;
};

struct ElmGreenhouse {
	DataGreenhouse info;
	adrGreenHouse prev, next;
	adrBatch firstBatch, lastBatch;
};

struct listGreenhouse {
	adrGreenHouse first, last;
};

void createListGH(listGreenhouse &L);
bool isEmptyGH(listGreenhouse L);
bool isEmptyBatch(adrGreenHouse p);
adrGreenHouse createElemenGH(DataGreenhouse info);
adrBatch createElemenBatch(DataBatch info);
void addGreenHouse(listGreenhouse &L, adrGreenHouse p);
void addBatch(adrGreenHouse p, adrBatch q);
adrGreenHouse searchGreenHouse(listGreenhouse L, string kodeGH);
void searchBatch(listGreenhouse L, adrBatch &hasilChild, adrGreenHouse &hasilParent, string kodeBatch);
bool cekRelasi(adrGreenHouse p, string kodeBatch);
int hitungBatch(adrGreenHouse p);
int hitungGreenhousePemilik(listGreenhouse L, string kodeBatch);
void displayList(listGreenhouse L);
void tampilkanBatchDanGreenhouse(listGreenhouse L);
void deleteBatch(adrGreenHouse p, adrBatch q);
void deleteGreenHouse(listGreenhouse &L, adrGreenHouse &p);
void clearListGH(listGreenhouse &L);

#endif
