cmake_minimum_required(VERSION 3.15)
project(ParkingCitationSystem VERSION 1.0.0 LANGUAGES C CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# SQLite3 Setup
# Check if we have bundled SQLite source
set(SQLITE_SOURCE_DIR "${CMAKE_SOURCE_DIR}/external/sqlite")
message(STATUS "Checking for SQLite at: ${SQLITE_SOURCE_DIR}/sqlite3.c")

if(EXISTS "${SQLITE_SOURCE_DIR}/sqlite3.c")
    message(STATUS "Using bundled SQLite3 from: ${SQLITE_SOURCE_DIR}")
    # Use bundled SQLite
    set(SQLITE_SOURCES ${SQLITE_SOURCE_DIR}/sqlite3.c)
    include_directories(${SQLITE_SOURCE_DIR})
    message(STATUS "SQLITE_SOURCES set to: ${SQLITE_SOURCES}")
else()
    # Try to find system SQLite
    message(STATUS "Bundled SQLite not found, trying system SQLite...")
    find_package(SQLite3 REQUIRED)
    include_directories(${SQLite3_INCLUDE_DIRS})
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/src)
include_directories(${CMAKE_SOURCE_DIR}/external/crow)
include_directories(${CMAKE_SOURCE_DIR}/external/asio)

# Collect shared source files (excluding main.cpp and api server files)
file(GLOB_RECURSE SHARED_SOURCES
    src/models/*.cpp
    src/services/*.cpp
    src/database/*.cpp
    src/utils/*.cpp
)

# API source files
set(API_SOURCES
    src/api/RestAPI.cpp
)

# Create SQLite library separately with permissive flags
if(EXISTS "${SQLITE_SOURCE_DIR}/sqlite3.c")
    add_library(sqlite3_lib STATIC "${SQLITE_SOURCE_DIR}/sqlite3.c")
    # Compile as C code with warnings suppressed
    target_compile_options(sqlite3_lib PRIVATE -w)
    message(STATUS "Created SQLite library (compiling as C)")
endif()

# Create CLI executable
message(STATUS "Creating CLI executable: citation_system")
add_executable(citation_system
    src/main.cpp
    ${SHARED_SOURCES}
)

# Create API server executable
message(STATUS "Creating API server executable: citation_api_server")
add_executable(citation_api_server
    src/api/main_api.cpp
    ${API_SOURCES}
    ${SHARED_SOURCES}
)

# Link libraries for CLI (order matters for MinGW!)
if(WIN32)
    if(TARGET sqlite3_lib)
        target_link_libraries(citation_system sqlite3_lib ws2_32)
    elseif(SQLite3_LIBRARIES)
        target_link_libraries(citation_system ${SQLite3_LIBRARIES} ws2_32)
    else()
        target_link_libraries(citation_system ws2_32)
    endif()
else()
    if(TARGET sqlite3_lib)
        target_link_libraries(citation_system sqlite3_lib)
    elseif(SQLite3_LIBRARIES)
        target_link_libraries(citation_system ${SQLite3_LIBRARIES})
    endif()
endif()

# Link libraries for API server (order matters for MinGW!)
if(WIN32)
    if(TARGET sqlite3_lib)
        target_link_libraries(citation_api_server sqlite3_lib ws2_32 mswsock)
    elseif(SQLite3_LIBRARIES)
        target_link_libraries(citation_api_server ${SQLite3_LIBRARIES} ws2_32 mswsock)
    else()
        target_link_libraries(citation_api_server ws2_32 mswsock)
    endif()
else()
    if(TARGET sqlite3_lib)
        target_link_libraries(citation_api_server sqlite3_lib pthread)
    elseif(SQLite3_LIBRARIES)
        target_link_libraries(citation_api_server ${SQLite3_LIBRARIES} pthread)
    else()
        target_link_libraries(citation_api_server pthread)
    endif()
endif()

# Compile options for CLI
if(MSVC)
    target_compile_options(citation_system PRIVATE /W4)
else()
    target_compile_options(citation_system PRIVATE -Wall -Wextra)
endif()

# Compile options for API server
if(MSVC)
    target_compile_options(citation_api_server PRIVATE /W4)
else()
    target_compile_options(citation_api_server PRIVATE -Wall -Wextra)
endif()

# Copy database directory to build folder
file(COPY ${CMAKE_SOURCE_DIR}/data DESTINATION ${CMAKE_BINARY_DIR})

# Copy schema file to build folder (maintain directory structure)
file(COPY ${CMAKE_SOURCE_DIR}/src/database/schema.sql
     DESTINATION ${CMAKE_BINARY_DIR}/src/database/)

# Print build information
message(STATUS "Building Parking Citation Management System v${PROJECT_VERSION}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
