#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

#include <simply/mqtt.h>

using namespace std::chrono_literals;
using namespace simply::mqtt;

int main() {
    std::atomic<bool> received = false;

    // Connects immediately
    Client client("tcp://broker.emqx.io:1883");

    // Set on-subscription callback
    client.sub_callback([&received](const Message& msg) {
        if ( msg.topic == "simply/unique/path" )
            received = true;
    });

    // Subscribe to topic
    client.subscribe("simply/unique/path");
    
    // Publish a message to the topic
    client("simply/unique/path") << "Payload";

    // Wait for response
    for ( int i = 0; i < 100 && !received; i++ )
        std::this_thread::sleep_for(100ms);

    // Verify topic received
    if ( received )
        std::cout << "Received on topic 'simply/unique/path'!" << std::endl;
    else
        std::cout << "Did not receive in time..." << std::endl;
}