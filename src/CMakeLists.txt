add_library(Mqtt STATIC
    simply/paho_mqtt.cpp
)

target_include_directories(Mqtt PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(Mqtt PRIVATE paho-mqttpp3-static)

add_library(simply::mqtt ALIAS Mqtt)