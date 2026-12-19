cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(s15_challenge_ut)

target_sources(app PRIVATE
    src/main.cpp
    ../../../applications/s15_challenge/src/Account.cpp
    ../../../applications/s15_challenge/src/Savings_Account.cpp
    ../../../applications/s15_challenge/src/Checking_Account.cpp
    ../../../applications/s15_challenge/src/Trust_Account.cpp
)

target_include_directories(app PRIVATE
    ../../../applications/s15_challenge/inc
)