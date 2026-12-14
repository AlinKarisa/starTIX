#ifndef BOOKINGQUEUE_H // Penjaga header agar BookingQueue.h tidak disertakan berulang kali
#define BOOKINGQUEUE_H // Mendefinisikan makro BOOKINGQUEUE_H

#include "../models/Booking.h" // Menyertakan struktur model Booking

// Node untuk Queue berbasis Linked List yang menampung satu transaksi pemesanan
struct BookingQueueNode {
    Booking data;           // Menyimpan data transaksi booking yang menunggu diproses
    BookingQueueNode* next; // Pointer yang menunjuk ke antrean berikutnya

    // Konstruktor node antrean
    BookingQueueNode(const Booking& booking)
        : data(booking), // Menyalin data booking ke node
          next(nullptr) {} // Mengatur pointer next awal menjadi nullptr
};

// Kelas Queue (FIFO - First In, First Out) untuk menampung dan memproses antrean booking
class BookingQueue {
private:
    BookingQueueNode* front; // Pointer yang menunjuk ke elemen terdepan antrean (pertama keluar)
    BookingQueueNode* rear;  // Pointer yang menunjuk ke elemen terbelakang antrean (terakhir masuk)
    int size;                // Menyimpan jumlah transaksi yang sedang berada dalam antrean

public:
    // Konstruktor default untuk membuat antrean kosong
    BookingQueue();

    // Destruktor untuk membebaskan seluruh node antrean yang masih tersisa
    ~BookingQueue();

    // Menambahkan transaksi booking baru ke bagian belakang antrean (Enqueue)
    void enqueue(const Booking& booking);

    // Mengeluarkan transaksi paling depan dari antrean sesuai prinsip FIFO (Dequeue)
    bool dequeue(Booking& outBooking);

    // Memeriksa apakah antrean sedang kosong
    bool isEmpty() const;

    // Menampilkan daftar seluruh transaksi yang sedang menunggu di dalam antrean
    void displayQueue() const;

    // Mengembalikan jumlah transaksi dalam antrean saat ini
    int getSize() const;

    // Membebaskan seluruh memori node di dalam antrean
    void clear();
};

#endif // Akhir dari penjaga header BOOKINGQUEUE_H
