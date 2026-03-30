cmake_minimum_required(VERSION 3.15)
project(NalyzerPlus C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files - C++ backend modules (moved from frontend/cpp)
set(BACKEND_SOURCES
    src/main.cpp
    src/server.cpp
    src/db_manager.cpp
    src/xdr_engine.cpp
    src/event_logger.cpp
    src/vpn_monitor.cpp
    src/firewall_manager.cpp
    src/domain_blocker.cpp
    src/dns_server.cpp
    src/antivirus_engine.cpp
    src/threat_intel_manager.cpp
    src/event_log_monitor.cpp
    src/network_tools.cpp
    src/cve_scanner.cpp
    src/mode_manager.cpp
    src/packet_sniffer.cpp
    src/settings_manager.cpp
    src/monitoring_engine.cpp
    src/rdp_handler.cpp
    src/auth_manager.cpp
    src/sys_monitor.cpp
    src/security_scanner.cpp
    third_party/sqlite3.c
)

# Create backend executable
add_executable(nalyzer_backend ${BACKEND_SOURCES})

target_include_directories(nalyzer_backend PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party 
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# windows.h must not pull winsock.h before winsock2.h (httplib + Winsock 2).
target_compile_definitions(nalyzer_backend PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX _WINSOCKAPI_)

target_link_libraries(nalyzer_backend PRIVATE ws2_32 Iphlpapi Wtsapi32 wevtapi gdiplus shlwapi Dnsapi Bcrypt)

# MinGW specific settings
if(MINGW)
    target_compile_options(nalyzer_backend PRIVATE -Wall -O2 -Wno-cpp -Wno-unknown-pragmas -Wno-unused-variable)
    target_compile_options(nalyzer_backend PRIVATE $<$<COMPILE_LANGUAGE:C>:-Wno-unused-but-set-variable>)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static")
endif()

if(MSVC)
    target_compile_options(nalyzer_backend PRIVATE /wd4005)
    target_link_options(nalyzer_backend PRIVATE
        "/MANIFEST:EMBED"
        "/MANIFESTINPUT:${CMAKE_CURRENT_SOURCE_DIR}/src/app.manifest"
        "/MANIFESTUAC:level='requireAdministrator'"
    )
endif()
