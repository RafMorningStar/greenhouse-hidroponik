#include <iostream>
#include <string>
#include "tambah_batch.h"
#include "pengelolaan.h"

static int umurPanen(string &jenisSayur){
	// I.S. Terdefinisi jenisSayur dari input pengguna.
	// F.S. Menyeragamkan nama jenis yang dikenal dan mengembalikan umur panennya, atau 0 untuk jenis lain.
	string teks = jenisSayur;
    int i = 0;
    while (i < (int)teks.length()) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') {
            teks[i] = teks[i] - 'A' + 'a';
        }
        i = i + 1;
    }

    int umur = 0;
    if (teks == "bayam") {
        jenisSayur = "Bayam";
        umur = 30;
    } else if (teks == "kangkung") {
        jenisSayur = "Kangkung";
        umur = 25;
    } else if (teks == "pakcoy") {
        jenisSayur = "Pakcoy";
        umur = 35;
    }

    return umur;
}

static bool tambahHari(int tanggal, int hari, int &hasil){
	// I.S. Terdefinisi tanggal kalender valid dan jumlah hari yang tidak negatif.
	// F.S. Mengisi hasil dengan tanggal setelah penambahan, atau false jika melewati tahun 9999.
	bool berhasil = false;

    if (hari >= 0 && tanggal >= 10101 && tanggal <= 99991231) {
        int tahun = tanggal / 10000;
        int bulan = (tanggal / 100) % 100;
        int tgl = tanggal % 100;

        bool kabisatAwal = ((tahun % 400 == 0) || ((tahun % 4 == 0) && (tahun % 100 != 0)));
        int maxHariAwal = 0;
        if (bulan == 1 || bulan == 3 || bulan == 5 || bulan == 7 || bulan == 8 || bulan == 10 || bulan == 12) {
            maxHariAwal = 31;
        } else if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
            maxHariAwal = 30;
        } else if (bulan == 2) {
            if (kabisatAwal) {
                maxHariAwal = 29;
            } else {
                maxHariAwal = 28;
            }
        }

        if (bulan >= 1 && bulan <= 12 && tgl >= 1 && tgl <= maxHariAwal) {
            int sisaHari = hari;
            bool lewatBatas = false;

            while (sisaHari > 0 && !lewatBatas) {
                bool kabisat = ((tahun % 400 == 0) || ((tahun % 4 == 0) && (tahun % 100 != 0)));
                int maxHari = 0;
                if (bulan == 1 || bulan == 3 || bulan == 5 || bulan == 7 || bulan == 8 || bulan == 10 || bulan == 12) {
                    maxHari = 31;
                } else if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
                    maxHari = 30;
                } else if (bulan == 2) {
                    if (kabisat) {
                        maxHari = 29;
                    } else {
                        maxHari = 28;
                    }
                }

                int sisaDiBulanIni = maxHari - tgl;
                if (sisaHari <= sisaDiBulanIni) {
                    tgl = tgl + sisaHari;
                    sisaHari = 0;
                } else {
                    sisaHari = sisaHari - (sisaDiBulanIni + 1);
                    tgl = 1;
                    bulan = bulan + 1;
                    if (bulan > 12) {
                        bulan = 1;
                        tahun = tahun + 1;
                        if (tahun > 9999) {
                            lewatBatas = true;
                        }
                    }
                }
            }

            if (!lewatBatas) {
                hasil = (tahun * 10000) + (bulan * 100) + tgl;
                berhasil = true;
            }
        }
    }

    return berhasil;
}

void tambahBatchDenganKapasitas(listGreenhouse &L, adrNodeBST &root){
	// I.S. Terdefinisi MLL L dan BST root yang sinkron dan mungkin kosong.
	// F.S. Menyimpan batch dan jadwal valid atau menampilkan alasan penolakan tanpa mengubah data.
	string kodeGH;
    cout << "Masukkan kode greenhouse: ";
    cin >> kodeGH;

    adrGreenHouse gh = searchGreenHouse(L, kodeGH);
    if (gh == nullptr) {
        cout << "Greenhouse dengan kode '" << kodeGH << "' tidak ditemukan." << endl;
    } else {
        int sisaRak = hitungSisaRak(gh);
        cout << "Sisa rak tersedia: " << sisaRak << endl;

        DataBatch dataBaru;
        string strTanggalTanam;
        string strBibit;
        string strRak;

        cout << "Masukkan kode batch: ";
        cin >> dataBaru.kodeBatch;
        cout << "Masukkan jenis sayur: ";
        cin >> dataBaru.jenisSayur;
        cout << "Masukkan tanggal tanam (YYYYMMDD): ";
        cin >> strTanggalTanam;
        cout << "Masukkan jumlah bibit: ";
        cin >> strBibit;
        cout << "Masukkan jumlah rak yang dibutuhkan: ";
        cin >> strRak;

        bool bibitDigit = (strBibit.length() > 0);
        int idx = 0;
        while (idx < (int)strBibit.length()) {
            if (strBibit[idx] < '0' || strBibit[idx] > '9') {
                bibitDigit = false;
            }
            idx = idx + 1;
        }

        const int MAX_INT_VAL = 2147483647;
        long long tempBibit = 0;
        bool bibitOverflow = false;
        idx = 0;
        while (idx < (int)strBibit.length() && bibitDigit) {
            int d = strBibit[idx] - '0';
            if (tempBibit > (MAX_INT_VAL - d) / 10) {
                bibitOverflow = true;
            } else {
                tempBibit = tempBibit * 10 + d;
            }
            idx = idx + 1;
        }

        bool rakDigit = (strRak.length() > 0);
        idx = 0;
        while (idx < (int)strRak.length()) {
            if (strRak[idx] < '0' || strRak[idx] > '9') {
                rakDigit = false;
            }
            idx = idx + 1;
        }

        long long tempRak = 0;
        bool rakOverflow = false;
        idx = 0;
        while (idx < (int)strRak.length() && rakDigit) {
            int d = strRak[idx] - '0';
            if (tempRak > (MAX_INT_VAL - d) / 10) {
                rakOverflow = true;
            } else {
                tempRak = tempRak * 10 + d;
            }
            idx = idx + 1;
        }

        if (!bibitDigit) {
            cout << "Jumlah bibit harus berupa angka bulat positif tanpa karakter tambahan." << endl;
        } else if (bibitOverflow || tempBibit <= 0) {
            cout << "Jumlah bibit tidak valid atau melebihi batas int." << endl;
        } else if (!rakDigit) {
            cout << "Jumlah rak yang dibutuhkan harus berupa angka bulat positif tanpa karakter tambahan." << endl;
        } else if (rakOverflow || tempRak <= 0) {
            cout << "Jumlah rak yang dibutuhkan tidak valid atau melebihi batas int." << endl;
        } else {
            dataBaru.jumlahBibit = (int)tempBibit;
            dataBaru.rakTerpakai = (int)tempRak;

            bool tglTanamDigit = ((int)strTanggalTanam.length() == 8);
            idx = 0;
            while (idx < (int)strTanggalTanam.length()) {
                if (strTanggalTanam[idx] < '0' || strTanggalTanam[idx] > '9') {
                    tglTanamDigit = false;
                }
                idx = idx + 1;
            }

            int tglTanamAngka = 0;
            bool tglTanamKalenderValid = false;
            if (tglTanamDigit) {
                tglTanamAngka = (strTanggalTanam[0] - '0') * 10000000
                              + (strTanggalTanam[1] - '0') * 1000000
                              + (strTanggalTanam[2] - '0') * 100000
                              + (strTanggalTanam[3] - '0') * 10000
                              + (strTanggalTanam[4] - '0') * 1000
                              + (strTanggalTanam[5] - '0') * 100
                              + (strTanggalTanam[6] - '0') * 10
                              + (strTanggalTanam[7] - '0');

                int thnT = tglTanamAngka / 10000;
                int blnT = (tglTanamAngka / 100) % 100;
                int hrT = tglTanamAngka % 100;
                bool kabT = ((thnT % 400 == 0) || ((thnT % 4 == 0) && (thnT % 100 != 0)));
                int maxHrT = 0;
                if (blnT == 1 || blnT == 3 || blnT == 5 || blnT == 7 || blnT == 8 || blnT == 10 || blnT == 12) {
                    maxHrT = 31;
                } else if (blnT == 4 || blnT == 6 || blnT == 9 || blnT == 11) {
                    maxHrT = 30;
                } else if (blnT == 2) {
                    if (kabT) {
                        maxHrT = 29;
                    } else {
                        maxHrT = 28;
                    }
                }
                if (thnT >= 1 && blnT >= 1 && blnT <= 12 && hrT >= 1 && hrT <= maxHrT) {
                    tglTanamKalenderValid = true;
                }
            }

            if (!tglTanamDigit || !tglTanamKalenderValid) {
                cout << "Tanggal tanam tidak valid (gunakan format YYYYMMDD dengan tanggal kalender yang ada)." << endl;
            } else {
                dataBaru.tanggalTanam = tglTanamAngka;
                int umur = umurPanen(dataBaru.jenisSayur);
                bool jadwalValid = false;

                if (umur > 0) {
                    jadwalValid = tambahHari(dataBaru.tanggalTanam, umur, dataBaru.estimasiPanen);
                    if (!jadwalValid) {
                        cout << "Estimasi panen melewati tahun 9999." << endl;
                    }
                } else {
                    string strEstimasi;
                    cout << "Masukkan tanggal estimasi panen manual (YYYYMMDD): ";
                    cin >> strEstimasi;

                    bool estDigit = ((int)strEstimasi.length() == 8);
                    idx = 0;
                    while (idx < (int)strEstimasi.length()) {
                        if (strEstimasi[idx] < '0' || strEstimasi[idx] > '9') {
                            estDigit = false;
                        }
                        idx = idx + 1;
                    }

                    int estAngka = 0;
                    bool estKalenderValid = false;
                    if (estDigit) {
                        estAngka = (strEstimasi[0] - '0') * 10000000
                                 + (strEstimasi[1] - '0') * 1000000
                                 + (strEstimasi[2] - '0') * 100000
                                 + (strEstimasi[3] - '0') * 10000
                                 + (strEstimasi[4] - '0') * 1000
                                 + (strEstimasi[5] - '0') * 100
                                 + (strEstimasi[6] - '0') * 10
                                 + (strEstimasi[7] - '0');

                        int thnE = estAngka / 10000;
                        int blnE = (estAngka / 100) % 100;
                        int hrE = estAngka % 100;
                        bool kabE = ((thnE % 400 == 0) || ((thnE % 4 == 0) && (thnE % 100 != 0)));
                        int maxHrE = 0;
                        if (blnE == 1 || blnE == 3 || blnE == 5 || blnE == 7 || blnE == 8 || blnE == 10 || blnE == 12) {
                            maxHrE = 31;
                        } else if (blnE == 4 || blnE == 6 || blnE == 9 || blnE == 11) {
                            maxHrE = 30;
                        } else if (blnE == 2) {
                            if (kabE) {
                                maxHrE = 29;
                            } else {
                                maxHrE = 28;
                            }
                        }
                        if (thnE >= 1 && blnE >= 1 && blnE <= 12 && hrE >= 1 && hrE <= maxHrE) {
                            estKalenderValid = true;
                        }
                    }

                    if (!estDigit || !estKalenderValid) {
                        cout << "Tanggal estimasi panen manual tidak valid (gunakan format YYYYMMDD dengan tanggal kalender yang ada)." << endl;
                    } else if (estAngka < dataBaru.tanggalTanam) {
                        cout << "Tanggal estimasi panen tidak boleh mendahului tanggal tanam." << endl;
                    } else {
                        dataBaru.estimasiPanen = estAngka;
                        jadwalValid = true;
                    }
                }

                if (jadwalValid) {
                    int sisaRakCek = hitungSisaRak(gh);
                    if (dataBaru.rakTerpakai > sisaRakCek) {
                        cout << "Jumlah rak yang dibutuhkan melebihi sisa rak tersedia (" << sisaRakCek << ")." << endl;
                    } else {
                        bool tersimpan = simpanBatch(L, root, kodeGH, dataBaru);
                        if (tersimpan) {
                            int sisaRakTerbaru = hitungSisaRak(gh);
                            cout << "Batch berhasil ditambahkan." << endl;
                            cout << "Kode Batch      : " << dataBaru.kodeBatch << endl;
                            cout << "Estimasi Panen  : " << dataBaru.estimasiPanen << endl;
                            cout << "Sisa Rak Terbaru: " << sisaRakTerbaru << endl;
                        }
                    }
                }
            }
        }
    }
}