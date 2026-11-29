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

set(DOMAIN_SOURCES
    src/domain/Client.cpp
    src/domain/Contact.cpp
    src/domain/Date.cpp
    src/domain/DomainError.cpp
    src/domain/Invoice.cpp
    src/domain/Money.cpp
    src/domain/Notification.cpp
    src/domain/PortableRestroom.cpp
    src/domain/Rental.cpp
)

set(APPLICATION_SOURCES
    src/application/ClientService.cpp
    src/application/InvoiceService.cpp
    src/application/RentalService.cpp
    src/application/RestroomService.cpp
    src/application/Scheduler.cpp
    src/application/Seeder.cpp
)

set(ADAPTER_SOURCES
    src/adapters/App.cpp
    src/adapters/Channels.cpp
    src/adapters/ChannelMessageFactory.cpp
    src/adapters/ClockCli.cpp
    src/adapters/FileDate.cpp
    src/adapters/FileLogger.cpp
    src/adapters/FileSeedStore.cpp
    src/adapters/InMemoryRepositories.cpp
    src/adapters/LoggingMessage.cpp
    src/adapters/SeedCli.cpp
    src/adapters/SimulatedClock.cpp
    src/adapters/SystemDate.cpp
)

set(COMPOSITION_SOURCES
    src/composition/System.cpp
)

set(SHARED_SOURCES
    src/shared/MessageCatalog.cpp
    src/shared/Text.cpp
)

add_library(qbgotec_core STATIC
    ${DOMAIN_SOURCES}
    ${APPLICATION_SOURCES}
    ${ADAPTER_SOURCES}
    ${COMPOSITION_SOURCES}
    ${SHARED_SOURCES}
)
target_include_directories(qbgotec_core PUBLIC include)

add_executable(qbgotec src/main.cpp)
target_link_libraries(qbgotec PRIVATE qbgotec_core)

add_executable(qbgotec-clock src/main_clock.cpp)
target_link_libraries(qbgotec-clock PRIVATE qbgotec_core)

add_executable(qbgotec-seed src/main_seed.cpp)
target_link_libraries(qbgotec-seed PRIVATE qbgotec_core)

enable_testing()

add_executable(qbgotec_tests
    tests/domain/client_test.cpp
    tests/domain/contact_test.cpp
    tests/domain/date_test.cpp
    tests/domain/invoice_test.cpp
    tests/domain/money_test.cpp
    tests/domain/rental_test.cpp
    tests/domain/restroom_test.cpp

    tests/application/rental_service_test.cpp
    tests/application/scheduler_test.cpp
    tests/application/seeder_test.cpp

    tests/adapters/adapters_test.cpp
    tests/adapters/clock_cli_test.cpp
    tests/adapters/file_date_test.cpp
    tests/adapters/file_seed_store_test.cpp
    tests/adapters/seed_cli_test.cpp
    tests/adapters/repositories_test.cpp

    tests/integration/app_test.cpp
)
target_include_directories(qbgotec_tests PRIVATE tests)
target_link_libraries(qbgotec_tests PRIVATE qbgotec_core GTest::gtest GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(qbgotec_tests)
