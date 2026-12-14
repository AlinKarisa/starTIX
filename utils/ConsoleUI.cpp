#include "ConsoleUI.h" // Menyertakan deklarasi fungsi ConsoleUI
#include <iostream>    // Menyertakan iostream untuk mencetak ke layar terminal
#include <string>      // Menyertakan string untuk membaca baris tombol Enter

namespace ConsoleUI {

// Mencetak header bagian dengan format rapi
void printHeader(const std::string& title) {
    std::cout << "\n========== " << title << " ==========\n"; // Menampilkan judul diapit tanda '='
}

// Mencetak garis pemisah horizontal
void printSeparator() {
    std::cout << "-------------------------------------------\n"; // Menampilkan garis pemisah
}

// Mencetak pesan sukses dengan label [OK]
void printSuccess(const std::string& message) {
    std::cout << "[OK] " << message << "\n"; // Menampilkan pesan sukses
}

// Mencetak pesan kesalahan dengan label [ERROR]
void printError(const std::string& message) {
    std::cout << "[ERROR] " << message << "\n"; // Menampilkan pesan kesalahan
}

// Mencetak pesan informasi dengan label [INFO]
void printInfo(const std::string& message) {
    std::cout << "[INFO] " << message << "\n"; // Menampilkan pesan informasi
}

// Menjeda layar agar pengguna sempat membaca output sebelum kembali ke menu
void pauseScreen() {
    std::cout << "\nTekan Enter untuk melanjutkan..."; // Menampilkan instruksi ke pengguna
    std::string dummy;                                  // Variabel sementara untuk menampung baris Enter
    std::getline(std::cin, dummy);                      // Membaca satu baris hingga tombol Enter ditekan
}

} // Akhir namespace ConsoleUI
