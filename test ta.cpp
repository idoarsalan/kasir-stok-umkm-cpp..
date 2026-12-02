// SISTEM KASIR DAN MANAJEMEN STOK UMKM - Tema 6 (UAS Dasar Pemrograman)
// Struct Barang (data utama) dan Penjualan (riwayat) disimpan di array of struct
// dan dibaca/ditulis ke barang.txt dan penjualan.txt menggunakan fstream.
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

const int MAKS = 100, MAKS_JUAL = 500;
const string FILE_BARANG = "barang.txt", FILE_JUAL = "penjualan.txt";

struct Barang    { string kode, nama, kategori; int beli, jual, stok, stokMin; };
struct Penjualan { int id; string kode; int jumlah; long long total, laba; int hari; };

// ===================== FUNGSI BANTU: format & input =====================
string kecil(string s) {                       // ubah ke huruf kecil (untuk pencarian)
    for (size_t i = 0; i < s.length(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] += 32;
    return s;
}

string rp(long long x) {                       // 1500000 -> "Rp 1.500.000"
    bool neg = x < 0;
    if (neg) x = -x;
    string s = "";
    int c = 0;
    do {
        if (c > 0 && c % 3 == 0) s = "." + s;
        s = char('0' + x % 10) + s;
        x /= 10;
        c++;
    } while (x > 0);
    return (neg ? "-Rp " : "Rp ") + s;
}

int bacaInt(const string& pesan, int lo, int hi) {   // validasi angka & rentang
    int n;
    while (true) {
        cout << pesan;
        cin >> n;
        if (cin.fail()) { cin.clear(); cout << "  [!] Input harus angka.\n"; }
        else if (n < lo || n > hi) cout << "  [!] Isi angka " << lo << " - " << hi << ".\n";
        else { cin.ignore(1000, '\n'); return n; }
        cin.ignore(1000, '\n');
    }
}

string bacaTeks(const string& pesan) {         // teks tidak boleh kosong
    string s;
    do {
        cout << pesan;
        getline(cin, s);
        if (s.empty()) cout << "  [!] Tidak boleh kosong.\n";
    } while (s.empty());
    return s;
}

bool tanya(const string& pesan) {              // pertanyaan ya/tidak
    while (true) {
        string j = kecil(bacaTeks(pesan + " (y/n): "));
        if (j == "y") return true;
        if (j == "n") return false;
        cout << "  [!] Jawab y atau n.\n";
    }
}

// ===================== PENCARIAN & TAMPILAN =====================
int cari(const Barang b[], int n, const string& kode) {   // pencarian linear, -1 = tidak ada
    for (int i = 0; i < n; i++)
        if (kecil(b[i].kode) == kecil(kode)) return i;
    return -1;
}

bool duplikat(const Barang b[], int n, const string& kode, const string& nama, int abaikan) {
    for (int i = 0; i < n; i++)
        if (i != abaikan && (kecil(b[i].kode) == kecil(kode) || kecil(b[i].nama) == kecil(nama)))
            return true;
    return false;
}

void header() {
    cout << left << setw(8) << "Kode" << setw(22) << "Nama" << setw(16) << "Kategori"
         << setw(11) << "H.Beli" << setw(11) << "H.Jual" << setw(7) << "Stok" << "Min\n"
         << string(80, '-') << "\n";
}

void baris(const Barang& b) {
    cout << left << setw(8) << b.kode << setw(22) << b.nama << setw(16) << b.kategori
         << setw(11) << b.beli << setw(11) << b.jual << setw(7) << b.stok << b.stokMin
         << (b.stok < b.stokMin ? "  <- RESTOK" : "") << "\n";
}

void tampilSemua(const Barang b[], int n) {
    if (n == 0) { cout << "Belum ada data barang.\n"; return; }
    header();
    for (int i = 0; i < n; i++) baris(b[i]);
}

// ===================== MENU 1: DATA BARANG =====================
// Dipakai bersama oleh tambah dan edit. false = kode/nama sudah tersedia.
bool inputBarang(Barang& x, const Barang b[], int n, int abaikan) {
    x.kode = bacaTeks("Kode (tanpa spasi)  : ");
    x.nama = bacaTeks("Nama                : ");
    if (x.kode == "0" || x.kode.find(' ') != string::npos || duplikat(b, n, x.kode, x.nama, abaikan)) {
        cout << "[!] Kode atau nama barang sudah tersedia / kode tidak valid.\n";
        return false;
    }
    x.kategori = bacaTeks("Kategori            : ");
    x.beli = bacaInt("Harga beli          : ", 1, 100000000);
    x.jual = bacaInt("Harga jual (>= beli): ", x.beli, 100000000);
    x.stok = bacaInt("Stok                : ", 0, 1000000);
    x.stokMin = bacaInt("Stok minimum        : ", 0, 1000000);
    return true;
}

void tambah(Barang b[], int& n) {
    if (n >= MAKS) { cout << "[!] Data barang penuh.\n"; return; }
    Barang baru;
    if (inputBarang(baru, b, n, -1)) { b[n++] = baru; cout << "Barang disimpan.\n"; }
}

void edit(Barang b[], int n, Penjualan p[], int np) {
    do {
        int i = cari(b, n, bacaTeks("Kode barang yang diedit: "));
        if (i < 0) { cout << "Kode barang tidak di temukan.\n"; return; }
        header(); baris(b[i]);
        cout << "Masukkan data baru untuk semua aspek:\n";
        Barang baru;
        if (inputBarang(baru, b, n, i)) {
            for (int k = 0; k < np; k++)                   // sinkronkan kode di riwayat
                if (p[k].kode == b[i].kode) p[k].kode = baru.kode;
            b[i] = baru;
            cout << "Data barang diubah.\n";
        }
    } while (tanya("Mencari barang lagi?"));
}

void hapus(Barang b[], int& n) {
    int i = cari(b, n, bacaTeks("Kode barang yang dihapus: "));
    if (i < 0) { cout << "Kode barang tidak di temukan.\n"; return; }
    if (tanya("Yakin menghapus " + b[i].nama + "?")) {
        for (int k = i; k < n - 1; k++) b[k] = b[k + 1];   // geser array
        n--;
        cout << "Barang dihapus.\n";
    }
}

void menuBarang(Barang b[], int& n, Penjualan p[], int np) {
    int pilih;
    do {
        cout << "\n--- DATA BARANG ---\n1. Tampilkan\n2. Tambah\n3. Edit\n4. Hapus\n0. Kembali\n";
        pilih = bacaInt("Pilih: ", 0, 4);
        switch (pilih) {
            case 1: tampilSemua(b, n); break;
            case 2: tambah(b, n); break;
            case 3: edit(b, n, p, np); break;
            case 4: hapus(b, n); break;
        }
    } while (pilih != 0);
}

// ===================== MENU 2: PENJUALAN =====================
int grosir(int jumlah) {                       // potongan grosir berlapis (%)
    if (jumlah >= 50) return 10;
    else if (jumlah >= 20) return 5;
    else if (jumlah >= 10) return 3;
    return 0;
}

void jual(Barang b[], int n, Penjualan p[], int& np) {
    int hari = bacaInt("Hari ke- (1-365): ", 1, 365);
    long long totalBelanja = 0;
    while (np < MAKS_JUAL) {
        string kode = bacaTeks("Kode barang (0 = selesai): ");
        if (kode == "0") break;
        int i = cari(b, n, kode);
        if (i < 0) { cout << "Kode barang tidak di temukan.\n"; continue; }
        header(); baris(b[i]);
        int jml = bacaInt("Jumlah beli: ", 1, 1000000);
        if (jml > b[i].stok) {
            cout << "[!] Stok tidak cukup (tersedia " << b[i].stok << ").\n";
        } else {
            long long kotor = (long long)jml * b[i].jual;
            long long total = kotor - kotor * grosir(jml) / 100;
            Penjualan t;
            t.id = (np > 0) ? p[np - 1].id + 1 : 1;
            t.kode = b[i].kode; t.jumlah = jml; t.total = total; t.hari = hari;
            t.laba = total - (long long)jml * b[i].beli;   // laba = pendapatan - modal
            p[np++] = t;
            b[i].stok -= jml;
            totalBelanja += total;
            cout << "Subtotal " << rp(total) << " (potongan " << grosir(jml) << "%), laba " << rp(t.laba) << "\n";
            if (b[i].stok < b[i].stokMin) cout << "[!] Stok di bawah minimum, segera restok.\n";
        }
        if (!tanya("Menambah belanjaan?")) break;
    }
    cout << "\nTOTAL HARGA: " << rp(totalBelanja) << "\n";
}

// ===================== MENU 3: RESTOK =====================
void restok(Barang b[], int n) {
    do {
        int i = cari(b, n, bacaTeks("Kode barang: "));
        if (i < 0) { cout << "Kode barang tidak di temukan.\n"; continue; }
        header(); baris(b[i]);
        b[i].stok += bacaInt("Masukkan total barang: ", 1, 100000);
        cout << "Stok sekarang: " << b[i].stok << "\n";
    } while (tanya("Menambah restok barang?"));
}

// ===================== MENU 4: CARI / FILTER =====================
void cariBarang(const Barang b[], int n) {
    do {
        string k = kecil(bacaTeks("Cari kode atau nama: "));
        int ketemu = 0;
        for (int i = 0; i < n; i++)
            if (kecil(b[i].kode) == k || kecil(b[i].nama).find(k) != string::npos) {
                if (ketemu++ == 0) header();
                baris(b[i]);
            }
        if (ketemu == 0) cout << "Kode barang tidak di temukan.\n";
    } while (tanya("Mencari barang lagi?"));
}

void filterBarang(const Barang b[], int n, bool pakaiKategori) {
    string k = pakaiKategori ? kecil(bacaTeks("Kategori: ")) : "";
    int ketemu = 0;
    for (int i = 0; i < n; i++) {
        bool cocok = pakaiKategori ? (kecil(b[i].kategori).find(k) != string::npos)
                                   : (b[i].stok < b[i].stokMin);
        if (cocok) {
            if (ketemu++ == 0) header();
            baris(b[i]);
        }
    }
    if (ketemu == 0) cout << "Tidak ada data.\n";
}

void menuCari(const Barang b[], int n) {
    int pilih;
    do {
        cout << "\n--- CARI / FILTER ---\n1. Cari kode/nama\n2. Filter kategori\n"
             << "3. Filter stok di bawah minimum\n0. Kembali\n";
        pilih = bacaInt("Pilih: ", 0, 3);
        switch (pilih) {
            case 1: cariBarang(b, n); break;
            case 2: filterBarang(b, n, true); break;
            case 3: filterBarang(b, n, false); break;
        }
    } while (pilih != 0);
}

// ===================== MENU 5: LAPORAN / URUTKAN =====================
void urutkanStok(Barang a[], int n) {          // selection sort: stok tersedikit -> terbanyak
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (a[j].stok < a[min].stok) min = j;
        Barang tmp = a[i]; a[i] = a[min]; a[min] = tmp;
    }
}

void tampilUrutan(const Barang b[], int n) {
    Barang salinan[MAKS];                      // urutan data asli tidak diubah
    for (int i = 0; i < n; i++) salinan[i] = b[i];
    urutkanStok(salinan, n);
    cout << "\nUrutan stok (tersedikit hingga terbanyak):\n";
    tampilSemua(salinan, n);
}

void laporanKeuangan(const Penjualan p[], int np) {
    long long omzet = 0, laba = 0;
    for (int i = 0; i < np; i++) { omzet += p[i].total; laba += p[i].laba; }
    cout << "Jumlah transaksi   : " << np << "\nPendapatan (omzet) : " << rp(omzet)
         << "\nLaba               : " << rp(laba) << "\n";
}

void riwayat(const Penjualan p[], int np) {
    cout << left << setw(5) << "ID" << setw(6) << "Hari" << setw(10) << "Kode"
         << setw(8) << "Jumlah" << setw(15) << "Total" << "Laba\n";
    for (int i = 0; i < np; i++)
        cout << left << setw(5) << p[i].id << setw(6) << p[i].hari << setw(10) << p[i].kode
             << setw(8) << p[i].jumlah << setw(15) << rp(p[i].total) << rp(p[i].laba) << "\n";
    if (np == 0) cout << "Belum ada transaksi.\n";
}

void menuLaporan(const Barang b[], int n, const Penjualan p[], int np) {
    int pilih;
    do {
        cout << "\n--- LAPORAN / URUTKAN ---\n1. Laporan keuangan (laba & pendapatan)\n"
             << "2. Urutan stok\n3. Riwayat penjualan\n0. Kembali\n";
        pilih = bacaInt("Pilih: ", 0, 3);
        switch (pilih) {
            case 1: laporanKeuangan(p, np); break;
            case 2: tampilUrutan(b, n); break;
            case 3: riwayat(p, np); break;
        }
    } while (pilih != 0);
}

// ===================== MENU 6: FILE (fstream) =====================
void simpan(const Barang b[], int n, const Penjualan p[], int np) {
    ofstream fb(FILE_BARANG.c_str()), fp(FILE_JUAL.c_str());
    for (int i = 0; i < n; i++)
        fb << b[i].kode << "\n" << b[i].nama << "\n" << b[i].kategori << "\n"
           << b[i].beli << " " << b[i].jual << " " << b[i].stok << " " << b[i].stokMin << "\n";
    for (int i = 0; i < np; i++)
        fp << p[i].id << " " << p[i].kode << " " << p[i].jumlah << " "
           << p[i].total << " " << p[i].laba << " " << p[i].hari << "\n";
    cout << "Data tersimpan (" << n << " barang, " << np << " transaksi).\n";
}

void muat(Barang b[], int& n, Penjualan p[], int& np) {
    n = 0; np = 0;
    ifstream fb(FILE_BARANG.c_str()), fp(FILE_JUAL.c_str());
    while (n < MAKS && getline(fb, b[n].kode)) {
        getline(fb, b[n].nama);
        getline(fb, b[n].kategori);
        fb >> b[n].beli >> b[n].jual >> b[n].stok >> b[n].stokMin;
        fb.ignore(1000, '\n');
        n++;
    }
    while (np < MAKS_JUAL && fp >> p[np].id >> p[np].kode >> p[np].jumlah
                                >> p[np].total >> p[np].laba >> p[np].hari)
        np++;
    cout << "Data dimuat: " << n << " barang, " << np << " transaksi.\n";
}

void menuFile(Barang b[], int n, Penjualan p[], int np) {
    int pilih = bacaInt("1. Simpan  0. Batal: ", 0, 1);
    if (pilih == 1) simpan(b, n, p, np);}1

// ===================== PROGRAM UTAMA =====================
int main() {
    Barang b[MAKS];
    Penjualan p[MAKS_JUAL];
    int n, np;
    muat(b, n, p, np);

    int pilih;
    do {
        cout << "\n===== KASIR & STOK UMKM =====\n1. Data Barang\n2. Penjualan\n3. Restok\n"
             << "4. Cari / Filter\n5. Laporan / Urutkan\n6. Simpan / Baca Data\n0. Keluar\n";
        pilih = bacaInt("Pilih menu: ", 0, 6);
        switch (pilih) {
            case 1: menuBarang(b, n, p, np); break;
            case 2: jual(b, n, p, np); break;
            case 3: restok(b, n); break;
            case 4: menuCari(b, n); break;
            case 5: menuLaporan(b, n, p, np); break;
            case 6: menuFile(b, n, p, np); break;
            case 0:
                if (tanya("Simpan data?")) {       // sesuai flowchart: simpan -> urutan stok -> tutup
                    simpan(b, n, p, np);
                    tampilUrutan(b, n);
                }
                cout << "Program ditutup.\n";
                break;
        }
    } while (pilih != 0);
    return 0;
}
