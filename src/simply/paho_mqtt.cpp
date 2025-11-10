#include "mqtt.h"
#include <mqtt/async_client.h>
#include <mutex>
#include <stdexcept>

namespace simply {
namespace mqtt {

/** --- Client::Impl Declaration --- -------------------------------- */
class Client::Impl {
    public:
        ::mqtt::async_client client_;
        
        std::function<void(const Message&)> callback_;
        std::mutex callback_mutex_;
        
        Impl(const std::string& hostname, const Will& lwt);
        
        ~Impl();
};

/** --- Client Implementation --- ----------------------------------- */
Client::Client(const std::string& hostname, const Will& lwt): pimpl_(std::make_shared<Impl>(hostname, lwt)) { }

Client& Client::sub_callback(std::function<void(const Message&)> cb) {
    std::lock_guard<std::mutex> lock(pimpl_->callback_mutex_);
    pimpl_->callback_ = std::move(cb);
    return *this;
}

void Client::publish(const std::string_view& topic, const std::string_view& payload, int qos, bool retained) {
    try {
        auto msg = ::mqtt::make_message(std::string(topic), std::string(payload));
        msg->set_qos(qos);
        msg->set_retained(retained);
        
        pimpl_->client_.publish(msg)->wait();
    } 
    catch (const ::mqtt::exception& e) {
        throw PublishError(e.what());
    }
}

void Client::subscribe(const std::string_view& topic, int qos) {
    try {
        pimpl_->client_.subscribe(std::string(topic), qos)->wait();
    }
    catch (const ::mqtt::exception& e) {
        throw SubscribeError(e.what());
    }
}

void Client::unsubscribe(const std::string_view& topic) {
    try {
        pimpl_->client_.unsubscribe(std::string(topic))->wait();
    }
    catch (const ::mqtt::exception& e) {
        throw SubscribeError(e.what());
    }
}

Client::ClientTopic Client::operator()(std::string topic) {
    return ClientTopic(pimpl_, std::move(topic));
}

/** --- ClientTopic Implementation --- ------------------------------ */
Client::ClientTopic::ClientTopic(std::weak_ptr<Client::Impl> pimpl, std::string&& topic): topic_(std::move(topic)), pimpl_(pimpl) { }

Client::ClientTopic& Client::ClientTopic::operator<<(const std::string_view& payload) {
    if (auto impl = pimpl_.lock()) {
        try {
            auto msg = ::mqtt::make_message(topic_, std::string(payload));
            msg->set_qos(1);
            
            impl->client_.publish(msg)->wait();
        }
        catch (const ::mqtt::exception& e) {
            throw PublishError(e.what());
        }
    } 
    else {
        throw PublishError("Invalid client...");
    }
    return *this;
}

Client::ClientTopic& Client::ClientTopic::operator<<(std::string&& payload) {
    return *this << std::string_view(payload);
}

Client::ClientTopic& Client::ClientTopic::operator<<(const char* payload) {
    return *this << std::string_view(payload);
}

/** --- Client::Impl Implementation --- ----------------------------- */
Client::Impl::Impl(const std::string& hostname, const Will& lwt): client_(hostname, "") {
    client_.set_message_callback([this](::mqtt::const_message_ptr msg) {
        std::lock_guard<std::mutex> lock(callback_mutex_);
        if (callback_) {
            Message m{
                std::string_view(msg->get_topic()),
                std::string_view(msg->get_payload_str())
            };
            callback_(m);
        }
    });
    
    // Default to clean session w/ automatic reconnect,
    // set Last Will & Testament based on whether it has a topic
    ::mqtt::connect_options opts;
    opts.set_clean_session(true);
    opts.set_automatic_reconnect(true);
    
    if ( lwt.topic.size() > 0 ) {
        ::mqtt::will_options will(lwt.topic, lwt.payload, 1, true);
        opts.set_will(will);
    }

    try {
        client_.connect(opts)->wait();
    }
    catch (const ::mqtt::exception& e) {
        throw ConnectError(e.what());
    }
}

Client::Impl::~Impl() {
    try {
        if (client_.is_connected())
            client_.disconnect()->wait_for(std::chrono::seconds(5));
    }
    catch (...) { }
}

}
}