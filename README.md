
# E-Commerce (BST & Multi Linked-List)

Program C++ sederhana untuk memodelkan manajemen data **pelanggan** dan **pesanan** pada sistem e-commerce menggunakan struktur data **Binary Search Tree (BST)** dan **Multi Linked-List (MLL)**.

## Struktur File

- `bst_pelanggan.h` / `bst_pelanggan.cpp` — Implementasi Binary Search Tree untuk mengelola data pelanggan.
- `mll_ecommerce.h` / `mll_ecommerce.cpp` — Implementasi Multi Linked-List untuk mengelola relasi pesanan.
- `main.cpp` — Program utama / antarmuka menu untuk menjalankan aplikasi.

## Cara Compile & Menjalankan

Pastikan compiler `g++` sudah terinstal di komputer, lalu jalankan perintah berikut di terminal dari dalam folder proyek:

```bash
g++ main.cpp bst_pelanggan.cpp mll_ecommerce.cpp -o ecommerce
