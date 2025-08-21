#include <cstring>
#include <memory>

#include "InputStream.h"

namespace BetterIO {
class BufferInputStream : InputStream {
  public:
    BufferInputStream(std::shared_ptr<InputStream> is, int bufferSize = 8196) {
        this->is = is;
        this->capacity = bufferSize;
        buffer = std::make_unique<char[]>(bufferSize);
        position = 0;
        available = 0;
    }

    int read() override {
        if (position == available) {
            refillBuffer();
            if (position == available) {
                return -1;
            }
        }

        return buffer[position++];
    }

    int read(char *dest, int count) override {
        int bytes_copied = 0;

        auto copy_chunk = [&]() {
            int copy_chunk_size =
                std::min(count - bytes_copied, available - position);
            memcpy(dest + bytes_copied, buffer.get() + position,
                   copy_chunk_size);
            position += copy_chunk_size;
            bytes_copied += copy_chunk_size;
        };

        while (bytes_copied != count) {
            if (position == available) {
                refillBuffer();
                if (position == available) {
                    return bytes_copied==0?-1:bytes_copied;
                }
            }

            copy_chunk();
        }

        return count;
    }

  private:
    void refillBuffer() {
        int bytes_read= is->read(buffer.get(), capacity);
        available=bytes_read==-1?0:bytes_read;
        position = 0;
    }

    std::shared_ptr<InputStream> is;
    std::unique_ptr<char[]> buffer;
    int capacity;
    int position;
    int available;
};
} // namespace BetterIO
