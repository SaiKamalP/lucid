#pragma once

#include <fcntl.h>
#include <string>
#include <unistd.h>

#include "betterIO/OutputStream.h"

namespace BetterIO {
class FileOutputStream : public OutputStream {
  public:
    FileOutputStream(std::string filePath) {
        fd = open(filePath.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
    }

    ~FileOutputStream() {
        ::close(fd); // syntax hell, calling POSIX method
    }

    void write(const int &byte) override {
        ::write(fd, (char *)&byte, 1); // syntax hell, calling POSIX method
    }

    void write(const char *data, int count) override {
        ::write(fd, data, count); // syntax hell, calling POSIX method
    }

  private:
    int fd;
};
} // namespace BetterIO
