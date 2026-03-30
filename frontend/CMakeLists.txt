cmake_minimum_required(VERSION 3.20)
project(NalyzerPlusFrontend VERSION 3.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Quick
    QuickControls2
    Network
)

# Backend sources (moved from frontend/cpp to backend/src)
set(BACKEND_SOURCES
    ${CMAKE_SOURCE_DIR}/../backend/src/qt611backendbridge.cpp
    ${CMAKE_SOURCE_DIR}/../backend/src/qt611backendbridge.h
    ${CMAKE_SOURCE_DIR}/../backend/src/processmodel.cpp
    ${CMAKE_SOURCE_DIR}/../backend/src/processmodel.h
    ${CMAKE_SOURCE_DIR}/../backend/src/networkmodel.cpp
    ${CMAKE_SOURCE_DIR}/../backend/src/networkmodel.h
    ${CMAKE_SOURCE_DIR}/../backend/src/telemetrymodel.cpp
    ${CMAKE_SOURCE_DIR}/../backend/src/telemetrymodel.h
    ${CMAKE_SOURCE_DIR}/../backend/src/settingsmanager.cpp
    ${CMAKE_SOURCE_DIR}/../backend/src/settingsmanager.h
    ${CMAKE_SOURCE_DIR}/../backend/src/utils.cpp
    ${CMAKE_SOURCE_DIR}/../backend/src/utils.h
    ${CMAKE_SOURCE_DIR}/../backend/src/glasscard.cpp
    ${CMAKE_SOURCE_DIR}/../backend/src/glasscard.h
    ${CMAKE_SOURCE_DIR}/../backend/src/glassbutton.cpp
    ${CMAKE_SOURCE_DIR}/../backend/src/glassbutton.h
    ${CMAKE_SOURCE_DIR}/../backend/src/themehelper.h
    ${CMAKE_SOURCE_DIR}/../backend/src/utilshelper.h
)

# Frontend main - correct path from project root
set(FRONTEND_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
)

# Resources - qrc in project root
set(RESOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/resources.qrc
)

# Create executable with correct name
qt_add_executable(analyzer_frontend
    ${FRONTEND_SOURCES}
    ${BACKEND_SOURCES}
    ${RESOURCES}
)

# Include directories
target_include_directories(analyzer_frontend PRIVATE
    ${CMAKE_SOURCE_DIR}/../backend/src
)

# Link Qt libraries
target_link_libraries(analyzer_frontend PRIVATE
    Qt6::Core
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Network
)

# Windows settings
if(WIN32)
    set_target_properties(analyzer_frontend PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
    target_compile_definitions(analyzer_frontend PRIVATE
        QT_ENABLE_HIGHDPI_SCALING
        WIN32_LEAN_AND_MEAN
        NOMINMAX
    )
    target_link_libraries(analyzer_frontend PRIVATE ws2_32)
endif()

# Deploy Qt DLLs
if(WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt6 HINTS ${Qt6_DIR}/../../../bin)
    if(NOT WINDEPLOYQT_EXECUTABLE)
        find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS ${Qt6_DIR}/../../../bin)
    endif()
    
    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET analyzer_frontend POST_BUILD
            COMMAND ${WINDEPLOYQT_EXECUTABLE}
                --release
                --no-translations
                --no-system-d3d-compiler
                --no-opengl-sw
                $<TARGET_FILE:analyzer_frontend>
            COMMENT "Deploying Qt libraries"
        )
    endif()
endif()

# Installation
install(TARGETS analyzer_frontend
    RUNTIME DESTINATION bin
)
