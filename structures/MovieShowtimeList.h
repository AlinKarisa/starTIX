#ifndef MOVIESHOWTIMELIST_H // Penjaga header agar MovieShowtimeList.h tidak disertakan berulang kali
#define MOVIESHOWTIMELIST_H // Mendefinisikan makro MOVIESHOWTIMELIST_H

#include <string>               // Menyertakan pustaka string untuk atribut jadwal
#include "../models/Showtime.h" // Menyertakan struktur model Showtime

// Node Child pada Multiple Linked List: menyimpan satu jadwal tayang milik suatu film
struct ShowtimeNode {
    Showtime data;      // Menyimpan objek data jadwal tayang beserta SeatMap miliknya
    ShowtimeNode* next; // Pointer yang menunjuk ke jadwal tayang berikutnya untuk film yang sama

    // Konstruktor node jadwal tayang
    ShowtimeNode(const Showtime& showtime)
        : data(showtime), // Menyalin data Showtime (deep copy SeatMap otomatis berjalan)
          next(nullptr) {} // Mengatur pointer next awal menjadi nullptr
};

// Node Parent pada Multiple Linked List: merepresentasikan satu film beserta pointer ke daftar jadwalnya
struct MovieShowtimeParentNode {
    int movieId;                         // Menyimpan ID film pemilik daftar jadwal
    ShowtimeNode* firstShowtime;         // Pointer menuju node jadwal pertama milik film ini (child list)
    MovieShowtimeParentNode* nextParent; // Pointer menuju node film berikutnya (parent list)

    // Konstruktor node parent film
    MovieShowtimeParentNode(int mId)
        : movieId(mId),             // Menyimpan ID film
          firstShowtime(nullptr),   // Awalnya film belum memiliki jadwal tayang
          nextParent(nullptr) {}    // Pointer parent berikutnya awal adalah nullptr
};

// Kelas Multiple Linked List untuk menghubungkan setiap film (parent) dengan banyak jadwal tayang (child)
class MovieShowtimeList {
private:
    MovieShowtimeParentNode* headParent; // Pointer ke node parent pertama

    // Fungsi pembantu internal untuk mencari node parent berdasarkan movieId
    MovieShowtimeParentNode* findParent(int movieId) const;

    // Fungsi pembantu internal untuk mencari atau membuat node parent baru jika belum ada
    MovieShowtimeParentNode* getOrCreateParent(int movieId);

public:
    // Konstruktor default untuk membuat Multiple Linked List kosong
    MovieShowtimeList();

    // Destruktor untuk membebaskan seluruh node parent dan seluruh node child jadwal tayang
    ~MovieShowtimeList();

    // Menambahkan jadwal tayang baru ke daftar jadwal milik movieId tertentu
    bool addShowtime(int movieId, const Showtime& showtime);

    // Menampilkan seluruh jadwal tayang milik suatu film berdasarkan movieId
    void displayShowtimes(int movieId) const;

    // Memperbarui informasi jadwal tayang (studio, tanggal, jam, harga) berdasarkan showtimeId
    bool updateShowtime(int showtimeId,
                        const std::string& studioId,
                        const std::string& date,
                        const std::string& time,
                        int ticketPrice);

    // Menghapus satu jadwal tayang berdasarkan showtimeId
    bool deleteShowtime(int showtimeId);

    // Menghapus seluruh jadwal tayang dan node parent milik film tertentu (saat film dihapus)
    void deleteAllShowtimesForMovie(int movieId);

    // Mencari jadwal tayang berdasarkan showtimeId di seluruh film
    Showtime* findShowtime(int showtimeId);

    // Mencari jadwal tayang berdasarkan movieId dan showtimeId tertentu
    Showtime* findShowtimeByMovie(int movieId, int showtimeId);

    // Memeriksa apakah suatu film memiliki minimal satu jadwal tayang
    bool hasShowtimes(int movieId) const;

    // Menghasilkan ID jadwal tayang baru yang unik (ID terbesar + 1)
    int getNextShowtimeId() const;

    // Membebaskan seluruh node parent dan child di memori heap
    void clear();
};

#endif // Akhir dari penjaga header MOVIESHOWTIMELIST_H
