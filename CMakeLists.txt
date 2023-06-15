# Set minimum CMAKE
cmake_minimum_required(VERSION 3.13 FATAL_ERROR)

set(CMAKE_VERBOSE_MAKEFILE ON)

project( myProject )

# require C++14
set( CMAKE_CXX_STANDARD 14 )
set( CMAKE_CXX_EXTENSIONS OFF )
set( CMAKE_CXX_STANDARD_REQUIRED ON )

set( APP_EXECUTABLE myProgram )

set( LIB_NAME myClassLibrary)

# Add the class .cpp and .h files
add_library( ${LIB_NAME} INTERFACE  )
target_sources(${LIB_NAME}
    INTERFACE
        inc/linkedlist.hpp
)

target_include_directories( ${LIB_NAME} INTERFACE inc )

ADD_EXECUTABLE( ${APP_EXECUTABLE} src/linkedlisttest.cpp )
TARGET_LINK_LIBRARIES( ${APP_EXECUTABLE} ${LIB_NAME} )

set_property( DIRECTORY PROPERTY VS_STARTUP_PROJECT ${APP_EXECUTABLE} )

include (CTest)
add_test(${APP_EXECUTABLE}_testGet ${APP_EXECUTABLE} 1)
add_test(${APP_EXECUTABLE}_testSquareBrackets ${APP_EXECUTABLE} 2)
add_test(${APP_EXECUTABLE}_testInsert ${APP_EXECUTABLE} 3)
add_test(${APP_EXECUTABLE}_testRemove ${APP_EXECUTABLE} 4)
add_test(${APP_EXECUTABLE}_testRemoveAllInstances ${APP_EXECUTABLE} 5)

find_program(VALGRIND "valgrind")
if(VALGRIND)
	add_custom_target(valgrind
		COMMAND "${VALGRIND}" --tool=memcheck --leak-check=yes --show-reachable=yes $<TARGET_FILE:${APP_EXECUTABLE}>)
endif()
