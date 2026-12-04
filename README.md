# UAS-StrukturData_Panadol

# UAS Praktikum Struktur Data - FastTrack Logistics

**Nama Kelompok:** Panado  
**KOM/LAB:** B / SD3 & SD4  

---

## Anggota Kelompok & Pembagian Tugas

| No | Nama Lengkap | NIM | Pembagian Tugas |
| :--- | :--- | :--- | :--- |
| 1 | Muhammad Fadlan Nasution | 251401017 | Fitur 2 (Hash Table Paket) & Fitur 4 (Manajemen Manifest & Riwayat Transaksi) |
| 2 | Addin Syahid Nugraha | 251401068 | Fitur 7 (Minimum Spanning Tree) & Integrasi Menu Utama (`main.cpp`) |
| 3 | Owen Liandra | 251401095 | Fitur 1 (Sorting) & Fitur 3 (Searching) |
| 4 | Ibnu Ad'ha Hasibuan | 251401116 | Fitur 5 (Traversal Graf BFS & DFS) & Fitur 6 (Shortest Path & Ongkir) |
---

## Deskripsi Program

**FastTrack Logistics** adalah aplikasi berbasis terminal (*Command Line Interface*) yang dikembangkan menggunakan bahasa **C++** untuk membantu operasional admin gudang perusahaan ekspedisi. Aplikasi ini menerapkan berbagai konsep struktur data dan algoritma untuk mengelola pengiriman paket serta pemetaan rute distribusi antarkota.

### Fitur Utama:
1. **Urutkan Daftar Paket (*Sorting*):** Mengurutkan daftar paket berdasarkan kategori (Elektronik, Dokumen, Pakaian, Makanan) maupun berdasarkan biaya pengiriman (termurah ke termahal dan sebaliknya).
2. **Pencarian Cepat ID Paket (*Hash Table*):** Menyimpan seluruh data paket ke dalam struktur *Hash Table* untuk pencarian detail paket secara instan menggunakan ID Paket / Nomor Resi.
3. **Pencarian Paket (*Searching*):** Mencari paket tertentu berdasarkan nama barang atau rentang biaya pengiriman menggunakan algoritma *Linear/Binary Search*.
4. **Manajemen Daftar Pengiriman & Riwayat Transaksi (*Array & Hash Table*):** Mengelola daftar muatan kurir (*manifest* untuk tambah/hapus paket), memproses pengiriman, serta melacak riwayat transaksi berdasarkan ID Transaksi.
5. **Simulasi Penelusuran Jaringan Cabang (*Graph Traversal - BFS & DFS*):** Menampilkan urutan kunjungan ke seluruh cabang/kota yang terhubung dari Gudang Pusat (Titik 0) menggunakan metode *Breadth-First Search* (BFS) dan *Depth-First Search* (DFS).
6. **Hitung Rute Terpendek & Ongkos Kirim (*Shortest Path*):** Menghitung jarak terpendek serta total ongkos kirim (tarif Rp 4.000/km) dari Gudang Pusat (Titik 0) menuju kota tujuan menggunakan algoritma jalur terpendek.
7. **Perencanaan Jalur Distribusi Utama (*Minimum Spanning Tree*):** Menentukan jalur koneksi minimum yang menghubungkan seluruh cabang (Titik 0–9) dengan total jarak dan biaya operasional paling efisien.

---

## Struktur Repository

```text
UAS-StrukturData_[NamaKelompok]/
├── README.md             # Dokumentasi proyek
├── main.cpp             # Program utama dan tampilan menu CLI
├── data_master.h        # Struct, inisialisasi 20 data paket, dan graf 10 titik (0-9)
├── fitur_hash.h         # Implementasi Hash Table (Fitur 2 & 4)
├── fitur_sort_search.h  # Implementasi Sorting dan Searching (Fitur 1 & 3)
├── fitur_graf.h         # Implementasi BFS, DFS, dan Shortest Path (Fitur 5 & 6)
└── fitur_mst.h          # Implementasi Minimum Spanning Tree (Fitur 7)
```

## Video Presentasi & Demonstrasi

Tonton penjelasan kode, pembagian tugas, dan demonstrasi lengkap aplikasi melalui tautan YouTube berikut:  
🔗 **[Tonton Video Presentasi Kelompok di YouTube]([Tempel Link YouTube Kalian Di Sini])**