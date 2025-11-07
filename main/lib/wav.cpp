#ifndef __WAV_CPP__
#define __WAV_CPP__

#include <stdint.h>
#include <string.h>
#define RECORD_TIME_SECONDS 10
#define SAMPLE_RATE 44100
#define NUM_CHANNELS 1
#define BITS_PER_SAMPLE 16

#define RAW_DATA_SIZE                                                          \
  (SAMPLE_RATE * NUM_CHANNELS * (BITS_PER_SAMPLE / 8) * RECORD_TIME_SECONDS)

#define WAV_HEADER_SIZE 44
#define TOTAL_WAV_SIZE (RAW_DATA_SIZE + WAV_HEADER_SIZE)

typedef struct {
  uint8_t riff[4];
  uint32_t chunkSize;
  uint8_t wave[4];

  // Subchunk
  uint8_t subchunkID[4];
  uint32_t subchunkSize;
  uint16_t audioFormat;
  uint16_t numChannels;
  uint32_t sampleRate;
  uint32_t byteRate;
  uint8_t bytePerBloc;
  uint16_t bitsPerSample;

  // Data
  uint8_t data[256];
  uint32_t subchunk2Size;
} wav_header_t;

wav_header_t create_wav_header(uint8_t data[], uint32_t dataSize) {

  wav_header_t wav_header;

  wav_header = {
      // File header
      .riff = {'R', 'I', 'F', 'F'},
      .chunkSize = TOTAL_WAV_SIZE - 8,
      .wave = {'W', 'A', 'V', 'E'},

      // Subchunk
      .subchunkID = {'F', 'M', 'T', ' '},
      .subchunkSize = 0x10, // 16 bytes
      .audioFormat = 0x1,   // PCM Integer
      .numChannels = 0x1,
      .sampleRate = SAMPLE_RATE,
      .byteRate = SAMPLE_RATE * BITS_PER_SAMPLE,
      .bytePerBloc = BITS_PER_SAMPLE / 8,
      .bitsPerSample = BITS_PER_SAMPLE,
      .subchunk2Size = dataSize,
  };

  memcpy(wav_header.data, data,
         dataSize > sizeof(wav_header.data) ? sizeof(wav_header.data)
                                            : dataSize);
  return wav_header;
}

#endif
