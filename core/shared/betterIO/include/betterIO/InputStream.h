#pragma once

namespace BetterIO {
class InputStream {
  public:
    InputStream() {}
    virtual ~InputStream() {}

    virtual int read() = 0;

    virtual int read(char *dest, int count) {
        int c = read();
        if (c == -1) {
            return -1;
        }

        dest[0] = c;

        for (int i = 1; i < count; i++) {
            c = read();
            if (c == -1) {
                return i;
            }
            dest[i] = c;
        }

        return count;
    }
};
} // namespace BetterIO
