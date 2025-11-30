cmake_minimum_required(VERSION 3.16)
project(FilamentTrackerQt VERSION 3.0.7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6 - try with Charts first, fallback without if not available
find_package(Qt6 6.0 COMPONENTS Widgets Sql REQUIRED)
find_package(Qt6 6.0 COMPONENTS Charts)

# Enable automatic handling of Qt resources
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Source files
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/database.cpp
    src/addfilamentdialog.cpp
    src/searchdialog.cpp
)

# Header files
set(HEADERS
    src/mainwindow.h
    src/database.h
    src/addfilamentdialog.h
    src/searchdialog.h
)

# Add Charts files if available
if(Qt6Charts_FOUND)
    list(APPEND SOURCES src/costanalysisdialog.cpp)
    list(APPEND HEADERS src/costanalysisdialog.h)
endif()

# UI files
set(UI_FILES
    ui/mainwindow.ui
    ui/addfilamentdialog.ui
    ui/costanalysisdialog.ui
    ui/searchdialog.ui
)

# Resource files
set(RESOURCES
    resources/filamenttracker.qrc
)

# Create executable
add_executable(FilamentTrackerQt ${SOURCES} ${HEADERS} ${UI_FILES} ${RESOURCES})

# Link Qt libraries
target_link_libraries(FilamentTrackerQt PRIVATE
    Qt6::Widgets
    Qt6::Sql
)

# Add Charts if available
if(Qt6Charts_FOUND)
    target_link_libraries(FilamentTrackerQt PRIVATE Qt6::Charts)
    target_compile_definitions(FilamentTrackerQt PRIVATE HAVE_CHARTS)
    message(STATUS "Qt6 Charts found - enabling chart features")
else()
    message(STATUS "Qt6 Charts not found - disabling chart features")
endif()

# Install targets
install(TARGETS FilamentTrackerQt
    RUNTIME DESTINATION bin
)