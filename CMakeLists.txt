cmake_minimum_required(VERSION 3.23)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_EXTENSIONS ON)

if(CMAKE_EXPORT_COMPILE_COMMANDS)
    # Путь к исходному файлу в папке сборки и к будущей ссылке в корне
    set(SOURCE_FILE "${CMAKE_BINARY_DIR}/compile_commands.json")
    set(LINK_FILE "${CMAKE_SOURCE_DIR}/compile_commands.json")

    # Создаем симлинк на этапе конфигурирования проекта
    if(NOT EXISTS "${LINK_FILE}")
        execute_process(
            COMMAND
                ${CMAKE_COMMAND} -E create_symlink "${SOURCE_FILE}"
                "${LINK_FILE}"
        )
    endif()
endif()

project(PasswordGenerator)

add_executable(pass-gen)

target_sources(
    pass-gen
    PRIVATE main.cpp myRand.cpp lib.cpp
    PUBLIC FILE_SET HEADERS BASE_DIRS . FILES myRand.hpp lib.hpp
)

target_compile_options(
    pass-gen
    PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall
        -Wextra
        -Wpedantic>
)
