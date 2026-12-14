#include "MovieShowtimeList.h" // Menyertakan file header MovieShowtimeList
#include <iomanip>             // Menyertakan std::setw dan std::left untuk tabel jadwal
#include <iostream>            // Menyertakan pustaka iostream untuk menampilkan jadwal

// Konstruktor default: menginisialisasi headParent menjadi nullptr
MovieShowtimeList::MovieShowtimeList()
    : headParent(nullptr) {} // Awalnya belum ada node parent film

// Destruktor: membebaskan seluruh node child dan node parent
MovieShowtimeList::~MovieShowtimeList() {
    clear(); // Memanggil clear() untuk membersihkan seluruh alokasi memori
}

// Mencari node parent berdasarkan movieId di dalam parent list
MovieShowtimeParentNode* MovieShowtimeList::findParent(int movieId) const {
    MovieShowtimeParentNode* current = headParent; // Mulai penelusuran dari parent pertama
    while (current != nullptr) {                   // Selama belum mencapai akhir parent list
        if (current->movieId == movieId) {         // Jika ID film cocok
            return current;                        // Mengembalikan alamat node parent
        }
        current = current->nextParent;             // Pindah ke parent berikutnya
    }
    return nullptr; // Mengembalikan nullptr jika parent untuk film ini belum ada
}

// Mencari node parent untuk movieId, atau membuat node parent baru jika belum tersedia
MovieShowtimeParentNode* MovieShowtimeList::getOrCreateParent(int movieId) {
    MovieShowtimeParentNode* existing = findParent(movieId); // Mencari apakah parent sudah ada
    if (existing != nullptr) {                               // Jika sudah ada
        return existing;                                     // Langsung kembalikan pointer-nya
    }

    // Jika belum ada, buat node parent baru dan tambahkan ke akhir parent list
    MovieShowtimeParentNode* newParent = new MovieShowtimeParentNode(movieId);
    if (headParent == nullptr) { // Jika parent list masih kosong
        headParent = newParent;  // Node baru menjadi headParent
    } else {
        MovieShowtimeParentNode* current = headParent; // Mulai dari headParent
        while (current->nextParent != nullptr) {       // Cari node parent terakhir
            current = current->nextParent;             // Maju ke parent berikutnya
        }
        current->nextParent = newParent;               // Sambungkan ke node parent baru
    }
    return newParent; // Mengembalikan pointer node parent yang baru dibuat
}

// Menambahkan satu jadwal tayang (child node) pada film tertentu (parent node)
bool MovieShowtimeList::addShowtime(int movieId, const Showtime& showtime) {
    // Memastikan showtimeId bersifat unik di seluruh daftar jadwal
    if (findShowtime(showtime.showtimeId) != nullptr) {
        return false; // Menolak penambahan jika showtimeId duplikat
    }

    MovieShowtimeParentNode* parent = getOrCreateParent(movieId); // Mendapatkan node parent film
    ShowtimeNode* newShowtime = new ShowtimeNode(showtime);       // Mengalokasikan node jadwal baru

    if (parent->firstShowtime == nullptr) { // Jika film belum punya jadwal sama sekali
        parent->firstShowtime = newShowtime; // Node baru menjadi jadwal pertama (child pertama)
    } else {
        ShowtimeNode* current = parent->firstShowtime; // Mulai dari jadwal pertama
        while (current->next != nullptr) {             // Cari jadwal terakhir milik film ini
            current = current->next;                   // Maju ke jadwal berikutnya
        }
        current->next = newShowtime;                   // Sambungkan jadwal baru di akhir child list
    }

    return true; // Penambahan jadwal berhasil
}

// Menampilkan seluruh jadwal tayang milik film dengan movieId tertentu
void MovieShowtimeList::displayShowtimes(int movieId) const {
    MovieShowtimeParentNode* parent = findParent(movieId); // Mencari node parent film
    if (parent == nullptr || parent->firstShowtime == nullptr) { // Jika belum ada jadwal
        std::cout << "Belum ada jadwal tayang untuk film ini.\n"; // Pesan informasi
        return; // Keluar dari fungsi
    }

    // Mencetak garis dan header tabel jadwal tayang
    std::cout << "-----------------------------------------------------------------------------\n";
    std::cout << std::left
              << std::setw(10) << "ID Jadwal"
              << std::setw(14) << "Studio"
              << std::setw(14) << "Tanggal"
              << std::setw(10) << "Jam"
              << std::setw(14) << "Harga (Rp)"
              << std::setw(15) << "Kursi Kosong" << "\n";
    std::cout << "-----------------------------------------------------------------------------\n";

    ShowtimeNode* current = parent->firstShowtime; // Mulai penelusuran dari child pertama
    while (current != nullptr) {                   // Menelusuri semua jadwal tayang film
        int available = current->data.seatMap.countAvailableSeats(); // Menghitung kursi kosong
        int totalSeats = current->data.seatMap.getRows() * current->data.seatMap.getCols(); // Total kursi
        std::string seatInfo = std::to_string(available) + "/" + std::to_string(totalSeats);

        std::cout << std::left
                  << std::setw(10) << current->data.showtimeId
                  << std::setw(14) << current->data.studioId
                  << std::setw(14) << current->data.date
                  << std::setw(10) << current->data.time
                  << std::setw(14) << current->data.ticketPrice
                  << std::setw(15) << seatInfo << "\n";

        current = current->next; // Berpindah ke jadwal berikutnya
    }
    std::cout << "-----------------------------------------------------------------------------\n";
}

// Memperbarui informasi jadwal tayang berdasarkan showtimeId
bool MovieShowtimeList::updateShowtime(int showtimeId,
                                       const std::string& studioId,
                                       const std::string& date,
                                       const std::string& time,
                                       int ticketPrice) {
    Showtime* target = findShowtime(showtimeId); // Mencari jadwal berdasarkan ID
    if (target == nullptr) {                     // Jika jadwal tidak ditemukan
        return false;                            // Mengembalikan false
    }

    target->studioId = studioId;       // Memperbarui nama studio
    target->date = date;               // Memperbarui tanggal tayang
    target->time = time;               // Memperbarui jam tayang
    target->ticketPrice = ticketPrice; // Memperbarui harga tiket
    return true;                       // Pembaruan berhasil
}

// Menghapus satu node jadwal tayang berdasarkan showtimeId
bool MovieShowtimeList::deleteShowtime(int showtimeId) {
    MovieShowtimeParentNode* parent = headParent; // Mulai penelusuran dari parent pertama
    while (parent != nullptr) {
        ShowtimeNode* prev = nullptr;                // Pointer child sebelumnya
        ShowtimeNode* curr = parent->firstShowtime;  // Pointer child saat ini

        while (curr != nullptr) {                    // Menelusuri child list milik parent ini
            if (curr->data.showtimeId == showtimeId) { // Jika ID jadwal cocok
                if (prev == nullptr) {               // Jika yang dihapus adalah child pertama
                    parent->firstShowtime = curr->next; // Geser firstShowtime ke child kedua
                } else {
                    prev->next = curr->next;         // Lewati node curr
                }
                delete curr;                         // Bebaskan memori child node (beserta SeatMap)
                return true;                         // Penghapusan berhasil
            }
            prev = curr;       // Majukan pointer prev
            curr = curr->next; // Majukan pointer curr
        }
        parent = parent->nextParent; // Pindah ke parent berikutnya
    }
    return false; // Jadwal tidak ditemukan
}

// Menghapus seluruh jadwal tayang dan node parent milik suatu film
void MovieShowtimeList::deleteAllShowtimesForMovie(int movieId) {
    MovieShowtimeParentNode* prevParent = nullptr; // Pointer parent sebelumnya
    MovieShowtimeParentNode* currParent = headParent; // Pointer parent saat ini

    while (currParent != nullptr) {
        if (currParent->movieId == movieId) { // Jika ditemukan parent dengan movieId cocok
            // Membebaskan seluruh child node jadwal milik film ini
            ShowtimeNode* currChild = currParent->firstShowtime;
            while (currChild != nullptr) {
                ShowtimeNode* nextChild = currChild->next; // Simpan alamat child berikutnya
                delete currChild;                          // Bebaskan memori child saat ini
                currChild = nextChild;                     // Pindah ke child berikutnya
            }

            // Melepas node parent dari parent list
            if (prevParent == nullptr) {                   // Jika parent adalah headParent
                headParent = currParent->nextParent;       // Pindahkan headParent ke berikutnya
            } else {
                prevParent->nextParent = currParent->nextParent; // Sambungkan parent sebelumnya
            }

            delete currParent; // Membebaskan memori node parent
            return;            // Selesai menghapus
        }
        prevParent = currParent;             // Majukan prevParent
        currParent = currParent->nextParent; // Majukan currParent
    }
}

// Mencari jadwal tayang berdasarkan showtimeId di seluruh parent dan child
Showtime* MovieShowtimeList::findShowtime(int showtimeId) {
    MovieShowtimeParentNode* parent = headParent; // Mulai dari parent pertama
    while (parent != nullptr) {
        ShowtimeNode* curr = parent->firstShowtime; // Mulai dari child pertama
        while (curr != nullptr) {
            if (curr->data.showtimeId == showtimeId) { // Jika ID jadwal cocok
                return &(curr->data);                  // Kembalikan alamat objek Showtime
            }
            curr = curr->next; // Maju ke child berikutnya
        }
        parent = parent->nextParent; // Maju ke parent berikutnya
    }
    return nullptr; // Tidak ditemukan
}

// Mencari jadwal tayang berdasarkan kombinasi movieId dan showtimeId
Showtime* MovieShowtimeList::findShowtimeByMovie(int movieId, int showtimeId) {
    MovieShowtimeParentNode* parent = findParent(movieId); // Cari node parent film
    if (parent == nullptr) {                               // Jika parent tidak ada
        return nullptr;                                    // Jadwal tidak ditemukan
    }

    ShowtimeNode* curr = parent->firstShowtime; // Mulai dari jadwal pertama film ini
    while (curr != nullptr) {
        if (curr->data.showtimeId == showtimeId) { // Jika ID jadwal cocok
            return &(curr->data);                  // Kembalikan alamat objek Showtime
        }
        curr = curr->next; // Maju ke jadwal berikutnya
    }
    return nullptr; // Tidak ditemukan pada film tersebut
}

// Memeriksa apakah film dengan movieId memiliki minimal satu jadwal tayang
bool MovieShowtimeList::hasShowtimes(int movieId) const {
    MovieShowtimeParentNode* parent = findParent(movieId); // Cari node parent film
    return (parent != nullptr && parent->firstShowtime != nullptr); // True jika ada child jadwal
}

// Menghasilkan ID jadwal berikutnya agar unik (ID terbesar + 1, mulai dari 1001)
int MovieShowtimeList::getNextShowtimeId() const {
    int maxId = 1000; // Nilai dasar ID jadwal (jadwal pertama akan bernomor 1001)
    MovieShowtimeParentNode* parent = headParent; // Mulai dari parent pertama
    while (parent != nullptr) {
        ShowtimeNode* curr = parent->firstShowtime; // Mulai dari child pertama
        while (curr != nullptr) {
            if (curr->data.showtimeId > maxId) { // Bandingkan dengan ID terbesar sementara
                maxId = curr->data.showtimeId;   // Perbarui ID terbesar
            }
            curr = curr->next; // Maju ke child berikutnya
        }
        parent = parent->nextParent; // Maju ke parent berikutnya
    }
    return maxId + 1; // Kembalikan ID jadwal unik berikutnya
}

// Membebaskan seluruh memori node child dan parent dari Multiple Linked List
void MovieShowtimeList::clear() {
    MovieShowtimeParentNode* currParent = headParent; // Mulai dari parent pertama
    while (currParent != nullptr) {
        ShowtimeNode* currChild = currParent->firstShowtime; // Mulai dari child pertama
        while (currChild != nullptr) {
            ShowtimeNode* nextChild = currChild->next; // Simpan pointer child berikutnya
            delete currChild;                          // Bebaskan memori node child
            currChild = nextChild;                     // Pindah ke child berikutnya
        }

        MovieShowtimeParentNode* nextParent = currParent->nextParent; // Simpan pointer parent berikutnya
        delete currParent;                                            // Bebaskan memori node parent
        currParent = nextParent;                                      // Pindah ke parent berikutnya
    }
    headParent = nullptr; // Mengatur headParent kembali ke nullptr
}
