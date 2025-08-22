#pragma once

#include <cstring>
#include <memory>

#include "OutputStream.h"

namespace BetterIO {
class BufferOutputStream : public OutputStream {

  public:
    BufferOutputStream(std::shared_ptr<OutputStream> os,
                       int bufferSize = 8196) {
        capacity = bufferSize;
        buffer = std::make_unique<char[]>(bufferSize);
        current = 0;

        this->os = os;
    }

    virtual ~BufferOutputStream(){
        nonRecursiveFlush();
    }

    void write(const int &byte) override {
        if (current >= capacity) {
            nonRecursiveFlush();
        }
        buffer[current++] = byte;
    }

    void write(const char *data, int count) override {

        if (count <= capacity - current) {
            // fast path
            memcpy(buffer.get() + current, data, count);
            current += count;
            return;
        }

        // slow path
        int written = 0;
        while (count > 0) {
            nonRecursiveFlush();
            int writableChunkSize = std::min(capacity, count);

            memcpy(buffer.get(), data + written, writableChunkSize);

            current += writableChunkSize;
            count -= writableChunkSize;
            written += writableChunkSize;
        }
    }

    void nonRecursiveFlush() {
        if (!current) {
            return;
        }

        os->write(buffer.get(), current);
        current = 0;
    }

    void flush() override {
        nonRecursiveFlush();
        os->flush();
    }

  private:
    int capacity;
    int current;
    std::unique_ptr<char[]> buffer;
    std::shared_ptr<OutputStream> os;
};
} // namespace BetterIO
