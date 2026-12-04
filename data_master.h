#ifndef DATA_MASTER_H
#define DATA_MASTER_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Struct Paket (Dipakai untuk Fitur 1, 2, 3, dan 4)
struct Paket {
    int id;
    string nama;
    string kategori;
    int biaya;
};

// Struct Edge Graf (Dipakai untuk Fitur 5, 6, dan 7)
struct Edge {
    int tujuan;
    int jarak;
};

vector<Paket> daftarPaket = {
    {101, "Laptop Kerja 14 Inch", "Elektronik", 45000},
    {102, "Monitor LED 24 Inch", "Elektronik", 65000},
    {103, "Keyboard Mechanical", "Elektronik", 25000},
    {104, "Powerbank 20.000 mAh", "Elektronik", 20000},
    {105, "Printer Inkjet", "Elektronik", 75000},
    {106, "Berkas Kontrak Kerja", "Dokumen", 15000},
    {107, "Ijazah & Transkrip", "Dokumen", 18000},
    {108, "Sertifikat Tanah", "Dokumen", 22000},
    {109, "Buku Katalog Produk", "Dokumen", 12000},
    {110, "Dokumen Pajak Tahunan", "Dokumen", 16000},
    {111, "Jaket Denim Tebal", "Pakaian", 28000},
    {112, "Sepatu Lari Olahraga", "Pakaian", 32000},
    {113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000},
    {114, "Tas Ransel Gunung", "Pakaian", 40000},
    {115, "Kaos Polos (1 Lusin)", "Pakaian", 35000},
    {116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000},
    {117, "Kue Kering Lebaran", "Makanan", 30000},
    {118, "Madu Hutan Murni", "Makanan", 26000},
    {119, "Keripik Pisang Cokelat", "Makanan", 14000},
    {120, "Rendang Kemasan Vakum", "Makanan", 28000}
};

vector<vector<Edge>> buatGraf() {
    vector<vector<Edge>> adj(10);
    auto tambahJalur = [&](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); 
    };

    tambahJalur(0, 1, 4); tambahJalur(0, 2, 6); tambahJalur(0, 3, 5);
    tambahJalur(1, 4, 7); tambahJalur(1, 5, 3);
    tambahJalur(2, 3, 2); tambahJalur(2, 5, 8);
    tambahJalur(3, 6, 4);
    tambahJalur(4, 5, 4);
    tambahJalur(5, 6, 6); tambahJalur(5, 8, 10);
    tambahJalur(6, 9, 3);
    tambahJalur(7, 8, 2);
    tambahJalur(8, 9, 6);

    tambahJalur(2, 6, 8);
    tambahJalur(3, 5, 6);
    tambahJalur(4, 7, 5); tambahJalur(4, 8, 9);
    tambahJalur(5, 7, 4); tambahJalur(5, 9, 10);

    return adj;
}

#endif