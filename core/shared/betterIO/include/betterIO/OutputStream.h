#pragma once

namespace BetterIO {
class OutputStream {
  public:
    OutputStream() {}
    virtual ~OutputStream() { flush(); }

    virtual void write(const int &byte) {}

    virtual void write(const char *data, int count) {
        for (int i = 0; i < count; i++) {
            write(data[i]);
        }
    }

    virtual void flush() {}

    virtual void close() {}
};
} // namespace BetterIO
