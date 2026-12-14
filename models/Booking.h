#ifndef BOOKING_H // Penjaga header agar file tidak disertakan lebih dari sekali
#define BOOKING_H // Mendefinisikan makro BOOKING_H

#include <string> // Menyertakan pustaka string untuk menyimpan data teks transaksi

// Konstanta batas maksimum jumlah kursi yang dapat dipesan dalam satu transaksi
const int MAX_SEATS_PER_BOOKING = 5; // Maksimal 5 kursi per transaksi sesuai design.md

// Struktur Booking digunakan untuk menyimpan informasi satu transaksi pemesanan tiket
struct Booking {
    std::string bookingCode;                     // Menyimpan kode unik booking (contoh: STX-0001)
    std::string customerName;                    // Menyimpan nama pemesan (Customer)
    int movieId;                                 // Menyimpan ID film yang dipesan
    std::string movieTitle;                      // Menyimpan judul film saat transaksi dibuat
    int showtimeId;                              // Menyimpan ID jadwal tayang yang dipilih
    std::string studioId;                        // Menyimpan nama studio saat transaksi dibuat
    std::string showDate;                        // Menyimpan tanggal tayang saat transaksi dibuat
    std::string showTime;                        // Menyimpan jam tayang saat transaksi dibuat
    std::string seats[MAX_SEATS_PER_BOOKING];    // Array statis menyimpan daftar label kursi (misal A1)
    int seatRows[MAX_SEATS_PER_BOOKING];         // Array statis menyimpan indeks baris kursi terpilih
    int seatCols[MAX_SEATS_PER_BOOKING];         // Array statis menyimpan indeks kolom kursi terpilih
    int seatCount;                               // Menyimpan jumlah kursi yang dipesan
    int totalPrice;                              // Menyimpan total harga seluruh tiket
    std::string bookingStatus;                   // Menyimpan status transaksi (PENDING/CONFIRMED/REJECTED)

    // Konstruktor default untuk menginisialisasi seluruh atribut transaksi
    Booking()
        : bookingCode(""),          // Mengatur kode booking awal menjadi kosong
          customerName(""),         // Mengatur nama customer awal menjadi kosong
          movieId(0),               // Mengatur ID film awal menjadi 0
          movieTitle(""),           // Mengatur judul film awal menjadi kosong
          showtimeId(0),            // Mengatur ID jadwal awal menjadi 0
          studioId(""),             // Mengatur nama studio awal menjadi kosong
          showDate(""),             // Mengatur tanggal tayang awal menjadi kosong
          showTime(""),             // Mengatur jam tayang awal menjadi kosong
          seatCount(0),             // Mengatur jumlah kursi awal menjadi 0
          totalPrice(0),            // Mengatur total harga awal menjadi 0
          bookingStatus("PENDING") { // Mengatur status awal menjadi PENDING
        // Perulangan untuk mengosongkan seluruh elemen array kursi dan indeksnya
        for (int i = 0; i < MAX_SEATS_PER_BOOKING; i++) {
            seats[i] = "";    // Mengosongkan label kursi pada indeks ke-i
            seatRows[i] = -1; // Menandai indeks baris belum diisi
            seatCols[i] = -1; // Menandai indeks kolom belum diisi
        }
    }
};

#endif // Akhir dari penjaga header BOOKING_H
