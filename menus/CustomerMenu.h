#ifndef CUSTOMERMENU_H // Penjaga header agar CustomerMenu.h tidak disertakan berulang kali
#define CUSTOMERMENU_H // Mendefinisikan makro CUSTOMERMENU_H

#include "../structures/BookingHistory.h"    // Menyertakan BookingHistory untuk riwayat & penyimpanan transaksi
#include "../structures/BookingQueue.h"      // Menyertakan BookingQueue untuk antrean FIFO booking
#include "../structures/MovieBST.h"          // Menyertakan MovieBST untuk pencarian film berdasarkan ID
#include "../structures/MovieList.h"         // Menyertakan MovieList untuk katalog film
#include "../structures/MovieShowtimeList.h" // Menyertakan MovieShowtimeList untuk jadwal tayang

// Namespace CustomerMenu menampung seluruh tampilan dan logika fitur untuk pengguna Customer
namespace CustomerMenu {
    // Menampilkan dan menjalankan loop Menu Customer
    void show(MovieList& movieList,
              MovieShowtimeList& showtimeList,
              MovieBST& movieBST,
              BookingQueue& bookingQueue,
              BookingHistory& bookingHistory);

    // Memproses seluruh transaksi yang ada di BookingQueue menggunakan prinsip FIFO
    void processBookingQueue(BookingQueue& bookingQueue,
                             MovieShowtimeList& showtimeList,
                             BookingHistory& bookingHistory);
}

#endif // Akhir dari penjaga header CUSTOMERMENU_H
