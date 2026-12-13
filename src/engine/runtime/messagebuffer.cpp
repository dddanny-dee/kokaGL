#include "messagebuffer.h"

void MessageQueue::SetChannel(MessageChannel &channel)
{
    this->channel = &channel;
}

void MessageQueue::SendToChannel(Message &message)
{
    channel->queue.push(message);
}

void MessageChannel::AddListener(MessageQueue &listener)
{
    this->listeners.push_back(&listener);
}

void MessageChannel::Propagate()
{
    for (auto listener : listeners) {
        while (!queue.empty()) {
            if (queue.front().name == listener->name) {
                listener->queue.push(queue.front());
                queue.pop();
            }
        }
        listener->ExecuteMessage();
    }
}
