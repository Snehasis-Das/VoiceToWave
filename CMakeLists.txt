cmake_minimum_required(VERSION 3.21)
project(app)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Widgets
    Multimedia
)

set(SOURCE_DIR ${PROJECT_SOURCE_DIR}/src)
file(GLOB_RECURSE SOURCES "${SOURCE_DIR}/*.cpp" "${SOURCE_DIR}/*.h")

add_executable(${PROJECT_NAME} ${SOURCES} ${QML_RESOURCES})

target_link_libraries(${PROJECT_NAME}  Qt6::Core Qt6::Widgets Qt6::Multimedia)