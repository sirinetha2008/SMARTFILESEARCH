cmake_minimum_required(VERSION 3.16)
project(SmartIndexBackend LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(USE_CROW "Enable Crow REST API framework via FetchContent" OFF)

find_package(Threads REQUIRED)

set(CORE_SOURCES
    member1_hashing/HashTable.cpp
    member1_hashing/ExactSearch.cpp
    member2_avl/AVLTree.cpp
    member2_avl/SmartSearch.cpp
    member3_bst/BST.cpp
    member3_bst/RecordOrdering.cpp
    member4_history/LinkedList.cpp
    member4_history/HistoryManager.cpp
    member4_history/FileStorage.cpp
    member5_integration/RecordManager.cpp
    member5_integration/ApiRoutes.cpp
)

add_library(smartindex_core STATIC ${CORE_SOURCES})
target_include_directories(smartindex_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(smartindex_core PUBLIC Threads::Threads)

# Main REST API server executable
add_executable(smartindex_server member5_integration/main.cpp)
target_link_libraries(smartindex_server PRIVATE smartindex_core)

if(USE_CROW)
    include(FetchContent)
    FetchContent_Declare(
        asio
        GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
        GIT_TAG asio-1-28-0
    )
    FetchContent_Declare(
        Crow
        GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
        GIT_TAG v1.2.0
    )
    FetchContent_MakeAvailable(asio Crow)
    target_compile_definitions(smartindex_server PRIVATE SMARTINDEX_USE_CROW)
    target_include_directories(smartindex_server PRIVATE ${asio_SOURCE_DIR}/asio/include)
    target_link_libraries(smartindex_server PRIVATE Crow::Crow)
endif()

# Separate Unit Test Executables (one per team member)
enable_testing()

add_executable(test_hashing member1_hashing/test_hashing.cpp)
target_link_libraries(test_hashing PRIVATE smartindex_core)
add_test(NAME HashingTests COMMAND test_hashing)

add_executable(test_avl member2_avl/test_avl.cpp)
target_link_libraries(test_avl PRIVATE smartindex_core)
add_test(NAME AVLTests COMMAND test_avl)

add_executable(test_bst member3_bst/test_bst.cpp)
target_link_libraries(test_bst PRIVATE smartindex_core)
add_test(NAME BSTTests COMMAND test_bst)

add_executable(test_history member4_history/test_history.cpp)
target_link_libraries(test_history PRIVATE smartindex_core)
add_test(NAME HistoryTests COMMAND test_history)

add_executable(test_integration member5_integration/test_integration.cpp)
target_link_libraries(test_integration PRIVATE smartindex_core)
add_test(NAME IntegrationTests COMMAND test_integration)
