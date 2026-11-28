#pragma once
#include "CinemaSystem.h"
#include <string>

// ============================================================
// Lop WebServer: tang GIAO DIEN.
// Nhan yeu cau tu trinh duyet (HTTP), goi CinemaSystem xu ly,
// roi tra ket qua dang JSON. Khong chua logic nghiep vu.
// ============================================================
class WebServer {
private:
    CinemaSystem& cinema;   // KET HOP: dung chung he thong, khong so huu
    std::string webDir;     // thu muc chua index.html, style.css, app.js
public:
    WebServer(CinemaSystem& cinema, const std::string& webDir);
    void run(int port);
};
