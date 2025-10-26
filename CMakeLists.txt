\
        cmake_minimum_required(VERSION 3.10)
        project(cvpp VERSION 0.1 LANGUAGES CXX)

        set(CMAKE_CXX_STANDARD 17)
        set(CMAKE_CXX_STANDARD_REQUIRED ON)

        include_directories(${PROJECT_SOURCE_DIR}/include)
        include_directories(${PROJECT_SOURCE_DIR}/third_party)

        add_library(cvpp
            src/image.cpp
            src/filters.cpp
        )

        target_include_directories(cvpp PUBLIC ${PROJECT_SOURCE_DIR}/include)

        add_executable(cvpp_demo src/main.cpp)
        target_link_libraries(cvpp_demo PRIVATE cvpp)
