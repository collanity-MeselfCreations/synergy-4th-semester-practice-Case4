# =====================================================================
# CMake — описание сборки. Не исходный код на C++.
# =====================================================================

# Минимальная версия CMake. В CMake комментарии начинаются с #.
# Честно, меня этот С++ не перестаёт поражать.
# Какой-то слоёный пирог из диапазона эпох. От диназавров
# до Генеративного ИИ
cmake_minimum_required(VERSION 3.20)

# Имя проекта и используемый язык (CXX означает C++).
project(DataStructuresTests LANGUAGES CXX)

# Выбираем стандарт языка C++17.
# Я пока изучал, чуть ёбу не дал от таких метаморфоз.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)



# =====================================================================
# 1. ПОДКЛЮЧЕНИЕ GOOGLETEST
# =====================================================================

# Если исходники GoogleTest заранее положены в external/googletest,
# используем их. Никаких скачиваний при конфигурации не происходит.
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/googletest/CMakeLists.txt")
    # Для Visual Studio/MSVC: согласуем выбор динамической CRT.
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    add_subdirectory(external/googletest EXCLUDE_FROM_ALL)
else()
    # Иначе ищем уже установленный GoogleTest.
    # REQUIRED означает: без библиотеки конфигурация остановится.
    find_package(GTest REQUIRED)
endif()



# =====================================================================
# 2. КОМПИЛЯЦИЯ ТЕСТОВ БЕЗ КОМПОНОВКИ ИСПОЛНЯЕМОГО ФАЙЛА
# =====================================================================

# OBJECT - объектная библиотека: CMake компилирует каждый .cpp в
# объектный файл (.o или .obj), но не собирает из них программу.
# По заданию реализации методов отсутствуют, поэтому полноценная
# компоновка исполняемого файла сейчас невозможна.
add_library(DataStructuresTests OBJECT
    tests/QueueTests.cpp
    tests/HeapTests.cpp
    tests/BinarySearchTreeTests.cpp
)

# Добавляем папку, где компилятор будет искать Queue.h и другие
# заголовки. PRIVATE: этот путь нужен только указанной цели.
target_include_directories(DataStructuresTests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/interfaces"
)

# Подключаем требования GoogleTest к компиляции (в том числе путь
# к gtest/gtest.h). Для OBJECT это не создаёт исполняемый файл.
# GTest::gtest — имя CMake-цели, предоставляемой GoogleTest.
target_link_libraries(DataStructuresTests PRIVATE GTest::gtest)



# =====================================================================
# 3. БУДУЩИЙ ЗАПУСК (НЕ ЧАСТЬ ТЕКУЩЕГО ЗАДАНИЯ)
# =====================================================================

# Пример для отдельной копии проекта.
# Сначала необходимо определить внутреннее устройство классов
# и реализовать тела методов в соответствующих .cpp-файлах.
# После изменения определений классов необходимо заново
# скомпилировать тесты и реализации с общими заголовками.
# GTest::gtest_main предоставляет готовую функцию main(), которая
# запускает зарегистрированные тесты. Собственную main() тогда писать
# не надо.
#
# add_executable(RunTests
#     implementations/Queue.cpp
#     implementations/Heap.cpp
#     implementations/BinarySearchTree.cpp
# )
# target_include_directories(RunTests PRIVATE interfaces)
# target_link_libraries(RunTests PRIVATE DataStructuresTests GTest::gtest_main)
# enable_testing()
# add_test(NAME AllTests COMMAND RunTests)
