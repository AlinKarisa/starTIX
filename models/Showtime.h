#ifndef SHOWTIME_H // Penjaga header agar file tidak disertakan lebih dari sekali
#define SHOWTIME_H // Mendefinisikan makro SHOWTIME_H

#include <string>                 // Menyertakan pustaka string untuk menyimpan teks
#include "../structures/SeatMap.h" // Menyertakan ADT SeatMap untuk denah kursi jadwal

// Struktur Showtime digunakan untuk menyimpan informasi satu jadwal tayang film
struct Showtime {
    int showtimeId;        // Menyimpan ID unik jadwal tayang
    int movieId;           // Menyimpan ID film yang ditayangkan pada jadwal ini
    std::string studioId;  // Menyimpan nama atau nomor studio (contoh: Studio 1)
    std::string date;      // Menyimpan tanggal tayang (contoh: 2026-12-15)
    std::string time;      // Menyimpan jam tayang (contoh: 10:00)
    int ticketPrice;       // Menyimpan harga satu tiket dalam rupiah
    SeatMap seatMap;       // Menyimpan objek ADT SeatMap khusus untuk jadwal ini

    // Konstruktor default untuk menginisialisasi jadwal kosong
    Showtime()
        : showtimeId(0),   // Mengatur ID jadwal awal menjadi 0
          movieId(0),      // Mengatur ID film awal menjadi 0
          studioId(""),    // Mengatur studio awal menjadi kosong
          date(""),        // Mengatur tanggal awal menjadi kosong
          time(""),        // Mengatur jam awal menjadi kosong
          ticketPrice(0),  // Mengatur harga tiket awal menjadi 0
          seatMap() {}     // Menginisialisasi SeatMap kosong

    // Konstruktor berparameter untuk membuat jadwal lengkap beserta denah kursinya
    Showtime(int sId,                     // Parameter ID unik jadwal tayang
             int mId,                     // Parameter ID film terkait
             const std::string& studio,   // Parameter nama studio
             const std::string& d,        // Parameter tanggal tayang
             const std::string& t,        // Parameter jam tayang
             int price,                   // Parameter harga tiket per kursi
             int seatRows = 4,            // Parameter jumlah baris kursi (default 4)
             int seatCols = 5)            // Parameter jumlah kolom kursi (default 5)
        : showtimeId(sId),                // Menyalin ID jadwal
          movieId(mId),                   // Menyalin ID film
          studioId(studio),               // Menyalin nama studio
          date(d),                        // Menyalin tanggal tayang
          time(t),                        // Menyalin jam tayang
          ticketPrice(price),             // Menyalin harga tiket
          seatMap() {                     // Menginisialisasi SeatMap sebelum dialokasikan
        seatMap.initializeSeats(seatRows, seatCols); // Mengalokasikan denah kursi 2D dinamis
    }
};

#endif // Akhir dari penjaga header SHOWTIME_H
