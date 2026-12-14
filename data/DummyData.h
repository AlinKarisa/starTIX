#ifndef DUMMYDATA_H // Penjaga header agar DummyData.h tidak disertakan berulang kali
#define DUMMYDATA_H // Mendefinisikan makro DUMMYDATA_H

#include "../structures/MovieBST.h"          // Menyertakan MovieBST untuk membangun indeks awal
#include "../structures/MovieList.h"         // Menyertakan MovieList untuk mengisi katalog film awal
#include "../structures/MovieShowtimeList.h" // Menyertakan MovieShowtimeList untuk jadwal tayang awal

// Namespace DummyData menyediakan fungsi untuk memuat data awal film, jadwal, dan kursi
namespace DummyData {
    // Mengisi katalog film awal, jadwal tayang beserta SeatMap-nya, dan membangun indeks MovieBST
    void loadInitialData(MovieList& movieList,
                         MovieShowtimeList& showtimeList,
                         MovieBST& movieBST);
}

#endif // Akhir dari penjaga header DUMMYDATA_H
