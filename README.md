# Simply MQTT
[![C++17](https://img.shields.io/badge/C++-17-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B17)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

This library aims to provide a simple and modern API for MQTT clients in C++.

## Introduction
Currently it is absolute bare-bones, providing *class* `simply::mqtt::Client`, with the following behaviours:
- Connect on constructor and disconnect on destructor
- `iostream` inspired syntax:
    - `client("topic") << "payload1" << "payload2";`
    - This is blocking, such that you know immediately whether publishing succeeded or not
- Callbacks for subscription:
    - `client.sub_callback([](const Message& msg){ std::cout << msg.topic << ": " << msg.payload << std::endl; });`
    - This is callback-based (asynchronous), such that it's set-once and forget

> **Why?**
> *It just works.*
> The goal of this is eventually to have a robust class, with smart defaults, such that users can focus on the "meat and gravy" of their code, rather than spending much time getting familiar with the MQTT protocol or the syntax of the library they are using.

I feel that many existing libraries don't quite achieve this, as they are **C first**. This is a **modern C++ library**. In order to further simplify its use, everything will block (for initial iterations at least).

## Examples
**Subscribing:** 
```c++
#include <simply/mqtt.h>

#include <chrono>
#include <iostream>
#include <thread>

using namespace simply::mqtt;

int main() {
    // Blocks until connected
    Client client("tcp://broker.emqx.io:1883");

    // Define how to handle subscription results
    client.sub_callback([](const Message& msg){
        std::cout << "Received topic: " << msg.topic << std::endl;
        std::cout << "With payload:   " << msg.payload << std::endl;
    });

    // Subscribe to appropriate topic
    client.subscribe("topic");

    // Listen for 10 seconds
    std::this_thread::sleep_for(std::chrono::seconds(10));

    /* client disconnects here... */
}
```

**Publishing:**
```c++
#include <simply/mqtt.h>

using namespace simply::mqtt;

int main() {
    // Blocks until connected
    Client client("tcp://broker.emqx.io:1883");

    // Publish a message
    client("topic") << "payload";

    /* client disconnects here... */
}
```

## Building
I have just started working on this, so the current build requires this repository and **cmake**:

1) Clone repository to your project
```sh
# For non-git projects
cd my_project
git clone git@github.com:Ferdi0412/simply-mqtt.git

# For git projects
cd my_project
git submodule add git@github.com:Ferdi0412/simply-mqtt.git
```

2) Add this as a **cmake** subdirectory in your `CMakeLists.txt`
```txt
add_subdirectory(simply-mqtt)

target_link_libraries(target PRIVATE mqtt)
```

Eventually the goal is to make this available through `FetchContent`, but the above will work for the current, rough version of this library.

## Smart defaults
To provide a simple API, the "defaults" should be appropriately set for most usage. Eventually more features and functions will be added to provide better control for when these options are inappropriate, but for most users first-time users, I believe the following to be appropriate: 
- *Quality of Service*: 
    - `1` for publishing
    - `0` for subscribing
- *Retain*: `false`

## Dependencies
Uses the Paho libraries by the Eclipse Foundation.
- [Eclipse Paho C Library](https://github.com/eclipse-paho/paho.mqtt.c)
- [Eclipse Paho C++ Library](https://github.com/eclipse-paho/paho.mqtt.cpp)

Both of these are licensed under `EDL-1.0` (see [NOTICE](NOTICE) file). Both are included as Git submodules.