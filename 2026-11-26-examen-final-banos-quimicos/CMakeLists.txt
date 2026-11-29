cmake_minimum_required(VERSION 3.16)

project(qbgotec LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

option(ENABLE_COVERAGE "Instrumentar para cobertura con gcov" OFF)
if(ENABLE_COVERAGE)
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

find_package(GTest REQUIRED)

add_library(qbgotec_core STATIC
    src/App.cpp
    src/Channels.cpp
    src/Client.cpp
    src/ClientService.cpp
    src/Contact.cpp
    src/Date.cpp
    src/DomainError.cpp
    src/FileLogger.cpp
    src/Invoice.cpp
    src/InvoiceService.cpp
    src/LoggingMessage.cpp
    src/MessageCatalog.cpp
    src/MessageFactory.cpp
    src/Money.cpp
    src/Notification.cpp
    src/PortableRestroom.cpp
    src/Rental.cpp
    src/RentalService.cpp
    src/Repositories.cpp
    src/RestroomService.cpp
    src/Scheduler.cpp
    src/SimulatedClock.cpp
    src/System.cpp
    src/SystemDate.cpp
    src/Text.cpp
)
target_include_directories(qbgotec_core PUBLIC include)

add_executable(qbgotec src/main.cpp)
target_link_libraries(qbgotec PRIVATE qbgotec_core)

enable_testing()

add_executable(qbgotec_tests
    tests/adapters_test.cpp
    tests/app_test.cpp
    tests/client_test.cpp
    tests/contact_test.cpp
    tests/date_test.cpp
    tests/invoice_test.cpp
    tests/money_test.cpp
    tests/rental_service_test.cpp
    tests/rental_test.cpp
    tests/repositories_test.cpp
    tests/restroom_test.cpp
    tests/scheduler_test.cpp
)
target_include_directories(qbgotec_tests PRIVATE tests)
target_link_libraries(qbgotec_tests PRIVATE qbgotec_core GTest::gtest GTest::gtest_main)

add_test(NAME qbgotec_tests COMMAND qbgotec_tests)
