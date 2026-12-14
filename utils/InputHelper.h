#ifndef INPUTHELPER_H // Penjaga header agar InputHelper.h tidak disertakan berulang kali
#define INPUTHELPER_H // Mendefinisikan makro INPUTHELPER_H

#include <string> // Menyertakan pustaka string untuk pengolahan input teks

// Namespace InputHelper menyediakan fungsi pembacaan input pengguna yang aman dan tervalidasi
namespace InputHelper {
    // Menghapus spasi atau tab di awal dan akhir string
    std::string trim(const std::string& text);

    // Membaca bilangan bulat dari pengguna dalam rentang [minVal, maxVal] dengan validasi
    int readInt(const std::string& prompt, int minVal, int maxVal);

    // Membaca teks tidak kosong dari pengguna
    std::string readNonEmptyLine(const std::string& prompt);

    // Membaca teks yang boleh kosong (berguna saat edit untuk mempertahankan nilai lama)
    std::string readOptionalLine(const std::string& prompt);

    // Membaca konfirmasi Ya/Tidak (y/n) dan mengembalikan true jika pengguna memilih Ya
    bool readYesNo(const std::string& prompt);
}

#endif // Akhir dari penjaga header INPUTHELPER_H
