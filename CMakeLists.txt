cmake_minimum_required(VERSION 3.8)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project("Arcanoid")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Вариант 1: если SFML установлен в системе / через vcpkg
find_package(SFML 2.5 COMPONENTS graphics window system QUIET)

# Вариант 2: если SFML не найден, CMake сам скачает SFML 2.6.x
if (NOT SFML_FOUND)
  include(FetchContent)
  FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.1
  )
  FetchContent_MakeAvailable(SFML)
endif()

add_subdirectory("Arcanoid")
