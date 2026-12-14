#include "AdminMenu.h"          // Menyertakan deklarasi AdminMenu
#include "../utils/ConsoleUI.h" // Menyertakan utilitas tampilan CLI
#include "../utils/InputHelper.h" // Menyertakan utilitas pembacaan input tervalidasi
#include <iostream>             // Menyertakan pustaka iostream untuk output terminal
#include <string>               // Menyertakan pustaka string

namespace AdminMenu {

// Menampilkan seluruh film yang ada di MovieList beserta semua jadwal tayangnya dari MovieShowtimeList
static void handleViewMoviesAndShowtimes(const MovieList& movieList,
                                         const MovieShowtimeList& showtimeList) {
    ConsoleUI::printHeader("DAFTAR FILM DAN JADWAL TAYANG");

    if (movieList.isEmpty()) { // Memeriksa apakah katalog kosong
        ConsoleUI::printInfo("Katalog film masih kosong.");
        return;
    }

    MovieNode* current = movieList.getHead(); // Mulai menelusuri katalog utama dari head
    while (current != nullptr) {              // Perulangan untuk setiap film
        std::cout << "\n[ID: " << current->data.movieId << "] "
                  << current->data.title << " | "
                  << current->data.genre << " | "
                  << current->data.duration << " mnt | Rating: "
                  << current->data.rating << "\n";
        std::cout << "Sinopsis: " << current->data.synopsis << "\n";
        showtimeList.displayShowtimes(current->data.movieId); // Menampilkan jadwal film tersebut
        current = current->next; // Berpindah ke film berikutnya
    }
}

// Pembantu untuk meminta input dan menambahkan satu jadwal tayang baru ke film tertentu
static void promptAddShowtimeForMovie(int movieId, MovieShowtimeList& showtimeList) {
    int newShowtimeId = showtimeList.getNextShowtimeId(); // Menghasilkan ID jadwal unik otomatis
    std::cout << "\n--- Tambah Jadwal Tayang (ID Otomatis: " << newShowtimeId << ") ---\n";
    std::string studioId = InputHelper::readNonEmptyLine("Nama Studio (contoh Studio 1): ");
    std::string date = InputHelper::readNonEmptyLine("Tanggal Tayang (contoh 2026-12-20): ");
    std::string time = InputHelper::readNonEmptyLine("Jam Tayang (contoh 15:00): ");
    int ticketPrice = InputHelper::readInt("Harga Tiket (Rp, 10000 - 500000): ", 10000, 500000);
    int rows = InputHelper::readInt("Jumlah Baris Kursi (2 - 10): ", 2, 10);
    int cols = InputHelper::readInt("Jumlah Kolom Kursi (2 - 10): ", 2, 10);

    // Membuat objek Showtime baru lengkap dengan SeatMap dinamis sesuai ukuran
    Showtime newShowtime(newShowtimeId, movieId, studioId, date, time, ticketPrice, rows, cols);

    if (showtimeList.addShowtime(movieId, newShowtime)) { // Menambahkan ke Multiple Linked List
        ConsoleUI::printSuccess("Jadwal tayang ID " + std::to_string(newShowtimeId) + " berhasil ditambahkan.");
    } else {
        ConsoleUI::printError("Gagal menambahkan jadwal tayang.");
    }
}

// Fitur Admin: Tambah Film Baru atau Tambah Jadwal Tayang ke Film yang Sudah Ada
static void handleAddMovieAndShowtime(MovieList& movieList,
                                      MovieShowtimeList& showtimeList,
                                      MovieBST& movieBST) {
    ConsoleUI::printHeader("TAMBAH FILM DAN JADWAL");
    std::cout << "1. Tambah Film Baru (beserta jadwal tayang)\n";
    std::cout << "2. Tambah Jadwal Tayang untuk Film yang Sudah Ada\n";
    std::cout << "0. Kembali\n";
    int subChoice = InputHelper::readInt("Pilih aksi: ", 0, 2);

    if (subChoice == 1) { // Tambah film baru ke MovieList dan sinkronkan ke MovieBST
        int newMovieId = movieList.getNextMovieId(); // Menghasilkan ID film unik otomatis
        std::cout << "\n--- Tambah Film Baru (ID Otomatis: " << newMovieId << ") ---\n";
        std::string title = InputHelper::readNonEmptyLine("Judul Film: ");
        std::string genre = InputHelper::readNonEmptyLine("Genre Film: ");
        int duration = InputHelper::readInt("Durasi Film (menit, 30 - 300): ", 30, 300);
        std::string rating = InputHelper::readNonEmptyLine("Rating (contoh SU / PG-13 / 17+): ");
        std::string synopsis = InputHelper::readNonEmptyLine("Sinopsis Film: ");

        Movie newMovie(newMovieId, title, genre, duration, rating, synopsis); // Membuat objek Movie

        if (movieList.insertMovie(newMovie)) { // Memasukkan ke Single Linked List utama
            movieBST.rebuildFromList(movieList); // Membangun ulang indeks BST agar selalu sinkron
            ConsoleUI::printSuccess("Film \"" + title + "\" (ID: " + std::to_string(newMovieId) +
                                    ") berhasil ditambahkan dan indeks BST diperbarui.");

            // Menawarkan Admin untuk langsung menambahkan jadwal tayang bagi film baru
            while (InputHelper::readYesNo("Tambahkan jadwal tayang untuk film ini sekarang? (y/n): ")) {
                promptAddShowtimeForMovie(newMovieId, showtimeList);
            }
        } else {
            ConsoleUI::printError("Gagal menambahkan film baru.");
        }
    } else if (subChoice == 2) { // Tambah jadwal ke film yang sudah ada
        if (movieList.isEmpty()) {
            ConsoleUI::printInfo("Katalog film masih kosong. Tambahkan film terlebih dahulu.");
            return;
        }
        movieList.displayMovies(); // Menampilkan katalog film
        int movieId = InputHelper::readInt("Masukkan ID Film tujuan (0 untuk batal): ", 0, 999999);
        if (movieId == 0) {
            return;
        }
        if (movieList.findMovie(movieId) == nullptr) { // Validasi keberadaan film
            ConsoleUI::printError("Film dengan ID " + std::to_string(movieId) + " tidak ditemukan.");
            return;
        }
        promptAddShowtimeForMovie(movieId, showtimeList); // Meminta detail jadwal baru
    }
}

// Fitur Admin: Edit Informasi Film, Edit Jadwal Tayang, atau Hapus Jadwal Tayang
static void handleEditMovieAndShowtime(MovieList& movieList,
                                       MovieShowtimeList& showtimeList,
                                       MovieBST& movieBST,
                                       const BookingHistory& bookingHistory) {
    ConsoleUI::printHeader("EDIT FILM DAN JADWAL");

    if (movieList.isEmpty()) { // Validasi katalog kosong
        ConsoleUI::printInfo("Katalog film masih kosong.");
        return;
    }

    std::cout << "1. Edit Informasi Film\n";
    std::cout << "2. Edit Jadwal Tayang\n";
    std::cout << "3. Hapus Jadwal Tayang\n";
    std::cout << "0. Kembali\n";
    int subChoice = InputHelper::readInt("Pilih aksi: ", 0, 3);

    if (subChoice == 1) { // Edit data film di MovieList lalu bangun ulang MovieBST
        movieList.displayMovies(); // Menampilkan daftar film
        int movieId = InputHelper::readInt("Masukkan ID Film yang ingin diedit (0 untuk batal): ", 0, 999999);
        if (movieId == 0) {
            return;
        }

        Movie* existing = movieList.findMovie(movieId); // Mencari film di MovieList
        if (existing == nullptr) {                      // Jika tidak ditemukan
            ConsoleUI::printError("Film dengan ID " + std::to_string(movieId) + " tidak ditemukan.");
            return;
        }

        std::cout << "\n(Tekan Enter langsung tanpa mengetik jika ingin mempertahankan nilai lama)\n";
        std::string newTitle = InputHelper::readOptionalLine("Judul baru [" + existing->title + "]: ");
        std::string newGenre = InputHelper::readOptionalLine("Genre baru [" + existing->genre + "]: ");
        std::string newDurStr = InputHelper::readOptionalLine(
            "Durasi baru dalam menit [" + std::to_string(existing->duration) + "]: "
        );
        std::string newRating = InputHelper::readOptionalLine("Rating baru [" + existing->rating + "]: ");
        std::string newSynopsis = InputHelper::readOptionalLine("Sinopsis baru [kosongkan untuk tetap]: ");

        Movie updated = *existing; // Menyalin data film lama sebagai dasar perubahan
        if (!newTitle.empty()) {
            updated.title = newTitle; // Memperbarui judul jika diisi
        }
        if (!newGenre.empty()) {
            updated.genre = newGenre; // Memperbarui genre jika diisi
        }
        if (!newDurStr.empty()) {
            try {
                int parsedDur = std::stoi(newDurStr); // Mengonversi input durasi ke integer
                if (parsedDur >= 30 && parsedDur <= 300) {
                    updated.duration = parsedDur; // Memperbarui durasi jika dalam rentang valid
                } else {
                    ConsoleUI::printInfo("Durasi di luar rentang 30-300 menit, durasi lama dipertahankan.");
                }
            } catch (...) {
                ConsoleUI::printInfo("Format durasi tidak valid, durasi lama dipertahankan.");
            }
        }
        if (!newRating.empty()) {
            updated.rating = newRating; // Memperbarui rating jika diisi
        }
        if (!newSynopsis.empty()) {
            updated.synopsis = newSynopsis; // Memperbarui sinopsis jika diisi
        }

        if (movieList.updateMovie(movieId, updated)) { // Menyimpan pembaruan ke MovieList
            movieBST.rebuildFromList(movieList);       // Membangun ulang MovieBST agar sinkron
            ConsoleUI::printSuccess("Informasi film berhasil diperbarui dan indeks BST disinkronkan.");
        } else {
            ConsoleUI::printError("Gagal memperbarui informasi film.");
        }
    } else if (subChoice == 2) { // Edit jadwal tayang (dengan validasi transaksi historis)
        movieList.displayMovies(); // Menampilkan daftar film
        int movieId = InputHelper::readInt("Masukkan ID Film untuk melihat jadwalnya (0 untuk batal): ", 0, 999999);
        if (movieId == 0) {
            return;
        }
        if (movieList.findMovie(movieId) == nullptr) {
            ConsoleUI::printError("Film tidak ditemukan.");
            return;
        }

        showtimeList.displayShowtimes(movieId); // Menampilkan daftar jadwal film tersebut
        int showtimeId = InputHelper::readInt("Masukkan ID Jadwal yang ingin diedit (0 untuk batal): ", 0, 999999);
        if (showtimeId == 0) {
            return;
        }

        Showtime* existing = showtimeList.findShowtimeByMovie(movieId, showtimeId);
        if (existing == nullptr) {
            ConsoleUI::printError("Jadwal tayang tidak ditemukan pada film tersebut.");
            return;
        }

        // Aturan design.md bagian 8: Jadwal yang sudah memiliki transaksi tidak boleh diubah
        if (bookingHistory.hasBookingsForShowtime(showtimeId)) {
            ConsoleUI::printError("Jadwal ID " + std::to_string(showtimeId) +
                                  " sudah memiliki transaksi berhasil dan tidak boleh diubah demi konsistensi riwayat.");
            return;
        }

        std::cout << "\n(Tekan Enter langsung jika ingin mempertahankan nilai lama)\n";
        std::string newStudio = InputHelper::readOptionalLine("Studio baru [" + existing->studioId + "]: ");
        std::string newDate = InputHelper::readOptionalLine("Tanggal baru [" + existing->date + "]: ");
        std::string newTime = InputHelper::readOptionalLine("Jam baru [" + existing->time + "]: ");
        std::string newPriceStr = InputHelper::readOptionalLine(
            "Harga tiket baru [" + std::to_string(existing->ticketPrice) + "]: "
        );

        std::string finalStudio = newStudio.empty() ? existing->studioId : newStudio; // Studio akhir
        std::string finalDate = newDate.empty() ? existing->date : newDate;           // Tanggal akhir
        std::string finalTime = newTime.empty() ? existing->time : newTime;           // Jam akhir
        int finalPrice = existing->ticketPrice;                                       // Harga akhir

        if (!newPriceStr.empty()) {
            try {
                int parsedPrice = std::stoi(newPriceStr);
                if (parsedPrice >= 10000 && parsedPrice <= 500000) {
                    finalPrice = parsedPrice; // Memperbarui harga jika valid
                } else {
                    ConsoleUI::printInfo("Harga di luar rentang 10000-500000, harga lama dipertahankan.");
                }
            } catch (...) {
                ConsoleUI::printInfo("Format harga tidak valid, harga lama dipertahankan.");
            }
        }

        if (showtimeList.updateShowtime(showtimeId, finalStudio, finalDate, finalTime, finalPrice)) {
            ConsoleUI::printSuccess("Jadwal tayang ID " + std::to_string(showtimeId) + " berhasil diperbarui.");
        } else {
            ConsoleUI::printError("Gagal memperbarui jadwal tayang.");
        }
    } else if (subChoice == 3) { // Hapus jadwal tayang (dengan validasi transaksi historis)
        movieList.displayMovies();
        int movieId = InputHelper::readInt("Masukkan ID Film untuk melihat jadwalnya (0 untuk batal): ", 0, 999999);
        if (movieId == 0) {
            return;
        }
        if (movieList.findMovie(movieId) == nullptr) {
            ConsoleUI::printError("Film tidak ditemukan.");
            return;
        }

        showtimeList.displayShowtimes(movieId);
        int showtimeId = InputHelper::readInt("Masukkan ID Jadwal yang ingin dihapus (0 untuk batal): ", 0, 999999);
        if (showtimeId == 0) {
            return;
        }

        if (showtimeList.findShowtimeByMovie(movieId, showtimeId) == nullptr) {
            ConsoleUI::printError("Jadwal tayang tidak ditemukan pada film tersebut.");
            return;
        }

        // Aturan design.md bagian 8: Jadwal yang sudah memiliki transaksi tidak boleh dihapus
        if (bookingHistory.hasBookingsForShowtime(showtimeId)) {
            ConsoleUI::printError("Jadwal ID " + std::to_string(showtimeId) +
                                  " sudah memiliki transaksi berhasil dan tidak boleh dihapus.");
            return;
        }

        if (InputHelper::readYesNo("Yakin ingin menghapus jadwal ID " + std::to_string(showtimeId) + "? (y/n): ")) {
            if (showtimeList.deleteShowtime(showtimeId)) {
                ConsoleUI::printSuccess("Jadwal tayang berhasil dihapus.");
            } else {
                ConsoleUI::printError("Gagal menghapus jadwal tayang.");
            }
        } else {
            ConsoleUI::printInfo("Penghapusan jadwal dibatalkan.");
        }
    }
}

// Fitur Admin: Hapus Film (wajib menolak jika film sudah memiliki transaksi di BookingHistory)
static void handleDeleteMovie(MovieList& movieList,
                              MovieShowtimeList& showtimeList,
                              MovieBST& movieBST,
                              const BookingHistory& bookingHistory) {
    ConsoleUI::printHeader("HAPUS FILM");

    if (movieList.isEmpty()) { // Memeriksa katalog kosong
        ConsoleUI::printInfo("Katalog film masih kosong.");
        return;
    }

    movieList.displayMovies(); // Menampilkan daftar film
    int movieId = InputHelper::readInt("Masukkan ID Film yang ingin dihapus (0 untuk batal): ", 0, 999999);
    if (movieId == 0) { // Jika batal
        return;
    }

    Movie* target = movieList.findMovie(movieId); // Mencari film
    if (target == nullptr) {                      // Jika tidak ditemukan
        ConsoleUI::printError("Film dengan ID " + std::to_string(movieId) + " tidak ditemukan.");
        return;
    }

    // Aturan Bisnis #12: Film yang sudah memiliki transaksi tidak boleh dihapus
    if (bookingHistory.hasBookingsForMovie(movieId)) {
        ConsoleUI::printError("Penghapusan ditolak: Film \"" + target->title +
                              "\" sudah memiliki transaksi berhasil di BookingHistory.");
        ConsoleUI::printInfo("Film yang memiliki transaksi tidak boleh dihapus agar riwayat transaksi tetap konsisten.");
        return;
    }

    std::string movieTitle = target->title; // Menyimpan judul untuk pesan konfirmasi
    if (!InputHelper::readYesNo("Yakin ingin menghapus film \"" + movieTitle +
                                "\" beserta seluruh jadwal tayangnya? (y/n): ")) {
        ConsoleUI::printInfo("Penghapusan film dibatalkan.");
        return;
    }

    // Menghapus film dari MovieList, menghapus seluruh jadwalnya dari MovieShowtimeList, dan membangun ulang MovieBST
    if (movieList.deleteMovie(movieId)) {
        showtimeList.deleteAllShowtimesForMovie(movieId); // Hapus seluruh jadwal & SeatMap film terkait
        movieBST.rebuildFromList(movieList);              // Bangun ulang BST agar tetap sinkron
        ConsoleUI::printSuccess("Film \"" + movieTitle + "\" beserta jadwalnya berhasil dihapus dan BST diperbarui.");
    } else {
        ConsoleUI::printError("Gagal menghapus film.");
    }
}

// Submenu 1 Admin: Kelola Katalog Film (sesuai PRD.md bagian 4.4)
static void showManageCatalogMenu(MovieList& movieList,
                                  MovieShowtimeList& showtimeList,
                                  MovieBST& movieBST,
                                  const BookingHistory& bookingHistory) {
    int choice = -1; // Pilihan submenu katalog

    while (choice != 0) { // Loop sampai Admin memilih 0 (Back)
        ConsoleUI::printHeader("KELOLA KATALOG FILM");
        std::cout << "1. Lihat Film dan Jadwal\n";
        std::cout << "2. Tambah Film dan Jadwal\n";
        std::cout << "3. Edit Film dan Jadwal\n";
        std::cout << "4. Hapus Film\n";
        std::cout << "0. Back\n";

        choice = InputHelper::readInt("Pilih menu: ", 0, 4); // Membaca input pilihan

        switch (choice) {
            case 1:
                handleViewMoviesAndShowtimes(movieList, showtimeList); // Lihat film & jadwal
                ConsoleUI::pauseScreen();
                break;
            case 2:
                handleAddMovieAndShowtime(movieList, showtimeList, movieBST); // Tambah film/jadwal
                ConsoleUI::pauseScreen();
                break;
            case 3:
                handleEditMovieAndShowtime(movieList, showtimeList, movieBST, bookingHistory); // Edit
                ConsoleUI::pauseScreen();
                break;
            case 4:
                handleDeleteMovie(movieList, showtimeList, movieBST, bookingHistory); // Hapus film
                ConsoleUI::pauseScreen();
                break;
            case 0:
                break; // Kembali ke Menu Admin
            default:
                ConsoleUI::printError("Pilihan tidak valid.");
                break;
        }
    }
}

// Submenu 2 Admin: Lihat Data Transaksi (READ-ONLY, sesuai PRD.md bagian 4.5)
// Tidak ada fungsi edit, hapus, atau batalkan transaksi pada submenu ini
static void showTransactionDataMenu(const BookingHistory& bookingHistory) {
    int choice = -1; // Pilihan submenu transaksi

    while (choice != 0) { // Loop sampai Admin memilih 0 (Back)
        ConsoleUI::printHeader("DATA TRANSAKSI");
        std::cout << "(Mode Read-Only: Admin hanya dapat melihat data transaksi)\n";
        std::cout << "1. Tampilkan Semua Transaksi\n";
        std::cout << "2. Cari Transaksi berdasarkan Kode Booking\n";
        std::cout << "3. Lihat Detail Transaksi\n";
        std::cout << "0. Back\n";

        choice = InputHelper::readInt("Pilih menu: ", 0, 3); // Membaca pilihan Admin

        switch (choice) {
            case 1: {
                ConsoleUI::printHeader("SEMUA TRANSAKSI BERHASIL");
                bookingHistory.displayAllBookings(); // Operasi baca: tampilkan semua transaksi
                ConsoleUI::pauseScreen();
                break;
            }
            case 2: {
                ConsoleUI::printHeader("CARI TRANSAKSI");
                if (bookingHistory.getCount() == 0) { // Jika belum ada transaksi
                    ConsoleUI::printInfo("Belum ada transaksi yang tercatat.");
                } else {
                    std::string code = InputHelper::readNonEmptyLine("Masukkan Kode Booking (contoh STX-0001): ");
                    const Booking* found = bookingHistory.findBookingByCode(code); // Operasi baca: cari kode
                    if (found != nullptr) {
                        ConsoleUI::printSuccess("Transaksi ditemukan!");
                        std::cout << "Kode Booking  : " << found->bookingCode << "\n";
                        std::cout << "Customer      : " << found->customerName << "\n";
                        std::cout << "Film          : " << found->movieTitle << "\n";
                        std::cout << "Total Harga   : Rp " << found->totalPrice << "\n";
                        std::cout << "Status        : " << found->bookingStatus << "\n";
                    } else {
                        ConsoleUI::printError("Transaksi dengan kode \"" + code + "\" tidak ditemukan.");
                    }
                }
                ConsoleUI::pauseScreen();
                break;
            }
            case 3: {
                ConsoleUI::printHeader("DETAIL TRANSAKSI");
                if (bookingHistory.getCount() == 0) { // Jika belum ada transaksi
                    ConsoleUI::printInfo("Belum ada transaksi yang tercatat.");
                } else {
                    std::string code = InputHelper::readNonEmptyLine("Masukkan Kode Booking (contoh STX-0001): ");
                    if (!bookingHistory.displayBookingDetail(code)) { // Operasi baca: tampilkan detail
                        ConsoleUI::printError("Transaksi dengan kode \"" + code + "\" tidak ditemukan.");
                    }
                }
                ConsoleUI::pauseScreen();
                break;
            }
            case 0:
                break; // Kembali ke Menu Admin
            default:
                ConsoleUI::printError("Pilihan tidak valid.");
                break;
        }
    }
}

// Loop utama untuk Menu Admin sesuai PRD.md bagian 4.3
void show(MovieList& movieList,
          MovieShowtimeList& showtimeList,
          MovieBST& movieBST,
          const BookingHistory& bookingHistory) {
    int choice = -1; // Pilihan menu Admin

    while (choice != 0) { // Loop sampai Admin memilih 0 (Back)
        ConsoleUI::printHeader("MENU ADMIN");
        std::cout << "1. Kelola Katalog Film\n";
        std::cout << "2. Lihat Data Transaksi\n";
        std::cout << "0. Back\n";

        choice = InputHelper::readInt("Pilih menu: ", 0, 2); // Membaca input pilihan

        switch (choice) {
            case 1:
                showManageCatalogMenu(movieList, showtimeList, movieBST, bookingHistory); // Kelola katalog
                break;
            case 2:
                showTransactionDataMenu(bookingHistory); // Lihat transaksi (read-only)
                break;
            case 0:
                ConsoleUI::printInfo("Kembali ke Menu Utama..."); // Pesan kembali
                break;
            default:
                ConsoleUI::printError("Pilihan tidak valid.");
                break;
        }
    }
}

} // Akhir namespace AdminMenu
