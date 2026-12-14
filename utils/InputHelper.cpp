#include "InputHelper.h" // Menyertakan deklarasi fungsi InputHelper
#include <cctype>        // Menyertakan std::tolower dan std::isdigit
#include <iostream>      // Menyertakan iostream untuk membaca input dari std::cin
#include <limits>        // Menyertakan batas numerik jika diperlukan

namespace InputHelper {

// Menghapus karakter spasi, tab, dan carriage return di awal dan akhir string
std::string trim(const std::string& text) {
    size_t start = 0; // Indeks karakter pertama bukan spasi
    while (start < text.length() &&
           (text[start] == ' ' || text[start] == '\t' || text[start] == '\r' || text[start] == '\n')) {
        start++; // Maju melewati spasi di awal
    }

    if (start >= text.length()) { // Jika seluruh string hanya berisi spasi
        return "";                // Mengembalikan string kosong
    }

    size_t end = text.length() - 1; // Indeks karakter terakhir bukan spasi
    while (end > start &&
           (text[end] == ' ' || text[end] == '\t' || text[end] == '\r' || text[end] == '\n')) {
        end--; // Mundur melewati spasi di akhir
    }

    return text.substr(start, end - start + 1); // Mengambil potongan string yang sudah bersih
}

// Membaca bilangan bulat yang valid dalam rentang minVal hingga maxVal
int readInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) { // Perulangan terus meminta input hingga pengguna memasukkan angka yang valid
        std::cout << prompt; // Menampilkan teks pertanyaan input
        std::string line;    // Variabel menampung baris input pengguna

        if (!std::getline(std::cin, line)) { // Jika input stream berakhir (EOF)
            return minVal;                   // Kembalikan nilai minimum sebagai fallback aman
        }

        std::string cleaned = trim(line); // Bersihkan spasi di awal/akhir
        if (cleaned.empty()) {            // Jika pengguna hanya menekan Enter
            std::cout << "[ERROR] Input tidak boleh kosong. Masukkan angka ("
                      << minVal << " - " << maxVal << ").\n";
            continue; // Ulangi permintaan input
        }

        // Memeriksa apakah seluruh karakter adalah digit angka (boleh diawali tanda minus)
        bool isValidNumber = true; // Penanda keabsahan format angka
        size_t idx = 0;            // Indeks karakter yang sedang diperiksa
        if (cleaned[0] == '-' && cleaned.length() > 1) { // Membolehkan tanda negatif jika ada digit
            idx = 1; // Mulai pengecekan digit dari indeks ke-1
        }
        for (; idx < cleaned.length(); idx++) {
            if (!std::isdigit(static_cast<unsigned char>(cleaned[idx]))) { // Jika bukan digit
                isValidNumber = false; // Tandai tidak valid
                break;                 // Hentikan perulangan
            }
        }

        if (!isValidNumber) { // Jika format bukan bilangan bulat
            std::cout << "[ERROR] Input harus berupa angka bulat yang valid.\n";
            continue; // Ulangi permintaan input
        }

        try {
            int value = std::stoi(cleaned);           // Mengonversi string angka menjadi integer
            if (value < minVal || value > maxVal) {   // Memeriksa apakah nilai di dalam rentang
                std::cout << "[ERROR] Nilai harus berada di antara "
                          << minVal << " dan " << maxVal << ".\n";
                continue; // Ulangi permintaan input
            }
            return value; // Mengembalikan angka yang sudah valid
        } catch (...) {   // Menangkap kasus angka terlalu besar (out_of_range)
            std::cout << "[ERROR] Angka di luar batas yang didukung.\n";
        }
    }
}

// Membaca satu baris teks tidak kosong dari pengguna
std::string readNonEmptyLine(const std::string& prompt) {
    while (true) { // Perulangan sampai pengguna memasukkan teks yang tidak kosong
        std::cout << prompt; // Menampilkan teks pertanyaan
        std::string line;    // Menampung baris input

        if (!std::getline(std::cin, line)) { // Jika stream berakhir (EOF)
            return "";                       // Kembalikan string kosong
        }

        std::string cleaned = trim(line); // Hapus spasi di pinggir teks
        if (cleaned.empty()) {            // Jika teks kosong
            std::cout << "[ERROR] Input tidak boleh kosong.\n"; // Tampilkan pesan error
            continue; // Minta input ulang
        }
        return cleaned; // Mengembalikan teks yang valid
    }
}

// Membaca satu baris teks yang boleh dibiarkan kosong
std::string readOptionalLine(const std::string& prompt) {
    std::cout << prompt; // Menampilkan teks pertanyaan
    std::string line;    // Menampung baris input
    if (!std::getline(std::cin, line)) { // Jika EOF
        return "";                       // Kembalikan string kosong
    }
    return trim(line); // Mengembalikan teks yang telah dirapikan
}

// Membaca konfirmasi Ya/Tidak dari pengguna (menerima y/ya/n/tidak)
bool readYesNo(const std::string& prompt) {
    while (true) { // Perulangan sampai jawaban y atau n valid
        std::cout << prompt; // Menampilkan pertanyaan konfirmasi
        std::string line;    // Menampung baris jawaban

        if (!std::getline(std::cin, line)) { // Jika EOF
            return false;                    // Anggap jawaban Tidak
        }

        std::string cleaned = trim(line); // Merapikan spasi
        for (size_t i = 0; i < cleaned.length(); i++) {
            cleaned[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(cleaned[i]))); // Huruf kecil
        }

        if (cleaned == "y" || cleaned == "ya") {     // Jika pengguna menjawab Ya
            return true;                             // Kembalikan true
        }
        if (cleaned == "n" || cleaned == "tidak") {  // Jika pengguna menjawab Tidak
            return false;                            // Kembalikan false
        }

        std::cout << "[ERROR] Masukkan 'y' untuk Ya atau 'n' untuk Tidak.\n"; // Pesan kesalahan
    }
}

} // Akhir namespace InputHelper
