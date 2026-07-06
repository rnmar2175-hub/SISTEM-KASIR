#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// =========================================================================
// 1. CLASS KASIR (Menangani data identitas pegawai)
// =========================================================================
class Kasir {
private:
    string namaKasir;

public:
    void setNamaKasir(string nama) {
        namaKasir = nama;
    }

    string getNamaKasir() {
        return namaKasir;
    }
};

// =========================================================================
// 2. CLASS PRODUK (Menangani entitas barang belanjaan)
// =========================================================================
class Produk {
private:
    string namaBarang;
    int jumlah;
    int harga;
    int diskon;

public:
    void setNamaBarang(string nama) {
        namaBarang = nama;
    }

    void setJumlah(int qty) {
        jumlah = qty;
    }

    void setHarga(int prc) {
        harga = prc;
    }

    void setDiskon(int disc) {
        diskon = disc;
    }

    string getNamaBarang() {
        return namaBarang;
    }

    int getJumlah() {
        return jumlah;
    }

    int getHarga() {
        return harga;
    }

    int getDiskon() {
        return diskon;
    }

    int hitungSubtotal() {
        return jumlah * harga;
    }

    int hitungTotalAkhir() {
        return hitungSubtotal() - diskon;
    }
};

// =========================================================================
// 3. CLASS TRANSAKSI (Menangani pembayaran, kembalian, pajak, dan member)
// =========================================================================
class Transaksi {
private:
    string nomorStruk;
    string metodeBayar;
    string tanggalTrans;
    string waktuTrans;
    string namaMember;
    int bayar;
    int kembalian;
    int poinAwal;
    int poinTambahan;

public:
    Transaksi() {
        metodeBayar = "QRIS CPM BNI";
        tanggalTrans = "03-05-2026";
        waktuTrans = "20:07:45";
        namaMember = "AKIRA *****";
        poinAwal = 1901;
        poinTambahan = 103;
    }

    void setNomorStruk(string no) {
        nomorStruk = no;
    }

    void setBayar(int nominal) {
        bayar = nominal;
    }

    void hitungKembalian(int totalBelanja) {
        kembalian = bayar - totalBelanja;
    }

    string getNomorStruk() { return nomorStruk; }
    string getMetodeBayar() { return metodeBayar; }
    string getTanggal() { return tanggalTrans; }
    string getWaktu() { return waktuTrans; }
    string getMember() { return namaMember; }
    int getBayar() { return bayar; }
    int getKembalian() { return kembalian; }
    int getPoinAwal() { return poinAwal; }
    int getPoinTambahan() { return poinTambahan; }

    int hitungDPP(int totalBelanja) {
        return (totalBelanja * 100) / 111; 
    }

    int hitungPPN(int totalBelanja) {
        return totalBelanja - hitungDPP(totalBelanja);
    }
};

// =========================================================================
// 4. CLASS STRUK (Fasilitator Utama Cetak Nota & Header Toko)
// =========================================================================
class Struk {
private:
    string namaToko;
    string alamatToko;
    string subNamaToko;
    string kontakAduan;
    string infoNpwp;

    Kasir kasirObj;
    Produk produkObj;
    Transaksi transaksiObj;

public:
    Struk() {
        namaToko = "ALFAMIDI KI AGENG PEMANAHAN";
        subNamaToko = "KI AGENG PEMANAHAN[KAPB]";
        alamatToko = "JL. KI AGENG PEMANAHAN";
        kontakAduan = "KRITIK & SARAN:1500959,ALFACARE@AMU.CO.ID\nWA/SMS : 081110640888";
        infoNpwp = "PT MIDI UTAMA INDONESIA TBK\nNPWP : 02.672.927.7-054.000";
    }

    void inputData() {
        string noStruk, namaKsr, namaBrg;
        int qty, prc, disc, uangBayar;

        cout << "Masukkan Nomor Struk     : ";
        cin >> noStruk;
        transaksiObj.setNomorStruk(noStruk);
        cin.ignore();

        cout << "Masukkan Nama Kasir      : ";
        getline(cin, namaKsr);
        kasirObj.setNamaKasir(namaKsr);

        cout << "Masukkan Nama Barang     : ";
        getline(cin, namaBrg);
        produkObj.setNamaBarang(namaBrg);

        cout << "Masukkan Jumlah Barang   : ";
        cin >> qty;
        produkObj.setJumlah(qty);

        cout << "Masukkan Harga Barang    : ";
        cin >> prc;
        produkObj.setHarga(prc);

        cout << "Masukkan Potongan Diskon : ";
        cin >> disc;
        produkObj.setDiskon(disc);

        int totalHarusBayar = produkObj.hitungTotalAkhir();
        cout << "Total Belanja Anda       : " << totalHarusBayar << endl;
        
        cout << "Masukkan Jumlah Uang Bayar: ";
        cin >> uangBayar;
        transaksiObj.setBayar(uangBayar);
        transaksiObj.hitungKembalian(totalHarusBayar);
    }

    void cetakStruk() {
        int totalAkhir = produkObj.hitungTotalAkhir();

        cout << "\n------------------------------------------------\n";
        cout << "          " << namaToko << endl;
        cout << "          " << subNamaToko << endl;
        cout << "\n          " << alamatToko << endl;
        cout << " " << kontakAduan << endl;
        cout << "------------------------------------------------\n";
        cout << "Bon  " << transaksiObj.getNomorStruk() << "  Kasir : " << kasirObj.getNamaKasir() << endl;
        cout << "------------------------------------------------\n";
        
        // --- PERBAIKAN LAYOUT BARANG (Sama Persis Struk Asli) ---
        // Kolom nama kiri rapat, jumlah, harga satuan, dan subtotal rata kanan rapi
        cout << left << setw(20) << produkObj.getNamaBarang()
             << right << setw(4) << produkObj.getJumlah() 
             << setw(11) << produkObj.getHarga() 
             << setw(12) << produkObj.hitungSubtotal() << endl;
             
        if (produkObj.getDiskon() > 0) {
            cout << left << setw(20) << "Disc." 
                 << right << setw(27) << "-" << produkObj.getDiskon() << endl;
        }
        cout << "------------------------------------------------\n";
        
        // Ringkasan Pembayaran
        cout << left << setw(12) << "Total Item" << right << setw(2) << produkObj.getJumlah() 
             << setw(33) << produkObj.hitungSubtotal() << endl;
        cout << left << setw(20) << "Total Disc." << right << setw(27) << produkObj.getDiskon() << endl;
        cout << left << setw(20) << "Total Belanja" << right << setw(27) << totalAkhir << endl;
        cout << left << setw(20) << transaksiObj.getMetodeBayar() << right << setw(27) << transaksiObj.getBayar() << endl;
        cout << left << setw(20) << "Kembalian" << right << setw(27) << transaksiObj.getKembalian() << endl;
        
        // Pajak DPP & PPN
        cout << left << "REGULER      DPP: " << setw(10) << transaksiObj.hitungDPP(totalAkhir) 
             << " FPN: " << transaksiObj.hitungPPN(totalAkhir) << endl;
        cout << "------------------------------------------------\n";
        
        // Informasi Waktu & Member
        cout << "Tgl. " << transaksiObj.getTanggal() << " " << transaksiObj.getWaktu() << " V.2026.1.0\n";
        cout << "Member : " << transaksiObj.getMember() << endl;
        cout << "------------------------------------------------\n";
        cout << "             A-POIN ANDA " << transaksiObj.getPoinAwal() << endl;
        cout << "       760 poin Anda akan expired pada\n";
        cout << "                 29-Feb-2028\n";
        cout << "       Selamat poin anda bertambah " << transaksiObj.getPoinTambahan() << endl;
        cout << "------------------------------------------------\n";
        cout << infoNpwp << endl;
        cout << "------------------------------------------------\n";
    }
};

// =========================================================================
// 5. MAIN FUNCTION
// =========================================================================
int main() {
    Struk transaksiAlfamidi;

    transaksiAlfamidi.inputData();
    transaksiAlfamidi.cetakStruk();

    return 0;
}
