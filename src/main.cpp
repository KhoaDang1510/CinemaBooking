#include "CinemaSystem.h"
#include "WebServer.h"
#include <iostream>
#include <filesystem>

// DATA_DIR va WEB_DIR duoc CMakeLists.txt khai bao (duong dan luc build)
#ifndef DATA_DIR
#define DATA_DIR "data"
#endif
#ifndef WEB_DIR
#define WEB_DIR "web"
#endif

int main() {
    // Neu canh file chay co san thu muc web (ban phat hanh) thi dung no,
    // con khong thi dung duong dan luc build (khi chay trong VS Code)
    std::string webDir = WEB_DIR, dataDir = DATA_DIR;
    if (std::filesystem::exists("web/index.html")) {
        webDir = "web";
        dataDir = "data";
    }
    try {
        CinemaSystem cinema(dataDir);   // tang nghiep vu
        cinema.load();                  // doc du lieu tu file
        WebServer server(cinema, webDir);   // tang giao dien
        server.run(8080);
    } catch (const std::exception& e) {
        std::cerr << "Loi khoi dong: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
