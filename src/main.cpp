#include "CinemaSystem.h"
#include "WebServer.h"
#include <iostream>

// DATA_DIR va WEB_DIR duoc CMakeLists.txt khai bao (duong dan tuyet doi toi thu muc du an)
#ifndef DATA_DIR
#define DATA_DIR "data"
#endif
#ifndef WEB_DIR
#define WEB_DIR "web"
#endif

int main() {
    try {
        CinemaSystem cinema(DATA_DIR);   // tang nghiep vu
        cinema.load();                   // doc du lieu tu file (lan dau se tao du lieu mau)

        WebServer server(cinema, WEB_DIR);   // tang giao dien
        server.run(8080);
    } catch (const std::exception& e) {
        std::cerr << "Loi khoi dong: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
