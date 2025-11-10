/// @file paho_mqtt.cpp
/// @brief Implementations for mqtt.h using the @b paho c++ library
#include "mqtt.h"

#include "mqtt/async_client.h"

#include <atomic>
#include <condition_variable>
#include <mutex>

namespace simply::mqtt {
class _Callback: public virtual ::mqtt::callback {
    std::weak_ptr<Client::Impl> client_;

    public:
        _Callback(std::weak_ptr<Client::Impl> client): client_(client) { } 

        void message_arrived(::mqtt::const_message_ptr msg) override;
}

class Client::Impl {
    protected:
    friend _Callback;
        ::mqtt::async_client client_;
        _Callback cb_cls_;

        std::function<void(const Message&)> cb_;
        void* usr_data_;
        std::mutex mutex_;

    public:
        // Connect
        Impl(const std::string& hostname): client_(hostname, ""), cb_cls_(this) {
            
        }

        // Disconnect
        ~Impl() {

        }

        void set_cb()
};

void _Callback::message_arrived(::mqtt::const_message_ptr msg) override {
    if ( auto client = client_.lock() ) {
        std::lock_guard<std::mutex> lock(client->mutex_);
        if ( !client->cb_ ) 
            return;

        Message smsg;
        smsg.topic = msg.get_topic();
        smsg.payload = msg.get_payload_str();
        client->cb(smsg, client->usr_data_);
    }
}

}