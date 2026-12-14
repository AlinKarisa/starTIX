#ifndef ADMINMENU_H // Penjaga header agar AdminMenu.h tidak disertakan berulang kali
#define ADMINMENU_H // Mendefinisikan makro ADMINMENU_H

#include "../structures/BookingHistory.h"    // Menyertakan BookingHistory (hanya diakses secara const/read-only)
#include "../structures/MovieBST.h"          // Menyertakan MovieBST agar tetap sinkron setelah edit katalog
#include "../structures/MovieList.h"         // Menyertakan MovieList untuk pengelolaan katalog film
#include "../structures/MovieShowtimeList.h" // Menyertakan MovieShowtimeList untuk pengelolaan jadwal tayang

// Namespace AdminMenu menampung seluruh menu dan fitur untuk Admin
// Penting: Parameter bookingHistory menggunakan 'const' agar Admin dijamin hanya punya akses BACA
namespace AdminMenu {
    // Menampilkan dan menjalankan loop Menu Admin
    void show(MovieList& movieList,
              MovieShowtimeList& showtimeList,
              MovieBST& movieBST,
              const BookingHistory& bookingHistory);
}

#endif // Akhir dari penjaga header ADMINMENU_H
