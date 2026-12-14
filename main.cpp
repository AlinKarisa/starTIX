#include <iostream>                         // Menyertakan iostream untuk pesan pembuka program
#include "data/DummyData.h"                 // Menyertakan fungsi pemuatan data awal (dummy data)
#include "menus/MainMenu.h"                 // Menyertakan Menu Utama aplikasi
#include "structures/BookingHistory.h"      // Menyertakan struktur data Array BookingHistory
#include "structures/BookingQueue.h"        // Menyertakan struktur data Queue FIFO BookingQueue
#include "structures/MovieBST.h"            // Menyertakan struktur data Binary Search Tree MovieBST
#include "structures/MovieList.h"           // Menyertakan struktur data Single Linked List MovieList
#include "structures/MovieShowtimeList.h"   // Menyertakan struktur data Multiple Linked List MovieShowtimeList

// Titik masuk utama (entry point) aplikasi CLI starTIX
int main() {
    // 1. Mendeklarasikan seluruh struktur data utama yang disimpan di memori selama sesi berjalan
    MovieList movieList;               // Single Linked List: sumber utama katalog film
    MovieShowtimeList showtimeList;    // Multiple Linked List: menghubungkan film dengan banyak jadwal & SeatMap
    MovieBST movieBST;                 // Binary Search Tree: indeks pencarian film berdasarkan ID
    BookingQueue bookingQueue;         // Queue (FIFO): antrean pemrosesan transaksi booking
    BookingHistory bookingHistory;     // Array: penyimpanan permanen transaksi berhasil selama sesi

    // 2. Memuat data dummy awal film, jadwal tayang, denah kursi, dan membangun MovieBST
    DummyData::loadInitialData(movieList, showtimeList, movieBST);

    // 3. Menampilkan sambutan awal aplikasi starTIX
    std::cout << "===========================================\n";
    std::cout << "   Selamat Datang di starTIX CLI Cinema    \n";
    std::cout << "===========================================\n";

    // 4. Menjalankan Menu Utama (Customer / Admin / Exit)
    MainMenu::run(movieList, showtimeList, movieBST, bookingQueue, bookingHistory);

    // 5. Saat fungsi main() berakhir, seluruh destruktor otomatis membebaskan memori dinamis:
    //    - MovieList::~MovieList() membebaskan semua MovieNode
    //    - MovieShowtimeList::~MovieShowtimeList() membebaskan semua parent, child, dan SeatMap (char**)
    //    - MovieBST::~MovieBST() membebaskan semua MovieBSTNode
    //    - BookingQueue::~BookingQueue() membebaskan semua BookingQueueNode
    return 0; // Mengembalikan 0 menandakan program berakhir dengan normal
}
