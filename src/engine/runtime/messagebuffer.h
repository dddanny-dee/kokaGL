#ifndef MESSAGEBUFFER_H
#define MESSAGEBUFFER_H

#include <vector>
#include <queue>
#include <string>

#include <array>

#include <variant>
struct Message {
    std::string name = "NO_ONE";
    std::string message;
    std::variant<
        std::array<float, 3>,
        std::array<float, 2>
    > payload;
};

class MessageQueue {
protected:
    MessageQueue() = default;
    void SetChannel(MessageChannel& channel);
    void SendToChannel(Message& message);
    ~MessageQueue() = default;

    virtual void ExecuteMessage() = 0;

    std::string name;
    std::queue<Message> queue;
private:
    MessageChannel* channel = nullptr;

    friend class MessageChannel;
};

class MessageChannel {  
public:
    MessageChannel() = default;
    void AddListener(MessageQueue& listener);
    void Propagate();
    ~MessageChannel() = default;

    std::queue<Message> queue;
    std::vector<MessageQueue*> listeners;
};

#endif