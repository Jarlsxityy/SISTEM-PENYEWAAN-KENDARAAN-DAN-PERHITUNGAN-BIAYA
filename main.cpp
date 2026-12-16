#include <iostream>
#include <string>
using namespace std;

int main() {
    // ===== INPUT =====
    string nama;
    int usia;
    int jenis_kendaraan;              // 1 = Motor, 2 = Mobil, 3 = Minibus
    char status_sim;                  // Y / T
    int lama_sewa;
    char status_member;               // Y / T
    char kategori_hari_mulai_sewa;    // H = hari kerja, L = akhir pekan/libur
    char asuransi_tambahan;           // Y / T
    int jam_keterlambatan;

    // ===== VARIABEL HASIL HITUNG =====
    string nama_kendaraan;
    long long tarif_per_hari = 0;
    long long biaya_dasar = 0;
    long long biaya_akhir_pekan = 0;
    long long biaya_asuransi = 0;
    long long biaya_young_driver = 0;
    long long biaya_keterlambat = 0;
    long long total_biaya_tambahan = 0;

    int persen_diskon = 0;
    long long nominal_diskon = 0;

    long long deposit_dasar = 0;
    long long deposit_akhir = 0;

    long long subtotal_sewa = 0;
    long long total_pembayaran_awal = 0;

    // ===== INPUT + VALIDASI + KELAYAKAN =====
    cout << "=========================================================================" << endl;
    cout << "             SISTEM PENYEWAAN KENDARAAN DAN PERHITUNGAN BIAYA" << endl;
    cout << "=========================================================================" << endl;

    cout << "Nama Penyewa                                  : "; getline(cin, nama);

    cout << "Usia Penyewa                                  : "; cin >> usia;
    if (usia < 0 || usia > 100) {
        cout << endl << "DATA TIDAK VALID" << endl;
        return 0;
    }
    if (usia < 17) {
        cout << endl;
        cout << "Nama penyewa            : " << nama << endl;
        cout << "Status kelayakan        : DITOLAK" << endl;
        cout << "Alasan                  : Usia minimal 17 tahun." << endl;
        return 0;
    }

    cout << "Jenis Kendaraan (1=Motor, 2=Mobil, 3=Minibus) : "; cin >> jenis_kendaraan;
    if (jenis_kendaraan < 1 || jenis_kendaraan > 3) {
        cout << endl << "DATA TIDAK VALID" << endl;
        return 0;
    }
    if (jenis_kendaraan == 3 && usia < 21) {
        cout << endl;
        cout << "Nama penyewa            : " << nama << endl;
        cout << "Status kelayakan        : DITOLAK" << endl;
        cout << "Alasan                  : Untuk Minibus, usia minimal 21 tahun." << endl;
        return 0;
    }

    cout << "Memiliki SIM yang sesuai (Y/T)                : "; cin >> status_sim;
    if (status_sim != 'Y' && status_sim != 'T') {
        cout << endl << "DATA TIDAK VALID" << endl;
        return 0;
    }
    if (status_sim == 'T') {
        cout << endl;
        cout << "Nama penyewa            : " << nama << endl;
        cout << "Status kelayakan        : DITOLAK" << endl;
        cout << "Alasan                  : Penyewa harus memiliki SIM yang sesuai." << endl;
        return 0;
    }

    cout << "Lama Sewa (hari)                              : "; cin >> lama_sewa;
    if (lama_sewa <= 0 || lama_sewa > 14) {
        cout << endl << "DATA TIDAK VALID" << endl;
        return 0;
    }

    cout << "Status Member (Y/T)                           : "; cin >> status_member;
    if (status_member != 'Y' && status_member != 'T') {
        cout << endl << "DATA TIDAK VALID" << endl;
        return 0;
    }

    cout << "Mulai Sewa (H=Hari kerja, L=Akhir pekan/libur): "; cin >> kategori_hari_mulai_sewa;
    if (kategori_hari_mulai_sewa != 'H' && kategori_hari_mulai_sewa != 'L') {
        cout << endl << "DATA TIDAK VALID" << endl;
        return 0;
    }

    cout << "Asuransi Tambahan (Y/T)                       : "; cin >> asuransi_tambahan;
    if (asuransi_tambahan != 'Y' && asuransi_tambahan != 'T') {
        cout << endl << "DATA TIDAK VALID" << endl;
        return 0;
    }

    cout << "Jam Keterlambatan                             : "; cin >> jam_keterlambatan;
    if (jam_keterlambatan < 0) {
        cout << endl << "DATA TIDAK VALID" << endl;
        return 0;
    }

    // ===== TARIF DAN BIAYA DASAR =====
    switch (jenis_kendaraan) {
        case 1:
            nama_kendaraan = "Sepeda Motor";
            tarif_per_hari = 120000;
            break;
        case 2:
            nama_kendaraan = "Mobil";
            tarif_per_hari = 350000;
            break;
        case 3:
            nama_kendaraan = "Minibus";
            tarif_per_hari = 550000;
            break;
    }
    biaya_dasar = tarif_per_hari * lama_sewa;

    // ===== BIAYA TAMBAHAN =====
    // 1. Akhir pekan/libur: 10% dari biaya dasar
    if (kategori_hari_mulai_sewa == 'L') {
        biaya_akhir_pekan = biaya_dasar * 10 / 100;
    }
    // 2. Asuransi tambahan: 5% dari biaya dasar
    if (asuransi_tambahan == 'Y') {
        biaya_asuransi = biaya_dasar * 5 / 100;
    }
    // 3. Young-driver: usia 17-20 dan bukan minibus, 8% dari biaya dasar
    if (usia >= 17 && usia <= 20 && jenis_kendaraan != 3) {
        biaya_young_driver = biaya_dasar * 8 / 100;
    }
    // 4. Keterlambatan: persentase dari TARIF HARIAN, dicek dari batas tertinggi
    if (jam_keterlambatan > 6) {
        biaya_keterlambat = tarif_per_hari * 100 / 100;
    } else if (jam_keterlambatan > 3) {
        biaya_keterlambat = tarif_per_hari * 25 / 100;
    } else if (jam_keterlambatan >= 1) {
        biaya_keterlambat = tarif_per_hari * 10 / 100;
    }
    total_biaya_tambahan = biaya_akhir_pekan + biaya_asuransi + biaya_young_driver + biaya_keterlambat;

    // ===== DISKON =====
    if (status_member == 'Y' && lama_sewa >= 7) {
        persen_diskon = 15;
    }
    else if (status_member == 'Y' && lama_sewa >= 3 && lama_sewa <= 6) {
        persen_diskon = 10;
    }
    else if (status_member == 'Y' && lama_sewa >= 1 && lama_sewa <= 2) {
        persen_diskon = 5;
    }
    else if (status_member == 'T' && lama_sewa >= 10) {
        persen_diskon = 7;
    }
    nominal_diskon = biaya_dasar * persen_diskon / 100;

    // ===== DEPOSIT =====
    switch (jenis_kendaraan) {
        case 1:
            deposit_dasar = 300000;
            break;
        case 2:
            deposit_dasar = 1000000;
            break;
        case 3:
            deposit_dasar = 1500000;
            break;
    }
    deposit_akhir = deposit_dasar;
    // Nested if
    if (status_member == 'Y') {
        if (usia >= 25) {
            deposit_akhir = deposit_dasar * 80 / 100;    // dikurangi 20%
        } else {
            deposit_akhir = deposit_dasar * 90 / 100;    // dikurangi 10%
        }
    }

    // ===== SUBTOTAL DAN TOTAL PEMBAYARAN AWAL =====
    subtotal_sewa = biaya_dasar + total_biaya_tambahan - nominal_diskon;
    total_pembayaran_awal = subtotal_sewa + deposit_akhir;

    // ===== OUTPUT AKHIR =====
    cout << endl;
    cout << "=========================================================================" << endl;
    cout << "                          HASIL PERHITUNGAN SEWA" << endl;
    cout << "=========================================================================" << endl;
    cout << "Nama penyewa            : " << nama << endl;
    cout << "Status kelayakan        : LAYAK MENYEWA" << endl;
    cout << "Jenis kendaraan         : " << nama_kendaraan << endl;
    cout << "Lama sewa               : " << lama_sewa << " hari" << endl;
    cout << "Tarif dasar per hari    : Rp" << tarif_per_hari << endl;
    cout << "Biaya dasar             : Rp" << biaya_dasar << endl;
    cout << endl;
    cout << "--- Rincian Biaya Tambahan ---" << endl;
    cout << "Akhir pekan/libur       : Rp" << biaya_akhir_pekan << endl;
    cout << "Asuransi tambahan       : Rp" << biaya_asuransi << endl;
    cout << "Young-driver surcharge  : Rp" << biaya_young_driver << endl;
    cout << "Keterlambatan           : Rp" << biaya_keterlambat << endl;
    cout << "Total biaya tambahan    : Rp" << total_biaya_tambahan << endl;
    cout << endl;
    cout << "Diskon                  : " << persen_diskon << "% (Rp" << nominal_diskon << ")" << endl;
    cout << "Deposit dasar           : Rp" << deposit_dasar << endl;
    cout << "Deposit dibayar         : Rp" << deposit_akhir << endl;
    cout << endl;
    cout << "Subtotal sewa           : Rp" << subtotal_sewa << endl;
    cout << "TOTAL PEMBAYARAN AWAL   : Rp" << total_pembayaran_awal << endl;
    cout << endl;
    cout << "Alasan keputusan        : Memenuhi syarat usia, kepemilikan SIM, dan" << endl;
    cout << "                          ketentuan jenis kendaraan yang disewa." << endl;
    cout << "=========================================================================" << endl;

    return 0;
}
