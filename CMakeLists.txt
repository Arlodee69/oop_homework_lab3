cmake_minimum_required(VERSION 3.10)
project(FigureLibrary)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")

include_directories(include)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.17.0
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(figure_lib
    src/figure.cpp
    src/pentagon.cpp
    src/hexagon.cpp
    src/octagon.cpp
    src/list.cpp
    src/point.cpp
)

enable_testing()

# --- ИСПРАВЛЕНО: добавлен основной исполняемый файл ---
add_executable(figures main.cpp) # <--- Теперь main.cpp компилируется отдельно
target_link_libraries(figures figure_lib) # <--- Связываем с нашей библиотекой

# --- ИСПРАВЛЕНО: тесты компилируются отдельно ---
add_executable(figure_tests test/test_figures.cpp)
target_link_libraries(figure_tests figure_lib gtest_main)

add_test(NAME FigureLibraryTests COMMAND figure_tests)