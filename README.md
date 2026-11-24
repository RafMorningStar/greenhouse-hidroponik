# Greenhouse Hidroponik

Greenhouse Hidroponik adalah proyek aplikasi berbasis console menggunakan C++ untuk mengelola greenhouse, batch tanam, dan jadwal panen pada usaha hidroponik. Proyek ini dikembangkan sebagai Tugas Besar mata kuliah Struktur Data di Telkom University dengan menerapkan Multi Linked List (MLL-00) dan Binary Search Tree (BST).

**Status:** Tahap perancangan. Implementasi dan pengujian program belum selesai.

## Fitur

Fitur yang direncanakan:

- Menambah, mencari, menampilkan, dan menghapus data greenhouse serta batch tanam.
- Menambah batch tanam dengan validasi sisa kapasitas rak greenhouse.
- Menampilkan batch yang diperkirakan siap panen sebelum tanggal tertentu.
- Mencatat hasil panen dalam kilogram dan menghapus batch yang telah dipanen dari MLL dan BST.
- Menampilkan greenhouse dengan total bibit terbanyak dan jenis sayur dengan total bibit aktif terbanyak.
- Menampilkan traversal in-order, pre-order, dan post-order, serta informasi minimum, maksimum, tinggi, dan jumlah node BST.

## Struktur Data

| Struktur data | Penggunaan |
| --- | --- |
| Multi Linked List (MLL-00) | Menyimpan greenhouse sebagai parent dan batch tanam sebagai child dengan relasi 1:N. List parent dan setiap list child menggunakan doubly linked list. |
| Binary Search Tree (BST) | Mengindeks jadwal panen berdasarkan tanggal estimasi dalam format `YYYYMMDD`. Kode batch menjadi pembeda ketika tanggal sama. |
| Array | Menyimpan hingga 100 catatan hasil panen selama program berjalan. |

Setiap batch aktif memiliki satu entri jadwal pada BST. Penambahan dan penghapusan batch dilakukan dengan menjaga konsistensi kedua struktur data. Data lengkap batch disimpan di MLL, sedangkan node BST menyimpan tanggal estimasi panen dan kode batch.

## Instalasi

### Prasyarat

- Compiler C++ yang mendukung C++11 atau versi lebih baru, misalnya GCC (`g++`).
- Git untuk mengunduh repository.

### Kompilasi

Program masih dalam tahap perancangan. Setelah implementasi tersedia, clone repository dan masuk ke direktori proyek. Jika seluruh file `.cpp` berada pada direktori utama, program dapat dikompilasi dengan perintah berikut:

```bash
g++ -std=c++11 *.cpp -o greenhouse
```

Instruksi kompilasi akan disesuaikan dengan struktur file akhir.

## Penggunaan

Setelah berhasil dikompilasi, jalankan program:

```bash
./greenhouse
```

Rancangan alur penggunaan:

1. Tambahkan greenhouse beserta lokasi dan kapasitas raknya.
2. Tambahkan batch tanam pada greenhouse yang dipilih dengan memasukkan jumlah bibit, kebutuhan rak, tanggal tanam, dan estimasi panen.
3. Telusuri jadwal panen berdasarkan tanggal yang diinginkan.
4. Catat hasil panen batch dalam kilogram.
5. Lihat statistik greenhouse dan jenis sayur.

Data disimpan dalam memori dan tidak dipertahankan setelah program ditutup.

## Roadmap

- [x] Menentukan studi kasus dan rancangan awal struktur data.
- [ ] Pendampingan dan finalisasi rancangan.
- [ ] Implementasi ADT Multi Linked List dan Binary Search Tree.
- [ ] Implementasi fungsionalitas khusus dan menu console.
- [ ] Pengujian program dan penyelesaian dokumentasi.

## Pengembang

**Rafi Putra Effendi**  
S1 Informatika, Fakultas Informatika, Telkom University  
Kelas IF-49-REG10 · Semester Ganjil 2026/2027

## Lisensi

Lisensi proyek belum ditetapkan.
