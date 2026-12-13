# Greenhouse Hidroponik

Tugas Besar Struktur Data, kelompok fih, IF-49-10, Telkom University. Aplikasi console C++11 ini menyimpan greenhouse, batch aktif, jadwal dan riwayat panen selama satu sesi. Saat program ditutup, semua data dilepas.

## Anggota kelompok

- Rafi Putra Effendi (103012500334)
- Salsabila Ramadhina Danisti (103012500210)
- Rakha Rizqullah Siregar (103012500029)

## Menjalankan program

Dari folder proyek, jalankan:

```sh
g++ -std=c++11 -Wall -Wextra -Werror -pedantic *.cpp -o greenhouse
./greenhouse
```

Masukkan satu jawaban per baris. Kode greenhouse, kode batch dan jenis sayur ditulis tanpa spasi. Lokasi boleh berisi spasi. Gunakan `YYYYMMDD` untuk tanggal dan titik untuk berat desimal, misalnya `1.5`. Pilih `0` untuk kembali dari submenu atau keluar dari menu utama.

| Menu | Operasi |
|---|---|
| 1. Kelola Greenhouse | Tambah, cari, tampilkan, hapus dan hitung batch. Penghapusan greenhouse berisi batch memerlukan jawaban `y` atau `Y`. |
| 2. Kelola Batch Tanam | Tambah, cari, tampilkan, hapus tanpa mencatat panen, periksa relasi dan hitung pemilik. |
| 3. Jadwal Panen | Tampilkan jadwal yang lebih awal dari tanggal batas. Tanggal batas tidak ikut ditampilkan. |
| 4. Proses Panen | Catat hasil mulai dari 0 kg dan lihat riwayat. Jika 100 slot sudah terisi, batch berikutnya tetap aktif. |
| 5. Statistik Tanaman | Tampilkan semua greenhouse dan jenis sayur dengan total bibit aktif tertinggi. |
| 6. Operasi dan Informasi BST | Cari pasangan tanggal dan kode batch, telusuri pohon atau lihat minimum, maksimum, tinggi dalam sisi dan jumlah node. |
| 7. Muat Data Demo | Muat dua greenhouse dan tiga batch jika data dan riwayat masih kosong. |

Program menghitung estimasi dari tanggal tanam untuk Bayam (30 hari), Kangkung (25 hari) dan Pakcoy (35 hari). Untuk jenis lain, masukkan estimasi manual yang tidak mendahului tanggal tanam.

## Demo kapasitas rak

1. Pilih `7`, lalu `5`. GH01 memiliki 100 bibit. Kangkung memiliki 120 bibit di seluruh greenhouse.
2. Pilih `3` dan masukkan `20261213`. B02 dan B03 muncul dengan jadwal `20261212`. B04 tepat pada tanggal batas, jadi tidak muncul.
3. Pilih `2`, lalu `1`. Masukkan `GH01`, `B05`, `Bayam`, `20261201`, `20`, `2` berurutan. Program menolak B05 karena hanya satu rak tersisa. Kembali dengan `0`.
4. Pilih `4`, lalu `1`. Panen `B02` dengan hasil `1.5`. Pilih `2` untuk memeriksa riwayat, lalu `0` untuk kembali. GH01 sekarang memiliki tiga rak kosong dan jadwal B03 tetap ada.
5. Ulangi langkah 3. B05 masuk dengan estimasi `20261231` dan satu rak tersisa.

## Struktur data dan pengujian

`mll.cpp` menyimpan greenhouse dalam doubly linked list. Setiap greenhouse memiliki list batch sendiri (MLL-00). Greenhouse baru masuk di depan, batch baru masuk di belakang. `bst.cpp` mengurutkan jadwal berdasarkan estimasi panen, lalu kode batch jika tanggalnya sama. `pengelolaan.cpp` menjaga agar setiap batch aktif memiliki tepat satu jadwal. Saat panen, program menyalin data batch sebelum menghapusnya dan menambahkan catatan hanya setelah penghapusan berhasil.

`main.cpp` menyimpan data sesi dan mengarahkan pilihan ke modul `menu_*.cpp`, `tampilan.cpp` dan `data_demo.cpp`. `input.cpp` menangani input bersama. Form tambah batch dan pemeriksaan tanggal ada di `tambah_batch.cpp`.

Jalankan `python3 tests/test_menu.py` untuk membangun executable sementara dengan GCC, AddressSanitizer dan UndefinedBehaviorSanitizer, lalu menguji menu melalui input console. Python hanya diperlukan untuk tes.

## Catatan pengembangan

Tim menggunakan prototipe lokal berbantuan AI sebagai dasar integrasi menu dan pengujian. Riwayat perubahan dan hasil pengujian tiap modul dapat ditinjau terpisah dari prototipe.
