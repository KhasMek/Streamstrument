#pragma once

#include <juce_core/juce_core.h>

class NetworkTransport : public juce::Thread
{
public:
    class Listener
    {
    public:
        virtual ~Listener() = default;
        virtual void onDataReceived (const uint8_t* data, int numBytes) = 0;
        virtual void onConnectionEstablished() = 0;
        virtual void onConnectionLost (const juce::String& reason) = 0;
    };

    NetworkTransport();
    ~NetworkTransport() override;

    void setListener (Listener* l) { listener = l; }

    void connect (const juce::String& streamUrl);
    void disconnect();
    bool isConnected() const { return connected.load(); }

private:
    void run() override;

    juce::String url;
    std::atomic<bool> connected { false };
    Listener* listener = nullptr;

    static constexpr int chunkSize = 16384;  // 16KB reads

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NetworkTransport)
};
