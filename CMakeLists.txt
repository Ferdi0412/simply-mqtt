cmake_minimum_required(VERSION 3.14)
project(SimplyMqtt)


add_subdirectory(deps)

add_subdirectory(src)


option(SIMPLY_MQTT_EXAMPLES "Build examples" ${PROJECT_IS_TOP_LEVEL})

if ( SIMPLY_MQTT_EXAMPLES )
    add_subdirectory(examples)
endif()