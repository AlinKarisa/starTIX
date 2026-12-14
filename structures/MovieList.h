#ifndef MOVIELIST_H // Penjaga header agar MovieList.h tidak disertakan lebih dari sekali
#define MOVIELIST_H // Mendefinisikan makro MOVIELIST_H

#include <string>           // Menyertakan pustaka string untuk pencarian judul film
#include "../models/Movie.h" // Menyertakan struktur model Movie

// Node untuk Single Linked List yang menyimpan data satu film dan pointer ke node berikutnya
struct MovieNode {
    Movie data;      // Menyimpan objek data film
    MovieNode* next; // Pointer yang menunjuk ke node film berikutnya dalam linked list

    // Konstruktor node untuk menginisialisasi data film dan pointer next
    MovieNode(const Movie& movie)
        : data(movie),   // Menyalin data film ke dalam node
          next(nullptr) {} // Mengatur pointer next awal menjadi nullptr
};

// Kelas Single Linked List MovieList sebagai sumber utama penyimpanan katalog film
class MovieList {
private:
    MovieNode* head; // Pointer yang menunjuk ke node pertama dalam Single Linked List
    int count;       // Menyimpan jumlah total film yang tersimpan di dalam list

public:
    // Konstruktor default untuk membuat list film kosong
    MovieList();

    // Destruktor untuk membebaskan seluruh node yang dialokasikan di memori heap
    ~MovieList();

    // Menambahkan film baru ke akhir Single Linked List (menolak jika movieId sudah ada)
    bool insertMovie(const Movie& movie);

    // Menampilkan seluruh daftar film dalam format tabel sederhana
    void displayMovies() const;

    // Memperbarui informasi film berdasarkan movieId yang diberikan
    bool updateMovie(int movieId, const Movie& updatedMovie);

    // Menghapus node film berdasarkan movieId dari Single Linked List
    bool deleteMovie(int movieId);

    // Mencari film berdasarkan movieId dan mengembalikan pointer ke data Movie (nullptr jika tidak ada)
    Movie* findMovie(int movieId) const;

    // Mencari dan menampilkan film yang judulnya mengandung kata kunci tertentu (case-insensitive)
    int searchMoviesByTitle(const std::string& keyword) const;

    // Mengembalikan pointer head (digunakan oleh MovieBST untuk membangun ulang indeks pencarian)
    MovieNode* getHead() const;

    // Memeriksa apakah katalog film sedang kosong
    bool isEmpty() const;

    // Mengembalikan jumlah film dalam katalog
    int getCount() const;

    // Menghasilkan ID film baru berikutnya secara otomatis (ID terbesar + 1)
    int getNextMovieId() const;

    // Membebaskan seluruh memori node film dalam linked list
    void clear();
};

#endif // Akhir dari penjaga header MOVIELIST_H
