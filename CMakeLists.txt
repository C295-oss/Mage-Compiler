cmake_minimum_required(VERSION 3.16)
project(myparser C CXX)

find_package(BISON REQUIRED)
find_package(FLEX REQUIRED)
find_package(LLVM REQUIRED CONFIG)

BISON_TARGET(
    Mage
    src/parser.y
    ${CMAKE_CURRENT_BINARY_DIR}/parser.tab.c
    DEFINES_FILE ${CMAKE_CURRENT_BINARY_DIR}/parser.tab.h
)

FLEX_TARGET(
    Lexer
    src/lexer.l
    ${CMAKE_CURRENT_BINARY_DIR}/lex.yy.c
)

ADD_FLEX_BISON_DEPENDENCY(Lexer Mage)

llvm_map_components_to_libnames(llvm_libs 
    support 
    core 
    irreader 
    all
)

include_directories(${LLVM_INCLUDE_DIRS})
link_directories(${LLVM_LIBRARY_DIRS})
add_definitions(${LLVM_DEFINITIONS})

add_executable(mage
    src/main.cpp
    src/ast.c
    src/semantic_analysis.c
    src/semantic_type_checking.c
    src/ir.cpp
    src/error_handling.c
    src/symbol.c
    ${BISON_Mage_OUTPUTS}
    ${FLEX_Lexer_OUTPUTS}
)

target_include_directories(mage PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}
    ${LLVM_INCLUDE_DIRS}
)

target_link_libraries(mage PRIVATE LLVM)
target_compile_options(mage PUBLIC ${LLVM_DEFINITIONS})
set(CMAKE_POSITION_INDEPENDENT_CODE ON)


message(STATUS "LLVM Libraries: ${llvm_libs}")
message(STATUS "LLVM Lib Dirs: ${LLVM_LIBRARY_DIRS}")
