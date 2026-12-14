#include "BookingHistory.h" // Menyertakan deklarasi kelas BookingHistory
#include <cctype>           // Menyertakan std::tolower dan std::toupper untuk pencocokan teks
#include <iomanip>          // Menyertakan std::setw, std::setfill, std::left untuk format tampilan
#include <iostream>         // Menyertakan iostream untuk mencetak tabel dan detail transaksi
#include <sstream>          // Menyertakan stringstream untuk membentuk kode booking

// Fungsi pembantu lokal untuk mengubah string menjadi huruf kecil agar pencarian tidak peka huruf besar/kecil
static std::string toLowerBookingText(const std::string& text) {
    std::string result = text; // Menyalin teks asli
    for (size_t i = 0; i < result.length(); i++) {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i]))); // Ubah ke huruf kecil
    }
    return result; // Mengembalikan teks huruf kecil
}

// Konstruktor default: mengatur jumlah transaksi tersimpan awal menjadi 0
BookingHistory::BookingHistory()
    : count(0) {} // Belum ada transaksi di dalam array

// Menyimpan transaksi yang berhasil diproses ke elemen berikutnya pada array
bool BookingHistory::addBooking(const Booking& booking) {
    if (isFull()) {   // Memeriksa apakah array sudah mencapai kapasitas maksimum
        return false; // Menolak penyimpanan jika array sudah penuh
    }

    records[count] = booking; // Menyalin data transaksi ke indeks count
    count++;                  // Menambah penghitung jumlah transaksi
    return true;              // Penyimpanan berhasil
}

// Menampilkan ringkasan seluruh transaksi yang berhasil dalam format tabel (read-only)
void BookingHistory::displayAllBookings() const {
    if (count == 0) { // Jika belum ada transaksi sama sekali
        std::cout << "Belum ada transaksi yang tercatat.\n"; // Menampilkan informasi kosong
        return; // Keluar dari fungsi
    }

    // Mencetak header tabel transaksi
    std::cout << "----------------------------------------------------------------------------------------\n";
    std::cout << std::left
              << std::setw(12) << "Kode"
              << std::setw(18) << "Customer"
              << std::setw(22) << "Film"
              << std::setw(12) << "Jam"
              << std::setw(8) << "Kursi"
              << std::setw(14) << "Total (Rp)"
              << std::setw(12) << "Status" << "\n";
    std::cout << "----------------------------------------------------------------------------------------\n";

    // Perulangan menelusuri setiap elemen array transaksi dari indeks 0 sampai count - 1
    for (int i = 0; i < count; i++) {
        std::cout << std::left
                  << std::setw(12) << records[i].bookingCode
                  << std::setw(18) << records[i].customerName
                  << std::setw(22) << records[i].movieTitle
                  << std::setw(12) << records[i].showTime
                  << std::setw(8) << records[i].seatCount
                  << std::setw(14) << records[i].totalPrice
                  << std::setw(12) << records[i].bookingStatus << "\n";
    }
    std::cout << "----------------------------------------------------------------------------------------\n";
    std::cout << "Total Transaksi Tercatat: " << count << " / " << MAX_BOOKINGS << "\n";
}

// Mencari transaksi berdasarkan kode booking (case-insensitive) dan mengembalikan const pointer
const Booking* BookingHistory::findBookingByCode(const std::string& code) const {
    std::string targetCode = toLowerBookingText(code); // Menyamakan huruf ke huruf kecil
    for (int i = 0; i < count; i++) {                  // Penelusuran linear pada array transaksi
        if (toLowerBookingText(records[i].bookingCode) == targetCode) { // Jika kode cocok
            return &(records[i]);                      // Mengembalikan pointer konstan (read-only)
        }
    }
    return nullptr; // Mengembalikan nullptr jika kode booking tidak ditemukan
}

// Menampilkan detail lengkap sebuah transaksi berdasarkan kode booking
bool BookingHistory::displayBookingDetail(const std::string& code) const {
    const Booking* found = findBookingByCode(code); // Mencari transaksi berdasarkan kode booking
    if (found == nullptr) {                         // Jika tidak ditemukan
        return false;                               // Mengembalikan false
    }

    // Mencetak rincian lengkap transaksi
    std::cout << "===========================================\n";
    std::cout << "           DETAIL TRANSAKSI                \n";
    std::cout << "===========================================\n";
    std::cout << "Kode Booking  : " << found->bookingCode << "\n";
    std::cout << "Nama Customer : " << found->customerName << "\n";
    std::cout << "ID Film       : " << found->movieId << "\n";
    std::cout << "Judul Film    : " << found->movieTitle << "\n";
    std::cout << "ID Jadwal     : " << found->showtimeId << "\n";
    std::cout << "Studio        : " << found->studioId << "\n";
    std::cout << "Tanggal       : " << found->showDate << "\n";
    std::cout << "Jam Tayang    : " << found->showTime << "\n";
    std::cout << "Kursi (" << found->seatCount << ")     : ";

    // Perulangan untuk mencetak seluruh label kursi yang dipesan dalam transaksi ini
    for (int i = 0; i < found->seatCount; i++) {
        std::cout << found->seats[i];        // Mencetak label kursi ke-i
        if (i < found->seatCount - 1) {      // Menambahkan koma pemisah jika bukan kursi terakhir
            std::cout << ", ";
        }
    }
    std::cout << "\n";
    std::cout << "Total Harga   : Rp " << found->totalPrice << "\n";
    std::cout << "Status        : " << found->bookingStatus << "\n";
    std::cout << "===========================================\n";

    return true; // Detail transaksi berhasil ditampilkan
}

// Menampilkan seluruh transaksi milik Customer tertentu berdasarkan nama (case-insensitive)
int BookingHistory::displayCustomerBookings(const std::string& customerName) const {
    if (count == 0) { // Jika belum ada transaksi sama sekali
        return 0;     // Tidak ada transaksi milik customer
    }

    std::string targetName = toLowerBookingText(customerName); // Ubah nama ke huruf kecil
    int matched = 0; // Penghitung jumlah transaksi milik customer

    for (int i = 0; i < count; i++) { // Menelusuri seluruh array riwayat transaksi
        if (toLowerBookingText(records[i].customerName) == targetName) { // Jika nama cocok
            if (matched == 0) { // Cetak header tabel hanya saat transaksi pertama ditemukan
                std::cout << "---------------------------------------------------------------------------------\n";
                std::cout << std::left
                          << std::setw(12) << "Kode"
                          << std::setw(24) << "Film"
                          << std::setw(14) << "Tanggal"
                          << std::setw(10) << "Jam"
                          << std::setw(14) << "Total (Rp)"
                          << std::setw(10) << "Status" << "\n";
                std::cout << "---------------------------------------------------------------------------------\n";
            }

            std::cout << std::left
                      << std::setw(12) << records[i].bookingCode
                      << std::setw(24) << records[i].movieTitle
                      << std::setw(14) << records[i].showDate
                      << std::setw(10) << records[i].showTime
                      << std::setw(14) << records[i].totalPrice
                      << std::setw(10) << records[i].bookingStatus << "\n";
            matched++; // Tambah jumlah transaksi yang cocok
        }
    }

    if (matched > 0) { // Tutup garis tabel jika ada hasil
        std::cout << "---------------------------------------------------------------------------------\n";
    }
    return matched; // Mengembalikan jumlah transaksi milik customer tersebut
}

// Memeriksa apakah ada transaksi berhasil yang menggunakan movieId tertentu
bool BookingHistory::hasBookingsForMovie(int movieId) const {
    for (int i = 0; i < count; i++) {       // Perulangan menelusuri array transaksi
        if (records[i].movieId == movieId) { // Jika ditemukan transaksi dengan ID film tersebut
            return true;                     // Mengembalikan true (film tidak boleh dihapus)
        }
    }
    return false; // Tidak ada transaksi untuk film tersebut
}

// Memeriksa apakah ada transaksi berhasil yang menggunakan showtimeId tertentu
bool BookingHistory::hasBookingsForShowtime(int showtimeId) const {
    for (int i = 0; i < count; i++) {             // Perulangan menelusuri array transaksi
        if (records[i].showtimeId == showtimeId) { // Jika ditemukan transaksi pada jadwal tersebut
            return true;                           // Mengembalikan true (jadwal tidak boleh diubah/dihapus)
        }
    }
    return false; // Tidak ada transaksi untuk jadwal tersebut
}

// Memeriksa apakah array riwayat transaksi sudah penuh
bool BookingHistory::isFull() const {
    return count >= MAX_BOOKINGS; // True jika count sudah mencapai batas maksimum
}

// Mengembalikan jumlah transaksi yang tersimpan
int BookingHistory::getCount() const {
    return count; // Mengembalikan nilai atribut count
}

// Mengembalikan kapasitas maksimum penyimpanan transaksi
int BookingHistory::getMaxCapacity() const {
    return MAX_BOOKINGS; // Mengembalikan konstanta MAX_BOOKINGS
}

// Menghasilkan kode booking unik berikutnya dengan format STX-0001, STX-0002, dst.
std::string BookingHistory::generateNextBookingCode() const {
    std::ostringstream oss; // Stream untuk memformat nomor urut dengan 4 digit nol di depan
    oss << "STX-" << std::setw(4) << std::setfill('0') << (count + 1); // Format: STX-0001
    return oss.str(); // Mengembalikan string kode booking yang dihasilkan
}
