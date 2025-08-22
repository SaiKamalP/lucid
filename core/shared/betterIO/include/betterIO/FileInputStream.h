#pragma once

#include <cstdint>
#include <string>
#include <unistd.h>
#include <fcntl.h>

#include "InputStream.h"

namespace BetterIO {
class FileInputStream : public InputStream {
  public:
    FileInputStream(std::string filePath) {
        fd=open(filePath.c_str(),O_RDONLY);
    }
    ~FileInputStream(){
        close(fd);
    }

    int read() override {
        uint8_t c;
        int bytesRead=::read(fd, &c, 1); // syntax hell, calling POSIX method

        if(bytesRead<=0) return -1;

        return c;
    }

    int read(char *dest, int count) override {
        uint8_t c;
        int bytesRead=::read(fd, dest, count); // syntax hell, calling POSIX method

        if(bytesRead<=0) return -1;

        return bytesRead;
    }

  private:
    int fd;
};
} // namespace BetterIO
