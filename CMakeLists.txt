cmake_minimum_required(VERSION 3.21)
project(MonJeux LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if (MSVC)
  add_compile_options(/utf-8)   # pour les accents
endif()

# Logique du jeu, sans SFML
add_library(logique logique/Jeu.cpp)
target_include_directories(logique PUBLIC logique)

add_executable(test_logique tests/test_logique.cpp)
target_link_libraries(test_logique PRIVATE logique)

option(AVEC_SFML "Compiler le jeu graphique" ON)
if (AVEC_SFML)
  find_package(SFML 3 COMPONENTS Graphics Audio REQUIRED)
  add_executable(MonJeux main.cpp affichage/Interface.cpp affichage/Audio.cpp)
  target_include_directories(MonJeux PRIVATE affichage)
  target_link_libraries(MonJeux PRIVATE logique SFML::Graphics SFML::Audio)
  # copie le dossier ressources (image du menu) a cote de l'executable
  add_custom_command(TARGET MonJeux POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/ressources $<TARGET_FILE_DIR:MonJeux>/ressources)
  if (WIN32)   # copie les DLL de SFML a cote de l'executable
    add_custom_command(TARGET MonJeux POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
              $<TARGET_RUNTIME_DLLS:MonJeux> $<TARGET_FILE_DIR:MonJeux>
      COMMAND_EXPAND_LISTS)
  endif()
endif()
