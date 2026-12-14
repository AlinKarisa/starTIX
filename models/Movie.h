#ifndef MOVIE_H // Penjaga header agar file tidak disertakan lebih dari sekali
#define MOVIE_H // Mendefinisikan makro MOVIE_H

#include <string> // Menyertakan pustaka string untuk menyimpan teks

// Struktur Movie digunakan untuk menyimpan seluruh informasi sebuah film
struct Movie {
    int movieId;          // Menyimpan ID unik dari film
    std::string title;    // Menyimpan judul film
    std::string genre;    // Menyimpan genre atau kategori film
    int duration;         // Menyimpan durasi film dalam satuan menit
    std::string rating;   // Menyimpan klasifikasi usia atau rating film
    std::string synopsis; // Menyimpan ringkasan cerita (sinopsis) film

    // Konstruktor default untuk menginisialisasi nilai awal atribut film
    Movie()
        : movieId(0),         // Mengatur ID film awal menjadi 0
          title(""),          // Mengatur judul awal menjadi string kosong
          genre(""),          // Mengatur genre awal menjadi string kosong
          duration(0),        // Mengatur durasi awal menjadi 0 menit
          rating(""),         // Mengatur rating awal menjadi string kosong
          synopsis("") {}     // Mengatur sinopsis awal menjadi string kosong

    // Konstruktor berparameter untuk memudahkan pembuatan objek Movie lengkap
    Movie(int id,                      // Parameter ID unik film
          const std::string& t,        // Parameter judul film
          const std::string& g,        // Parameter genre film
          int dur,                     // Parameter durasi film dalam menit
          const std::string& rat,      // Parameter rating film
          const std::string& syn)      // Parameter sinopsis film
        : movieId(id),                 // Menyalin parameter id ke atribut movieId
          title(t),                    // Menyalin parameter judul ke atribut title
          genre(g),                    // Menyalin parameter genre ke atribut genre
          duration(dur),               // Menyalin parameter durasi ke atribut duration
          rating(rat),                 // Menyalin parameter rating ke atribut rating
          synopsis(syn) {}             // Menyalin parameter sinopsis ke atribut synopsis
};

#endif // Akhir dari penjaga header MOVIE_H
