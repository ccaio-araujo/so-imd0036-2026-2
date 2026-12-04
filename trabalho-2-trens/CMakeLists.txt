cmake_minimum_required(VERSION 3.16)
project(trabalho2so LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ativa a geração automática de arquivos UI e MOC do Qt
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Encontra os pacotes do Qt (Qt5 ou Qt6)
find_package(Qt6 COMPONENTS Widgets REQUIRED) # Ou Qt5 se estiver usando versão 5

# Adiciona os arquivos fonte do projeto
add_executable(trabalho2so
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    trem.cpp
    trem.h
)

# Conecta o executável com os módulos do Qt
target_link_libraries(trabalho2so PRIVATE Qt6::Widgets)