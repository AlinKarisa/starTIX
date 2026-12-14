#ifndef MAINMENU_H // Penjaga header agar MainMenu.h tidak disertakan berulang kali
#define MAINMENU_H // Mendefinisikan makro MAINMENU_H

#include "../structures/BookingHistory.h"    // Menyertakan BookingHistory
#include "../structures/BookingQueue.h"      // Menyertakan BookingQueue
#include "../structures/MovieBST.h"          // Menyertakan MovieBST
#include "../structures/MovieList.h"         // Menyertakan MovieList
#include "../structures/MovieShowtimeList.h" // Menyertakan MovieShowtimeList

// Namespace MainMenu mengelola tampilan dan alur Menu Utama aplikasi starTIX
namespace MainMenu {
    // Menjalankan loop Menu Utama (Customer, Admin, Exit)
    void run(MovieList& movieList,
             MovieShowtimeList& showtimeList,
             MovieBST& movieBST,
             BookingQueue& bookingQueue,
             BookingHistory& bookingHistory);
}

#endif // Akhir dari penjaga header MAINMENU_H
