#ifndef BOOKINGHISTORY_H // Penjaga header agar BookingHistory.h tidak disertakan berulang kali
#define BOOKINGHISTORY_H // Mendefinisikan makro BOOKINGHISTORY_H

#include <string>              // Menyertakan pustaka string untuk kode booking dan nama customer
#include "../models/Booking.h" // Menyertakan struktur model Booking

// Kelas BookingHistory berbasis Array untuk menyimpan seluruh transaksi yang berhasil diproses
// Catatan aturan bisnis: Tidak ada operasi edit, hapus, atau batalkan transaksi untuk menjaga integritas data
class BookingHistory {
private:
    static const int MAX_BOOKINGS = 100; // Kapasitas maksimum array riwayat transaksi
    Booking records[MAX_BOOKINGS];       // Array statis yang menyimpan transaksi berhasil
    int count;                           // Menyimpan jumlah transaksi yang telah tersimpan saat ini

public:
    // Konstruktor default untuk menginisialisasi riwayat transaksi kosong
    BookingHistory();

    // Menambahkan transaksi berhasil ke array (hanya dipanggil sistem setelah proses FIFO sukses)
    bool addBooking(const Booking& booking);

    // Menampilkan seluruh transaksi yang berhasil (digunakan Admin secara read-only)
    void displayAllBookings() const;

    // Mencari transaksi berdasarkan kode booking (read-only, mengembalikan const pointer)
    const Booking* findBookingByCode(const std::string& code) const;

    // Menampilkan detail lengkap satu transaksi berdasarkan kode booking
    bool displayBookingDetail(const std::string& code) const;

    // Menampilkan seluruh transaksi milik seorang Customer tertentu (atau semua transaksi sesi)
    int displayCustomerBookings(const std::string& customerName) const;

    // Memeriksa apakah suatu film sudah memiliki transaksi (aturan: film bertransaksi tidak boleh dihapus)
    bool hasBookingsForMovie(int movieId) const;

    // Memeriksa apakah suatu jadwal sudah memiliki transaksi (aturan: jadwal bertransaksi tidak boleh diubah/dihapus)
    bool hasBookingsForShowtime(int showtimeId) const;

    // Memeriksa apakah kapasitas array BookingHistory sudah penuh
    bool isFull() const;

    // Mengembalikan jumlah transaksi yang tersimpan saat ini
    int getCount() const;

    // Mengembalikan kapasitas maksimum array BookingHistory
    int getMaxCapacity() const;

    // Menghasilkan kode booking unik berikutnya (contoh: STX-0001, STX-0002, dst.)
    std::string generateNextBookingCode() const;
};

#endif // Akhir dari penjaga header BOOKINGHISTORY_H
