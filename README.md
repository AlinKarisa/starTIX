# 🎟️ starTIX: CINEMA TICKET BOOKING CLI
**Status:** ✅ Selesai (Finished) | **Bahasa:** C++17 | **Struktur Data:** ADT, Array & Pointer (`char**`), Single Linked List, Multiple Linked List, Queue (FIFO), Binary Search Tree (BST)

## 👥 Anggota Kelompok 👥
| No | Nama Anggota Kelompok | NIM |
| :---: | :--- | :--- |
| 1 | Alin Karisa Hizannah | 109082500010 |
| 2 | Tasyifa’ul Hana | 109082500212 |
| 3 | Fasa Yuwan Rabbani | 109082500081 |
| 4 | Naufal Bintang Pratama | 109082500096 |

---

## 📖 Deskripsi Proyek

### 🌙 Sinopsis
Antrean panjang di loket bioskop kampus malam itu terasa tidak biasa. Lampu lorong berkedip pelan, papan jadwal tayang berubah-ubah, dan setiap kursi yang dipilih seakan punya aturan mainnya sendiri. Di tengah kesibukan mengatur jadwal film dan memproses pesanan tiket, kamu harus memastikan tidak ada kursi ganda yang terpesan, antrean berjalan adil sesuai urutan, dan seluruh katalog film tetap tersinkronisasi.

**starTIX** adalah aplikasi pemesanan tiket bioskop berbasis **Command Line Interface (CLI)** yang dirancang untuk memenuhi tugas mata kuliah Struktur Data. Aplikasi ini memisahkan peran **Customer** dan **Admin** dalam satu alur program interaktif yang berjalan secara *in-memory* menggunakan *dummy data* tanpa database.

### 🎯 Tujuan Proyek
1. Menerapkan konsep struktur data menggunakan **C++17** secara terstruktur dan modular.
2. Mensimulasikan sistem pemesanan tiket bioskop mulai dari penelusuran katalog, pemilihan kursi, antrean transaksi, hingga pencatatan riwayat booking.
3. Memahami penerapan **ADT**, **Array & Pointer**, **Single Linked List**, **Multiple Linked List**, **Queue (FIFO)**, dan **Binary Search Tree (BST)** dalam satu studi kasus nyata.
4. Menerapkan hak akses yang jelas antara **Customer** dan **Admin**, termasuk pembatasan *read-only* pada data transaksi.

---

## 🎮 Fitur Utama

- **Menu Utama:** Pemilihan peran `1. Customer`, `2. Admin`, atau `0. Exit`.
- **Eksplorasi & Pencarian Film (`Customer`):** Melihat seluruh katalog film (`Explore Movies`), mencari film berdasarkan ID melalui `MovieBST` (`Search Movie`), melihat detail lengkap seperti sinopsis, genre, durasi, dan rating (`View Movie Details`), serta melihat jadwal tayang (`View Showtimes`).
- **Pemesanan Tiket & Validasi Kursi (`Book Movie Ticket`):** Memilih film dan jadwal, menampilkan denah kursi (`O` tersedia, `X` terpesan), membatasi jumlah kursi per transaksi (maksimal 5 kursi), menghitung total harga, mengonfirmasi pesanan, memasukkannya ke `BookingQueue` (FIFO), memvalidasi ulang seluruh kursi sebelum mengubah statusnya menjadi `Booked`, lalu menyimpannya ke `BookingHistory`.
- **Riwayat Pemesanan (`My Bookings`):** Menampilkan transaksi yang berhasil dilakukan oleh Customer selama sesi berjalan.
- **Manajemen Katalog Film (`Admin`):** Melihat, menambah, mengedit, dan menghapus film beserta jadwal tayang dengan validasi aturan bisnis (seperti larangan menghapus film yang sudah memiliki transaksi dan pembangunan ulang `MovieBST` setelah perubahan katalog).
- **Data Transaksi Read-Only (`Admin`):** Melihat seluruh transaksi berhasil, mencari transaksi berdasarkan kode booking, dan melihat detail transaksi—tanpa fitur mengubah, menghapus, atau membatalkan transaksi.

---

## 🛠️ Arsitektur Teknis (Struktur Data)

| Struktur Data | Implementasi | Kegunaan |
| :--- | :--- | :--- |
| **ADT** | `SeatMap` | Membungkus pengelolaan denah dan status kursi agar tidak diakses langsung oleh bagian program lain |
| **Array & Pointer** | Dynamic 2D Array (`char**`) | Menyimpan dan mengakses denah kursi (`O` / `X`) pada setiap jadwal tayang |
| **Single Linked List** | `MovieList` | Menyimpan katalog film sebagai sumber data utama (`insertMovie`, `displayMovies`, `updateMovie`, `deleteMovie`, `findMovie`) |
| **Multiple Linked List** | `MovieShowtimeList` | Menghubungkan setiap node film dengan daftar jadwal tayang miliknya (`addShowtime`, `displayShowtimes`, `updateShowtime`, `deleteShowtime`, `findShowtime`) |
| **Queue (FIFO)** | `BookingQueue` | Menampung pemesanan yang menunggu diproses secara *First In, First Out* (`enqueue`, `dequeue`, `isEmpty`, `displayQueue`) |
| **Binary Search Tree** | `MovieBST` | Berfungsi sebagai indeks pencarian film berdasarkan ID (`insert`, `search`, `delete`, `inorderTraversal`, `clearTree`) dan dibangun ulang saat katalog berubah |
| **Array** | `BookingHistory` | Menyimpan transaksi yang telah berhasil diproses dalam kapasitas maksimum selama sesi berjalan |

---

## 📂 Struktur File

```text
starTIX/
├── main.cpp
├── models/
│   ├── Movie.h
│   ├── Showtime.h
│   └── Booking.h
├── structures/
│   ├── SeatMap.h
│   ├── SeatMap.cpp
│   ├── MovieList.h
│   ├── MovieList.cpp
│   ├── BookingQueue.h
│   ├── BookingQueue.cpp
│   ├── MovieShowtimeList.h
│   ├── MovieShowtimeList.cpp
│   ├── MovieBST.h
│   ├── MovieBST.cpp
│   ├── BookingHistory.h
│   └── BookingHistory.cpp
├── menus/
│   ├── MainMenu.h
│   ├── MainMenu.cpp
│   ├── CustomerMenu.h
│   ├── CustomerMenu.cpp
│   ├── AdminMenu.h
│   └── AdminMenu.cpp
├── data/
│   ├── DummyData.h
│   └── DummyData.cpp
├── utils/
│   ├── ConsoleUI.h
│   ├── ConsoleUI.cpp
│   ├── InputHelper.h
│   └── InputHelper.cpp
├── docs/
│   └── flowchart.drawio
└── README.md
```

---

## 🚀 Cara Menjalankan

### Prasyarat
- Compiler **g++** yang mendukung standar **C++17**.
- Terminal / Command Prompt / PowerShell.

### 1. Kompilasi Program
Jalankan perintah berikut di direktori utama proyek **starTIX**:

```bash
g++ -std=c++17 main.cpp menus/*.cpp structures/*.cpp data/*.cpp utils/*.cpp -o startix
```

### 2. Jalankan Aplikasi
Pada Linux / macOS:

```bash
./startix
```

Pada Windows (Command Prompt / PowerShell):

```bash
.\startix.exe
```

---

## ⚠️ Batasan Proyek
- Data disimpan secara *in-memory* menggunakan *dummy data* dan hanya berlaku selama program berjalan.
- Tidak menggunakan database, GUI, sistem login/registrasi, pembayaran online, cetak tiket fisik, maupun fitur edit/hapus/pembatalan transaksi.
