import os
from pathlib import Path
import subprocess
import tempfile

REPO = Path(__file__).resolve().parents[1]
HELLO = 'SISTEM GREENHOUSE HIDROPONIK'
BYE = 'Sampai jumpa lagi!'
PLACEHOLDER = 'Fungsi sedang dalam pengembangan'


def buat_gh(kode, lokasi, rak):
    return ['1', '1', kode, lokasi, str(rak), '0']


def buat_batch(kode_gh, kode, jenis, tanam, bibit, rak, estimasi=None):
    jawaban = ['2', '1', kode_gh, kode, jenis, str(tanam), str(bibit), str(rak)]
    if estimasi is not None:
        jawaban.append(str(estimasi))
    return jawaban + ['0']


GH01 = buat_gh('GH01', 'Blok A Utara', 6)
GH02 = buat_gh('GH02', 'Blok B', 5)
B02 = buat_batch('GH01', 'B02', 'Bayam', 20261112, 60, 2)
B03 = buat_batch('GH01', 'B03', 'Kangkung', 20261117, 40, 3)
B04 = buat_batch('GH02', 'B04', 'Kangkung', 20261118, 80, 2)
CONTOH = GH01 + GH02 + B02 + B03 + B04

CORE = {
    'greenhouse-tambah-cari-tampil-hapus': (GH01 + ['1','2','GH01','3','4','GH01','3','0','0'], [
        'Greenhouse GH01 ditambahkan.', 'GH01 | Blok A Utara | 0 batch aktif | Sisa rak: 6/6',
        'Lokasi: Blok A Utara', 'Greenhouse GH01 dihapus.', 'Belum ada greenhouse.', BYE],
        ['Lanjutkan?'], {}),
    'greenhouse-tolak-duplikat-dan-kapasitas-invalid': (GH01 + ['1','1','GH01','1','GH02','Blok B','0','2','GH02','0','0'], [
        'Kode greenhouse GH01 sudah dipakai.', 'Kapasitas rak harus lebih dari 0.', 'Greenhouse GH02 tidak ditemukan.'],
        ['Greenhouse GH02 ditambahkan.'], {}),
    'batch-pakai-modul-caca-dan-cek-kapasitas': (GH01 + B02 + B03 + buat_batch('GH01','B05','Bayam',20261112,12,2) + ['0'], [
        'Batch berhasil ditambahkan.', 'Jumlah rak yang dibutuhkan melebihi sisa rak tersedia (1).'], [],
        {'Batch berhasil ditambahkan.': 2}),
    'batch-cari-relasi-hitung-dan-hapus-administratif': (GH01 + GH02 + B02 + ['2','2','B02','3','5','B02','GH01','5','B02','GH02','6','B02','4','B02','4','B02','6','B02','0','4','2','0','0'], [
        'B02 | Bayam | GH01 (Blok A Utara)', 'Daftar batch dan greenhouse pemilik', 'Batch B02 milik GH01.',
        'Batch B02 bukan milik GH02.', 'Jumlah greenhouse pemilik: 1', 'Batch B02 dan jadwalnya dihapus tanpa mencatat panen.',
        'Batch B02 tidak ditemukan.', 'Jumlah greenhouse pemilik: 0', 'Belum ada catatan panen.'], [],
        {'Batch B02 tidak ditemukan.': 1}),
    'panen-sinkron-dan-riwayat-bertahan': (CONTOH + ['4','1','B02','1.5','0','6','1','20261212','B02','1','20261212','B03','0','1','2','GH01','0','4','2','1','B02','2.0','2','0','0'], [
        'Panen B02 dicatat: 1.5 kg. Rak kembali tersedia.', 'Jadwal tidak ditemukan.', 'Jadwal ditemukan: 20261212 | B03',
        'GH01 | Blok A Utara | 1 batch aktif | Sisa rak: 3/6', 'B02 | GH01 | Bayam | 1.5 kg', 'Batch B02 tidak ditemukan.'],
        ['Panen B02 dicatat: 2 kg'], {'Batch B02 tidak ditemukan.': 1, 'B02 | GH01 | Bayam | 1.5 kg': 2}),
    'panen-nol-negatif-dan-token-rusak': (GH01 + B02 + ['4','1','B02','1.5x','1','B02','-1','1','B02','0','2','0','0'], [
        'Masukkan angka kg yang valid.', 'Hasil panen tidak boleh kurang dari 0 kg.',
        'Panen B02 dicatat: 0 kg.', 'B02 | GH01 | Bayam | 0 kg'], [], {'Hasil panen tidak boleh kurang dari 0 kg.': 1}),
    'hapus-greenhouse-konfirmasi-dan-sinkron': (CONTOH + ['1','4','GH01','t','2','GH01','4','GH01','Y','2','GH01','0','6','5','0','4','2','0','0'], [
        'Penghapusan dibatalkan.', 'GH01 | Blok A Utara | 2 batch aktif | Sisa rak: 1/6', 'Greenhouse GH01 dihapus.',
        'Greenhouse GH01 tidak ditemukan.', 'Minimum: 20261213 | B04', 'Jumlah node: 1', 'Belum ada catatan panen.'], [], {}),
    'bst-tiga-traversal-dan-info': (CONTOH + ['6','2','3','4','5','0','0'], [
        '20261212 | B02\n20261212 | B03\n20261213 | B04', '20261213 | B04\n20261212 | B03\n20261212 | B02',
        'Minimum: 20261212 | B02', 'Maksimum: 20261213 | B04', 'Tinggi: 2 sisi | Jumlah node: 3'], [], {}),
    'pilihan-rusak-dan-overflow-tidak-macet': (['4x','2147483648','6','9','2','0','0'], [
        'Masukkan bilangan bulat yang valid.', 'Pilihan tidak valid.', 'BST kosong.', BYE], [],
        {'Masukkan bilangan bulat yang valid.': 2}),
    'eof-di-tengah-input-caca': (GH01 + B02 + ['2','1','GH01','B06'], ['Batch berhasil ditambahkan.', BYE], [],
        {'Batch berhasil ditambahkan.': 1}),
    'eof-di-tengah-panen': (GH01 + B02 + ['4','1','B02'], [BYE], ['Panen B02 dicatat:'], {}),
    'catatan-penuh-tidak-menghapus-batch-lagi': (GH01 + (B02 + ['4','1','B02','1','0'])*100 + B02 +
        ['4','1','B02','1','2','0','6','1','20261212','B02','0','0'], [
        'Riwayat panen tidak memiliki slot yang bisa dipakai.', 'Jadwal ditemukan: 20261212 | B02'], [],
        {'Panen B02 dicatat: 1 kg.':100, 'B02 | GH01 | Bayam | 1 kg':100}),
    'keluar-normal': (['0'], [HELLO, BYE], [], {}),
}

VIEWS = {
    'jadwal-tanggal-kembar-dan-cutoff-eksklusif': (CONTOH + ['3','20261212','3','20261213','0'], [
        'Tidak ada jadwal panen sebelum tanggal 20261212.',
        '20261212 | B02 | Bayam | GH01\n20261212 | B03 | Kangkung | GH01'],
        ['20261213 | B04 | Kangkung | GH02'], {'20261212 | B02 | Bayam | GH01': 1}),
    'jadwal-tetap-menelusuri-kiri-jika-root-mencapai-batas': (GH01 + GH02 + B04 + B03 + B02 + ['3','20261213','0'], [
        '20261212 | B02 | Bayam | GH01\n20261212 | B03 | Kangkung | GH01'],
        ['20261213 | B04 | Kangkung | GH02'], {}),
    'statistik-berubah-setelah-panen': (CONTOH + ['5','4','1','B02','1.5','0','5','0'], [
        '(100 bibit):\n- GH01', '(120 bibit):\n- Kangkung', '(80 bibit):\n- GH02'],
        ['(60 bibit):\n- Bayam'], {'(120 bibit):\n- Kangkung': 2}),
    'statistik-seri-dan-kapitalisasi-digabung': (GH01 + GH02 +
        buat_batch('GH01','B10','sELADA',20261201,5,1,20261231) + buat_batch('GH01','B11','pakcoy',20261201,5,1) +
        buat_batch('GH02','B12','Selada',20261201,5,1,20261231) + buat_batch('GH02','B13','Pakcoy',20261201,5,1) + ['5','5','0'], [
        '- GH01', '(10 bibit):\n- GH02', '- Selada', '(10 bibit):\n- Pakcoy'], [],
        {'- GH01':2, '(10 bibit):\n- GH02':2, '- Selada':2, '(10 bibit):\n- Pakcoy':2}),
    'statistik-total-melebihi-int': (GH01 + buat_batch('GH01','B02','Bayam',20261201,2147483647,1) +
        buat_batch('GH01','B03','Bayam',20261201,1,1) + ['5','0'], [
        '(2147483648 bibit):\n- GH01', '(2147483648 bibit):\n- Bayam'], [], {}),
    'jadwal-tanggal-invalid-dan-view-kosong': (['3','20260229','3','20261301','3','2026121','3','20280229','5','0'], [
        'Tidak ada jadwal panen sebelum tanggal 20280229.', 'Belum ada batch aktif untuk ditampilkan statistiknya.'], [],
        {'Tanggal tidak valid. Gunakan tanggal kalender dalam format YYYYMMDD.':3}),
}


DEMO = {
    'demo-tolak-pemuatan-ulang': (['7','7','6','5','0','0'],
        ['Data demo dimuat.', 'Data demo hanya bisa dimuat saat data kosong.', 'Jumlah node: 3'], [], {'Data demo dimuat.':1}),
    'demo-panen-dan-pakai-rak': (['7'] + buat_batch('GH01','B05','Bayam',20261201,20,2) +
        ['4','1','B02','1.5','0'] + buat_batch('GH01','B05','Bayam',20261201,20,2) + ['3','20270101','0'],
        ['melebihi sisa rak tersedia (1)', 'Sisa Rak Terbaru: 1', '20261231 | B05 | Bayam | GH01',
         '20261212 | B03 | Kangkung | GH01'], ['20261212 | B02 | Bayam | GH01'], {'Batch berhasil ditambahkan.':1}),
    'tanggal-manual-dan-kabisat': (GH01 + buat_batch('GH01','X1','Selada',20280228,15,1,20280229) +
        buat_batch('GH01','X2','Bayam',20280130,20,1) + ['3','20280301','0'],
        ['20280229 | X1 | Selada | GH01\n20280229 | X2 | Bayam | GH01'], [], {}),
    'tolak-tanggal-manual-dan-rak-rusak': (GH01 + buat_batch('GH01','B01','Selada',20260228,15,1,20260230) +
        buat_batch('GH01','B02','Bayam',20261201,20,'1x') + ['6','5','0','0'],
        ['Tanggal estimasi panen manual tidak valid', 'Jumlah rak yang dibutuhkan harus berupa angka', 'BST kosong.'],
        ['Batch berhasil ditambahkan.'], {}),
    'cari-jumlah-batch': (['7','1','5','GH01','0','0'], ['Jumlah batch aktif: 2'], [], {}),
    'tolak-hapus-tanpa-konfirmasi': (['7','1','4','GH01','yaaa','2','GH01','0','0'],
        ['Penghapusan dibatalkan.', '2 batch aktif | Sisa rak: 1/6'], ['Greenhouse GH01 dihapus.'], {}),
    'berat-terlalu-kecil-tidak-menghapus-batch': (['7','4','1','B02','-1e-55','1','B02','1e-55','2','0',
        '6','1','20261212','B02','0','4','1','B02','-0.00','2','0','0'],
        ['Belum ada catatan panen.', 'Jadwal ditemukan: 20261212 | B02', 'B02 | GH01 | Bayam | 0 kg'],
        ['Batch B02 tidak ditemukan.', '-0 kg'], {'Masukkan angka kg yang valid.':2, 'Panen B02 dicatat:':1}),
    'tolak-berat-tidak-valid': (['7','4','1','B02','nan','1','B02','inf','1','B02','1e500','2','0','0'],
        ['Belum ada catatan panen.'], ['Panen B02 dicatat'], {'Masukkan angka kg yang valid.':3}),
}


def main():
    tests = {**CORE, **VIEWS, **DEMO}
    flags = ['-std=c++11', '-Wall', '-Wextra', '-Werror', '-pedantic', '-g', '-fsanitize=address,undefined', '-fno-sanitize-recover=all']
    env = {**os.environ, 'ASAN_OPTIONS': 'detect_leaks=1', 'UBSAN_OPTIONS': 'halt_on_error=1'}
    with tempfile.TemporaryDirectory(prefix='greenhouse-main-cli-') as tmp:
        exe = str(Path(tmp)/'greenhouse')
        files = sorted(p.name for p in REPO.glob('*.cpp'))
        subprocess.run(['g++',*flags,*files,'-o',exe], cwd=REPO, check=True, timeout=30)
        fails = []
        for name, (tokens, required, excluded, counts) in tests.items():
            p = subprocess.run([exe], cwd=REPO, env=env, input='\n'.join(tokens)+'\n', text=True, capture_output=True, timeout=5)
            assert p.returncode==0 and not p.stderr, (name,p.returncode,p.stderr)
            absent = [s for s in required if s not in p.stdout]
            extra = [s for s in [*excluded, PLACEHOLDER] if s in p.stdout]
            wrong = [(s,p.stdout.count(s),n) for s,n in counts.items() if p.stdout.count(s)!=n]
            if absent or extra or wrong:
                fails.append(name)
                print(name,'FAIL', repr(absent), repr(extra), repr(wrong),flush=True)
            else:
                print(name,'PASS')
        if fails:
            raise SystemExit('Gagal: ' + ', '.join(fails))
        print(f'{len(tests)}/{len(tests)} CLI checks PASS, ASan/UBSan with leak detection')


if __name__ == '__main__':
    main()
