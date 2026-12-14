#ifndef CONSOLEUI_H // Penjaga header agar ConsoleUI.h tidak disertakan berulang kali
#define CONSOLEUI_H // Mendefinisikan makro CONSOLEUI_H

#include <string> // Menyertakan pustaka string untuk judul dan pesan tampilan

// Namespace ConsoleUI menyediakan fungsi-fungsi pembantu tampilan CLI yang konsisten
namespace ConsoleUI {
    // Menampilkan header judul bagian dengan garis pemisah di atas dan bawah
    void printHeader(const std::string& title);

    // Menampilkan garis pemisah horizontal sederhana
    void printSeparator();

    // Menampilkan pesan status berhasil dengan awalan [OK]
    void printSuccess(const std::string& message);

    // Menampilkan pesan kesalahan dengan awalan [ERROR]
    void printError(const std::string& message);

    // Menampilkan pesan informasi umum dengan awalan [INFO]
    void printInfo(const std::string& message);

    // Menjeda program sampai pengguna menekan tombol Enter
    void pauseScreen();
}

#endif // Akhir dari penjaga header CONSOLEUI_H
