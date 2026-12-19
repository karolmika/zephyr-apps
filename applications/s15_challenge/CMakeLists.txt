cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(s15_challenge)

target_sources(app PRIVATE  main.cpp 
                            src/Account.cpp
                            src/Savings_Account.cpp
                            src/Checking_Account.cpp
                            src/Trust_Account.cpp
)

target_include_directories(app PRIVATE inc)