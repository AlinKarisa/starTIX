#include "DummyData.h" // Menyertakan deklarasi fungsi DummyData

namespace DummyData {

// Memuat 5 film dummy beserta jadwal tayang dan denah kursi awal sesuai design.md
void loadInitialData(MovieList& movieList,
                     MovieShowtimeList& showtimeList,
                     MovieBST& movieBST) {
    // 1. Menambahkan 5 film awal ke Single Linked List (MovieList)
    movieList.insertMovie(Movie(
        101,
        "Interstellar",
        "Sci-Fi / Drama",
        169,
        "PG-13",
        "Sekelompok penjelajah luar angkasa melewati lubang cacing untuk mencari planet baru bagi umat manusia."
    ));

    movieList.insertMovie(Movie(
        102,
        "Inception",
        "Sci-Fi / Action",
        148,
        "PG-13",
        "Seorang pencuri ahli yang mencuri rahasia melalui alam bawah sadar mendapat misi menanamkan ide ke dalam mimpi."
    ));

    movieList.insertMovie(Movie(
        103,
        "Inside Out 2",
        "Animation / Family",
        96,
        "SU",
        "Memasuki masa remaja, pikiran Riley kedatangan emosi-emosi baru yang mengubah dinamika di markas pikirannya."
    ));

    movieList.insertMovie(Movie(
        104,
        "The Batman",
        "Action / Crime",
        176,
        "13+",
        "Di tahun keduanya memberantas kejahatan, Batman mengungkap jaringan korupsi Gotham saat memburu Riddler."
    ));

    movieList.insertMovie(Movie(
        105,
        "Coco",
        "Animation / Music",
        105,
        "SU",
        "Miguel yang bercita-cita menjadi musisi secara ajaib masuk ke Negeri Arwah dan mengungkap rahasia keluarganya."
    ));

    // 2. Menambahkan jadwal tayang ke Multiple Linked List (MovieShowtimeList)
    // Setiap objek Showtime otomatis menginisialisasi SeatMap 4 baris x 5 kolom (A1 sampai E4)

    // Jadwal untuk film 101: Interstellar (Studio 1: 10:00, 13:00, 16:00)
    Showtime s1001(1001, 101, "Studio 1", "2026-12-15", "10:00", 50000, 4, 5);
    // Menandai beberapa kursi contoh awal sebagai sudah terpesan
    int preRows1[3] = {0, 2, 3}; // Baris 1, 3, 4 (0-based: 0, 2, 3)
    int preCols1[3] = {2, 0, 3}; // Kolom C, A, D (0-based: 2, 0, 3) -> C1, A3, D4
    s1001.seatMap.reserveSeats(preRows1, preCols1, 3); // Menandai 3 kursi awal sebagai 'X'
    showtimeList.addShowtime(101, s1001);              // Menghubungkan jadwal ke film 101

    Showtime s1002(1002, 101, "Studio 1", "2026-12-15", "13:00", 55000, 4, 5);
    showtimeList.addShowtime(101, s1002); // Menghubungkan jadwal 13:00 ke film 101

    Showtime s1003(1003, 101, "Studio 1", "2026-12-15", "16:00", 55000, 4, 5);
    showtimeList.addShowtime(101, s1003); // Menghubungkan jadwal 16:00 ke film 101

    // Jadwal untuk film 102: Inception (Studio 2: 11:00, 14:00, 19:00)
    Showtime s1004(1004, 102, "Studio 2", "2026-12-15", "11:00", 50000, 4, 5);
    showtimeList.addShowtime(102, s1004); // Menghubungkan jadwal 11:00 ke film 102

    Showtime s1005(1005, 102, "Studio 2", "2026-12-15", "14:00", 55000, 4, 5);
    showtimeList.addShowtime(102, s1005); // Menghubungkan jadwal 14:00 ke film 102

    Showtime s1006(1006, 102, "Studio 2", "2026-12-15", "19:00", 60000, 4, 5);
    showtimeList.addShowtime(102, s1006); // Menghubungkan jadwal 19:00 ke film 102

    // Jadwal untuk film 103: Inside Out 2
    Showtime s1007(1007, 103, "Studio 1", "2026-12-16", "10:00", 45000, 4, 5);
    showtimeList.addShowtime(103, s1007); // Menghubungkan jadwal 10:00 ke film 103

    Showtime s1008(1008, 103, "Studio 2", "2026-12-16", "14:00", 45000, 4, 5);
    showtimeList.addShowtime(103, s1008); // Menghubungkan jadwal 14:00 ke film 103

    // Jadwal untuk film 104: The Batman
    Showtime s1009(1009, 104, "Studio 1", "2026-12-16", "16:00", 55000, 4, 5);
    showtimeList.addShowtime(104, s1009); // Menghubungkan jadwal 16:00 ke film 104

    Showtime s1010(1010, 104, "Studio 2", "2026-12-16", "19:00", 60000, 4, 5);
    showtimeList.addShowtime(104, s1010); // Menghubungkan jadwal 19:00 ke film 104

    // Jadwal untuk film 105: Coco
    Showtime s1011(1011, 105, "Studio 1", "2026-12-17", "10:00", 45000, 4, 5);
    showtimeList.addShowtime(105, s1011); // Menghubungkan jadwal 10:00 ke film 105

    Showtime s1012(1012, 105, "Studio 2", "2026-12-17", "13:00", 45000, 4, 5);
    showtimeList.addShowtime(105, s1012); // Menghubungkan jadwal 13:00 ke film 105

    // 3. Membangun indeks Binary Search Tree (MovieBST) dari MovieList
    movieBST.rebuildFromList(movieList); // Menyelaraskan indeks pencarian BST dengan katalog utama
}

} // Akhir namespace DummyData
