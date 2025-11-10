/**
 * @file mqtt.h
 * @brief A simplified, and modernized interface for MQTT.
 * 
 * For the first iteration, to simplify the implementation, assume:
 * - All publish operations block until completed
 * - Subscriptions are handled asynchronously
 * 
 *    Plan
 * ```
 * Client client;
 * 
 * // 1) How to handle incoming subscription messages
 * client.sub_callback([](const Message& msg, void* usr_data){
 *     std::cout << msg.topic() << std::endl;
 * });
 * 
 * // 2) Connect
 * client.connect("mqtt://test.mosquitto.org:1883");
 * 
 * // 3) Subscribe
 * client.subscribe("simply/unique/path")
 * 
 * // 4) Start publishing
 * client.publish("simply/unique/path", "payload");
 * client("simply/unique/path") << "payload2";
 * ```
 */
#include <exception>
#include <functional>
#include <memory>
#include <string>
#include <string_view>

namespace simply {
namespace mqtt {
/**
 *    Message
 * @brief Used for MQTT messages received from some subscription
 */
struct Message {
    std::string_view topic;
    std::string_view payload;
};

/**
 *    Will
 * @brief Used to set the "last will and testament" for MQTT
 */
struct Will {
    std::string topic;
    std::string payload;
};

/**
 *    Client
 * @brief A class to simplify working with MQTT
 * 
 * Connects on construction, disconnects on destruction
 */
class Client {
    public:
        class ClientTopic;

    public:
        /// @brief Connect
        Client(const std::string& hostname, const Will& lwt={});

        /// @brief Set the callback used to handle received messages
        ///
        /// Must be connected
        /// @param cb Callback - use lambda capture for any necessary context
        Client& sub_callback(std::function<void(const Message&)> cb);

        /// @brief Publish a packet to the broker 
        void publish(const std::string_view& topic, const std::string_view& payload, int qos=1, bool retained=false);

        /// @brief Subscribe to a topic from the broker 
        void subscribe(const std::string_view& topic, int qos=1);

        /// @brief Unsubscribe from a topic
        void unsubscribe(const std::string_view& topic);

        /// @brief Allow iostream-like publishing of messages 
        /// @param topic What topic to publish on subsequent <<
        ClientTopic operator()(std::string topic);

    protected:
        class Impl;
        std::shared_ptr<Impl> pimpl_;

    public:
        class ClientTopic {
            public:
                /// @brief Publish a payload to this topic
                ClientTopic& operator<<(const std::string_view& payload);

                /// @brief Publish a payload to this topic 
                ClientTopic& operator<<(std::string&& payload);

                /// @brief Publish a payload to this topic
                ClientTopic& operator<<(const char* payload);
                
            protected:
            friend Client;
                std::string topic_;
                std::weak_ptr<Client::Impl> pimpl_;

                // Allow client to create an instance of this
                ClientTopic(std::weak_ptr<Impl> pimpl, std::string&& topic);
        };
};

/**
 *    MqttException
 * @brief Base class of all exceptions thrown by this library
 */
class MqttException: public std::exception {
    private:
        std::string msg_;
        int reason_;

    protected:
        MqttException(const std::string& cls, const std::string& msg, int rc=0) noexcept: msg_(cls+": "+msg), reason_(rc) { }

    public:
        const char* what() const noexcept {
            return msg_.c_str();
        }

        int reason_code() const noexcept {
            return reason_;
        }
};

/**
 *    ConnectError
 * @brief When the client fails to connect
 */
class ConnectError: public MqttException {
    public:
        ConnectError(const std::string& msg, int rc=0): MqttException("ConnectError", msg, rc) { }
};

/**
 *    PublishError
 * @brief When the client fails to publish
 */
class PublishError: public MqttException {
    public:
        PublishError(const std::string& msg, int rc=0): MqttException("PublishError", msg, rc) { }
};

/**
 *    SubscribeError
 * @brief When the client fails to subscribe
 */
class SubscribeError: public MqttException {
    public:
        SubscribeError(const std::string& msg, int rc=0): MqttException("SubscribeError", msg, rc) { }
};
}
}