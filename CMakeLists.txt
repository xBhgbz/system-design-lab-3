cmake_minimum_required(VERSION 3.10)
project(HotelBookingAPI)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PostgreSQL REQUIRED)

if(NOT TARGET PostgreSQL::client)
    add_library(PostgreSQL::client INTERFACE IMPORTED)
    set_target_properties(PostgreSQL::client PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${PostgreSQL_INCLUDE_DIRS}"
        INTERFACE_LINK_LIBRARIES "${PostgreSQL_LIBRARIES}"
    )
endif()

find_package(Poco REQUIRED COMPONENTS
    Foundation
    Net
    Util
    JSON
    Crypto
    Data
    DataPostgreSQL
)

add_executable(api
    src/main.cpp
    src/storage.cpp
    src/handlers.cpp
    src/auth.cpp
)

target_link_libraries(api PRIVATE
    Poco::Foundation
    Poco::Net
    Poco::Util
    Poco::JSON
    Poco::Crypto
    Poco::Data
    Poco::DataPostgreSQL
    ${PostgreSQL_LIBRARIES}
)

target_include_directories(api PRIVATE
    include
    ${PostgreSQL_INCLUDE_DIRS}
)