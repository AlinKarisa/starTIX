#include "MainMenu.h"          // Menyertakan deklarasi MainMenu
#include "AdminMenu.h"         // Menyertakan Menu Admin
#include "CustomerMenu.h"      // Menyertakan Menu Customer
#include "../utils/ConsoleUI.h" // Menyertakan utilitas tampilan CLI
#include "../utils/InputHelper.h" // Menyertakan utilitas pembacaan input
#include <iostream>             // Menyertakan pustaka iostream untuk output terminal

namespace MainMenu {

// Menampilkan dan menjalankan loop Menu Utama sesuai PRD.md bagian 4.1
void run(MovieList& movieList,
         MovieShowtimeList& showtimeList,
         MovieBST& movieBST,
         BookingQueue& bookingQueue,
         BookingHistory& bookingHistory) {
    int choice = -1; // Variabel penyimpan pilihan pengguna pada Menu Utama

    while (choice != 0) { // Terus berjalan hingga pengguna memilih 0 (Exit)
        ConsoleUI::printHeader("starTIX");
        std::cout << "1. Customer\n";
        std::cout << "2. Admin\n";
        std::cout << "0. Exit\n";

        choice = InputHelper::readInt("Pilih menu: ", 0, 2); // Membaca input pilihan menu

        switch (choice) { // Mengarahkan pengguna ke menu sesuai peran yang dipilih
            case 1:
                // Membuka Menu Customer dengan akses ke seluruh struktur data yang dibutuhkan
                CustomerMenu::show(movieList, showtimeList, movieBST, bookingQueue, bookingHistory);
                break;
            case 2:
                // Membuka Menu Admin (bookingHistory dikirim sebagai const / read-only)
                AdminMenu::show(movieList, showtimeList, movieBST, bookingHistory);
                break;
            case 0:
                // Menampilkan pesan perpisahan sebelum keluar dari program
                ConsoleUI::printInfo("Terima kasih telah menggunakan starTIX. Sampai jumpa!");
                break;
            default:
                ConsoleUI::printError("Pilihan tidak valid.");
                break;
        }
    }
}

} // Akhir namespace MainMenu
