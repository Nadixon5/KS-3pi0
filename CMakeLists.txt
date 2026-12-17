cmake_minimum_required(VERSION 3.16)

project(KS3Pi0_Analysis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ROOT REQUIRED COMPONENTS
    Core
    RIO
    Tree
    Hist
    Graf
    Gpad
    Physics
)

add_executable(ks3pi0
    src/main.cpp
    src/BranchBinder.cpp
    src/Selection.cpp
)

target_include_directories(ks3pi0 PRIVATE include)

target_link_libraries(ks3pi0 PRIVATE
    ROOT::Core
    ROOT::RIO
    ROOT::Tree
    ROOT::Hist
    ROOT::Graf
    ROOT::Gpad
    ROOT::Physics
)