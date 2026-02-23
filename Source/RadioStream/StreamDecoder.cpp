#include "StreamDecoder.h"
#include "Mp3Decoder.h"
#include "AacDecoder.h"
#include "OggDecoder.h"

AudioCodec detectCodec (const uint8_t* data, int size)
{
    // Scan for sync patterns in the first 8KB
    auto scanLimit = juce::jmin (size, 8192);

    for (int i = 0; i < scanLimit; ++i)
    {
        if (i + 1 < scanLimit && data[i] == 0xFF)
        {
            auto secondByte = data[i + 1];

            // ADTS AAC sync: 0xFFF with layer == 0
            // Byte layout: 1111 1111 | 1111 Lxxx  (L = layer bit must be 0 for AAC)
            if ((secondByte & 0xF0) == 0xF0 && (secondByte & 0x06) == 0x00)
                return AudioCodec::Aac;

            // MP3 sync: 0xFFE0 mask with MPEG layer != 0
            // Byte layout: 1111 1111 | 111x xxxx  with layer bits (0x06) != 0
            if ((secondByte & 0xE0) == 0xE0 && (secondByte & 0x06) != 0x00)
                return AudioCodec::Mp3;
        }

        // Ogg sync: literal "OggS"
        if (i + 3 < scanLimit
            && data[i] == 'O' && data[i + 1] == 'g'
            && data[i + 2] == 'g' && data[i + 3] == 'S')
        {
            return AudioCodec::OggVorbis;
        }
    }

    return AudioCodec::Unknown;
}

std::unique_ptr<StreamDecoder> createDecoder (AudioCodec codec)
{
    switch (codec)
    {
        case AudioCodec::Mp3:       return std::make_unique<Mp3Decoder>();
        case AudioCodec::Aac:       return std::make_unique<AacDecoder>();
        case AudioCodec::OggVorbis: return std::make_unique<OggDecoder>();
        case AudioCodec::Unknown:   return nullptr;
    }

    return nullptr;
}
