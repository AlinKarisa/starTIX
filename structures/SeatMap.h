#ifndef SEATMAP_H // Penjaga header agar SeatMap.h tidak disertakan berulang kali
#define SEATMAP_H // Mendefinisikan makro SEATMAP_H

#include <string> // Menyertakan pustaka string untuk pengolahan label kursi

// Kelas ADT SeatMap untuk mengelola denah kursi menggunakan dynamic 2D array (char**)
class SeatMap {
private:
    char** seats; // Pointer ke array pointer (dynamic 2D array) untuk status setiap kursi ('O' atau 'X')
    int rows;     // Menyimpan jumlah baris pada denah kursi
    int cols;     // Menyimpan jumlah kolom pada denah kursi

    // Fungsi pembantu internal untuk menyalin seluruh isi denah kursi dari objek SeatMap lain
    void copyFrom(const SeatMap& other);

public:
    // Konstruktor default yang menginisialisasi pointer seats menjadi nullptr
    SeatMap();

    // Copy constructor agar penyalinan objek SeatMap melakukan deep copy (bukan shallow copy)
    SeatMap(const SeatMap& other);

    // Copy assignment operator agar penugasan objek SeatMap aman dari memory leak dan double free
    SeatMap& operator=(const SeatMap& other);

    // Destruktor yang otomatis membebaskan seluruh memori dynamic 2D array
    ~SeatMap();

    // Mengalokasikan memori 2D dinamis dan mengisi semua kursi dengan status 'O' (Available)
    void initializeSeats(int numRows, int numCols);

    // Menampilkan denah kursi ke layar terminal lengkap dengan label baris dan kolom
    void displaySeats() const;

    // Memeriksa apakah kursi pada indeks baris dan kolom tertentu valid dan masih tersedia ('O')
    bool isSeatAvailable(int row, int col) const;

    // Memvalidasi ulang semua kursi lalu menandainya sebagai 'X' (Booked) secara atomik
    bool reserveSeats(const int rowsIdx[], const int colsIdx[], int count);

    // Membebaskan seluruh memori dynamic 2D array yang telah dialokasikan
    void releaseResources();

    // Mengubah input label kursi (seperti "A1" atau "1A") menjadi indeks baris dan kolom (0-based)
    bool parseSeatLabel(const std::string& label, int& rowOut, int& colOut) const;

    // Mengubah indeks baris dan kolom (0-based) menjadi label kursi standar (contoh: "A1")
    std::string formatSeatLabel(int row, int col) const;

    // Mengembalikan jumlah baris kursi
    int getRows() const;

    // Mengembalikan jumlah kolom kursi
    int getCols() const;

    // Menghitung jumlah kursi yang masih tersedia ('O')
    int countAvailableSeats() const;
};

#endif // Akhir dari penjaga header SEATMAP_H
