cmake_minimum_required(VERSION 3.16)

project(Yanagi-server VERSION 0.0.0 LANGUAGES CXX)

# ---- C++ standard --------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---- Executable ----------------------------------------------
add_executable(yanagi-server
    src/main.cpp
    src/server.cpp
    src/infoRetriever.cpp
    src/helpers.cpp
)

# ---- Version -------------------------------------------------
target_compile_definitions(yanagi-server PRIVATE
    PROJECT_VERSION="${PROJECT_VERSION}"
)

# ---- Include directories -------------------------------------
target_include_directories(yanagi-server PRIVATE
    include
)

# ---- Linux libraries -----------------------------------------
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

target_link_libraries(yanagi-server PRIVATE
    Threads::Threads
    ${CMAKE_DL_LIBS}
)

# ---- Compiler warnings ---------------------------------------
target_compile_options(yanagi-server PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

# ---- Output directory ----------------------------------------
set(YANAGI_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
    CACHE PATH "Yanagi executable output directory"
)

set_target_properties(yanagi-server PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${YANAGI_OUTPUT_DIRECTORY}"
)