#include <iostream>
#include <limits>
#include "data_master.h"
#include "fitur_hash.h"
#include "fitur_sort_search.h"
#include "fitur_graf.h"
#include "fitur_mst.h"

using namespace std;

int main() {
    int pilihan = -1;

    while (pilihan != 0) {
        system("cls");
        cout << "\n===== FASTTRACK LOGISTICS =====\n";
        cout << "1. Urutkan Daftar Paket (Sorting)\n";
        cout << "2. Cari Paket Berdasarkan ID (Hash)\n";
        cout << "3. Cari Paket Berdasarkan Nama / Kategori / Biaya (Searching)\n";
        cout << "4. Manajemen Pengiriman & Riwayat Transaksi\n";
        cout << "5. Simulasi Penelusuran Jaringan Cabang (BFS & DFS)\n";
        cout << "6. Hitung Rute Terpendek & Ongkos Kirim\n";
        cout << "7. Perencanaan Jalur Distribusi Utama (MST)\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {                                // input bukan angka
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[!] Input harus berupa angka.\n";
            pilihan = -1;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');    // buang sisa baris

        switch (pilihan) {
            case 1: menuSorting(daftarPaket);    break;
            case 2: fiturCariPaketHash();        break;
            case 3: menuSearching(daftarPaket);  break;
            case 4: fiturManajemenPengiriman();  break;
            case 5: fiturPenelusuranJaringan();  break;
            case 6: fiturOngkosKirim();          break;
            case 7: hitungMST(buatGraf());       break;
            case 0: cout << "Terima kasih.\n";   break;
            default: cout << "[!] Pilihan tidak valid.\n";
        }
        system("pause");
    }

    return 0;
}
