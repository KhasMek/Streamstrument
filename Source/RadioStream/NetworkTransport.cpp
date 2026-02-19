#include "NetworkTransport.h"

NetworkTransport::NetworkTransport()
    : Thread ("StreamstrumentNetwork")
{
}

NetworkTransport::~NetworkTransport()
{
    disconnect();
}

void NetworkTransport::connect (const juce::String& streamUrl)
{
    disconnect();
    url = streamUrl;
    startThread (juce::Thread::Priority::normal);
}

void NetworkTransport::disconnect()
{
    signalThreadShouldExit();
    stopThread (5000);
    connected.store (false);
}

void NetworkTransport::run()
{
    // Build the URL with Icy-MetaData: 0 to suppress inline metadata
    juce::URL streamUrl (url);

    auto inputStream = streamUrl.createInputStream (
        juce::URL::InputStreamOptions (juce::URL::ParameterHandling::inAddress)
            .withConnectionTimeoutMs (10000)
            .withExtraHeaders ("Icy-MetaData: 0\r\n")
    );

    if (inputStream == nullptr)
    {
        if (listener != nullptr)
            listener->onConnectionLost ("Failed to connect to stream");
        return;
    }

    connected.store (true);

    if (listener != nullptr)
        listener->onConnectionEstablished();

    std::vector<uint8_t> readBuffer (chunkSize);

    while (! threadShouldExit())
    {
        auto bytesRead = inputStream->read (readBuffer.data(), chunkSize);

        if (bytesRead <= 0)
        {
            if (inputStream->isExhausted() || threadShouldExit())
                break;

            // Brief pause before retry on empty read
            Thread::sleep (50);
            continue;
        }

        if (listener != nullptr)
            listener->onDataReceived (readBuffer.data(), bytesRead);
    }

    connected.store (false);

    if (! threadShouldExit() && listener != nullptr)
        listener->onConnectionLost ("Stream ended");
}
