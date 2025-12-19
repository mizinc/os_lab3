cmake_minimum_required(VERSION 3.10.0)
project(oslab3)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Указываем, что исходные файлы находятся в src
set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Добавляем исполняемые файлы с указанием полных путей
add_executable(oslab3 ${SOURCE_DIR}/main.c)
add_executable(child1 ${SOURCE_DIR}/child1.c)
add_executable(child2 ${SOURCE_DIR}/child2.c)

# Добавляем директорию src как включаемую для заголовочных файлов
target_include_directories(oslab3 PRIVATE ${SOURCE_DIR})
target_include_directories(child1 PRIVATE ${SOURCE_DIR})
target_include_directories(child2 PRIVATE ${SOURCE_DIR})

# Добавляем зависимости от заголовочного файла
set_target_properties(oslab3 child1 child2 PROPERTIES
    LINK_DEPENDS ${SOURCE_DIR}/shared.h
)

# Подключаем необходимые библиотеки
find_package(Threads REQUIRED)

# Для Linux добавляем библиотеку rt для shm_open
if(UNIX AND NOT APPLE)
    target_link_libraries(oslab3 Threads::Threads rt)
    target_link_libraries(child1 Threads::Threads rt)
    target_link_libraries(child2 Threads::Threads rt)
else()
    target_link_libraries(oslab3 Threads::Threads)
    target_link_libraries(child1 Threads::Threads)
    target_link_libraries(child2 Threads::Threads)
endif()

# Альтернативный вариант: использовать переменные для исходных файлов
# set(MAIN_SRC ${SOURCE_DIR}/main.c)
# set(CHILD1_SRC ${SOURCE_DIR}/child1.c)
# set(CHILD2_SRC ${SOURCE_DIR}/child2.c)
# set(HEADER ${SOURCE_DIR}/shared.h)
#
# add_executable(oslab3 ${MAIN_SRC})
# add_executable(child1 ${CHILD1_SRC})
# add_executable(child2 ${CHILD2_SRC})