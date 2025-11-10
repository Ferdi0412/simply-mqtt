add_subdirectory(paho.mqtt.c)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/eclipse-paho-mqtt-c-config.cmake" "
    set(PAHO_MQTT_C_FOUND TRUE)
    set(PAHO_MQTT_C_LIBRARIES paho-mqtt3a)
    set(PAHO_MQTT_C_INCLUDE_DIRS \"${CMAKE_CURRENT_SOURCE_DIR}/paho.mqtt.c/src\")
")

set(CMAKE_PREFIX_PATH "${CMAKE_CURRENT_BINARY_DIR}" ${CMAKE_PREFIX_PATH})

set(PAHO_WITH_MQTT_C ON CACHE BOOL "")
set(PAHO_BUILD_STATIC ON CACHE BOOL "")
set(PAHO_BUILD_SHARED OFF CACHE BOOL "")
set(PAHO_ENABLE_TESTING OFF CACHE BOOL "")
set(PAHO_BUILD_DOCUMENTATION OFF CACHE BOOL "")

set(CMAKE_SKIP_INSTALL_RULES ON)

file(WRITE "${CMAKE_CURRENT_SOURCE_DIR}/paho.mqtt.cpp/cmake/CMakeLists.txt" "
    # Exports disabled for in-tree build
")

add_subdirectory(paho.mqtt.cpp)