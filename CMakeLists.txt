cmake_minimum_required(VERSION 3.15)

project(ProductManager)

set(CMAKE_CXX_STANDARD 14)

add_executable(ProductManager
    main.cpp
    Product.cpp
    ProductManager.cpp
    ConsoleMenu.cpp
)