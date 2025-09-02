cmake_minimum_required(VERSION 3.10)
project(proje_ornek_deney)

set(CMAKE_CXX_STANDARD 20)

# OpenCV paketini bul
find_package(OpenCV REQUIRED)

# main.cpp'den çalıştırılabilir dosya oluştur
add_executable(proje_ornek_deney main.cpp
mbb.cpp
mbb.h
geometry.cpp
geometry.h)

# OpenCV kütüphanelerini bağla
target_link_libraries(proje_ornek_deney PRIVATE ${OpenCV_LIBS})
target_include_directories(proje_ornek_deney PRIVATE ${OpenCV_INCLUDE_DIRS})

target_include_directories(proje_ornek_deney PRIVATE ${OpenCV_INCLUDE_DIRS})


