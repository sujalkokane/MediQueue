cmake_minimum_required(VERSION 3.16)

project(MediQueue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(MediQueueUI mediqueue_ui.cpp patient_queue.cpp)
target_link_libraries(MediQueueUI PRIVATE Qt6::Widgets)
