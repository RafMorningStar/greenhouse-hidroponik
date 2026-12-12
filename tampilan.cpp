#include <iostream>
#include "tampilan.h"

using namespace std;

typedef struct RekapSayur *adrRekapSayur;
struct RekapSayur {
    string jenis, kunci;
    long long jumlahBibit;
    adrRekapSayur next;
};

static string toLowerStr(string s) {
    // I.S. Terdefinisi string s yang mungkin kosong.
    // F.S. Mengembalikan salinan s dengan huruf A-Z diubah menjadi a-z dan karakter lain tetap.
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] - 'A' + 'a';
        }
    }
    return s;
}

static void telusuriJadwal(listGreenhouse L, adrNodeBST root, int batas, bool &adaJadwal) {
    // I.S. Terdefinisi MLL L, subtree root, batas tanggal, dan status adaJadwal.
    // F.S. Menampilkan jadwal sebelum batas secara in-order dan menandai jika ada yang ditampilkan.
    if (root == nullptr) {
        return;
    }

    telusuriJadwal(L, root->left, batas, adaJadwal);

    if (root->estimasiPanen < batas) {
        adrGreenHouse gh = nullptr;
        adrBatch batch = nullptr;
        searchBatch(L, batch, gh, root->kodeBatch);

        if (gh != nullptr && batch != nullptr) {
            cout << root->estimasiPanen << " | "
                 << root->kodeBatch << " | "
                 << batch->info.jenisSayur << " | "
                 << gh->info.kodeGH << endl;
            adaJadwal = true;
        }
        telusuriJadwal(L, root->right, batas, adaJadwal);
    }
}

void tampilkanSiapPanen(listGreenhouse L, adrNodeBST root, int batas) {
    // I.S. Terdefinisi MLL L, BST root, dan tanggal batas yang valid.
    // F.S. Menampilkan jadwal sebelum batas tanpa mengubah MLL atau BST.
    bool adaJadwal = false;
    telusuriJadwal(L, root, batas, adaJadwal);

    if (!adaJadwal) {
        cout << "Tidak ada jadwal panen sebelum tanggal " << batas << "." << endl;
    }
}

static void tambahRekap(adrRekapSayur &daftar, string jenis, int jumlahBibit) {
    // I.S. Terdefinisi daftar rekap yang mungkin kosong, nama jenis, dan jumlah bibit satu batch.
    // F.S. Menambahkan jumlah bibit ke jenis yang sama tanpa membedakan huruf besar A-Z.
    string kunciBaru = toLowerStr(jenis);
    adrRekapSayur curr = daftar;

    while (curr != nullptr && curr->kunci != kunciBaru) {
        curr = curr->next;
    }

    if (curr != nullptr) {
        curr->jumlahBibit += jumlahBibit;
    } else {
        adrRekapSayur baru = new RekapSayur;
        baru->jenis = jenis;
        baru->kunci = kunciBaru;
        baru->jumlahBibit = jumlahBibit;
        baru->next = daftar;
        daftar = baru;
    }
}

static long long hitungBibitGreenhouse(adrGreenHouse p) {
    // I.S. Terdefinisi greenhouse p yang mungkin tidak memiliki batch aktif.
    // F.S. Mengembalikan jumlah bibit dari semua batch aktif milik p.
    if (p == nullptr) {
        return 0;
    }

    long long total = 0;
    adrBatch b = p->firstBatch;

    while (b != nullptr) {
        total += b->info.jumlahBibit;
        b = b->next;
    }

    return total;
}

static void hapusRekap(adrRekapSayur &daftar) {
    // I.S. Terdefinisi daftar rekap yang mungkin kosong.
    // F.S. Semua node rekap dibebaskan dan daftar bernilai nullptr.
    while (daftar != nullptr) {
        adrRekapSayur temp = daftar;
        daftar = daftar->next;
        delete temp;
    }
    daftar = nullptr;
}

void tampilkanStatistikTanam(listGreenhouse L) {
    // I.S. Terdefinisi MLL L yang mungkin tidak memiliki batch aktif.
    // F.S. Menampilkan semua greenhouse dan jenis sayur yang mencapai total bibit tertinggi masing-masing.
    adrRekapSayur daftar = nullptr;
    long long maxBibitGH = -1;
    bool adaBatch = false;

    adrGreenHouse gh = L.first;
    while (gh != nullptr) {
        if (gh->firstBatch != nullptr) {
            adaBatch = true;
            long long totalGH = hitungBibitGreenhouse(gh);
            if (totalGH > maxBibitGH) {
                maxBibitGH = totalGH;
            }

            adrBatch b = gh->firstBatch;
            while (b != nullptr) {
                tambahRekap(daftar, b->info.jenisSayur, b->info.jumlahBibit);
                b = b->next;
            }
        }
        gh = gh->next;
    }

    if (!adaBatch) {
        cout << "Belum ada batch aktif untuk ditampilkan statistiknya." << endl;
        hapusRekap(daftar);
        return;
    }

    long long maxBibitSayur = -1;
    adrRekapSayur r = daftar;
    while (r != nullptr) {
        if (r->jumlahBibit > maxBibitSayur) {
            maxBibitSayur = r->jumlahBibit;
        }
        r = r->next;
    }

    cout << "Greenhouse dengan total bibit tertinggi (" << maxBibitGH << " bibit):" << endl;
    gh = L.first;
    while (gh != nullptr) {
        if (gh->firstBatch != nullptr && hitungBibitGreenhouse(gh) == maxBibitGH) {
            cout << "- " << gh->info.kodeGH << endl;
        }
        gh = gh->next;
    }

    cout << "Jenis sayur dengan total bibit tertinggi (" << maxBibitSayur << " bibit):" << endl;
    r = daftar;
    while (r != nullptr) {
        if (r->jumlahBibit == maxBibitSayur) {
            cout << "- " << r->jenis << endl;
        }
        r = r->next;
    }

    hapusRekap(daftar);
}
