#pragma once

#include <cstring>
#include <memory>

#include <betterIO/InputStream.h>
#include <betterIO/OutputStream.h>
#include <utils/SerializationUtility.h>
#include <utils/boxed_ptr.h>

#include "LDataType.h"

namespace LDatabase {
class LRawDataBuffer {
  public:
    LRawDataBuffer(int size) : size(size) { data = new char[size]; }
    LRawDataBuffer(LRawDataBuffer &&other) noexcept {
        size = other.size;
        data = other.data;
        other.data = nullptr;
        other.size = 0;
    }
    ~LRawDataBuffer() noexcept { delete[] data; }
    int getSize() const { return size; }
    char *getData() { return data; }

    const char *getData() const { return data; }

  private:
    int size;
    char *data = nullptr;
};

class LRawDataType : public LDataType {
  public:
    LRawDataType(const char *src, int count) {
        value = make_boxed<LRawDataBuffer>(count);
        memcpy(value->getData(), src, count);
    }

    LRawDataType(boxed_ptr<LRawDataBuffer> data) { value = std::move(data); }

    static boxed_ptr<LRawDataType> fromInputStream(BetterIO::InputStream &is) {
        int size = SerializationUtility::readInt32(is);
        auto rawDataBuffer = make_boxed<LRawDataBuffer>(size);
        is.read(rawDataBuffer->getData(), size);

        return make_boxed<LRawDataType>(std::move(rawDataBuffer));
    }

    const LRawDataBuffer &getValue() const { return *value; }
    LRawDataBuffer &getValue() { return *value; }

    void setValue(boxed_ptr<LRawDataBuffer> data) {
        this->value = std::move(data);
    }

    int getSizeBytes() const override {
        //@TODO(sai_kamal) magic number
        return 4 + value->getSize();
    }

    const Type getType() const override {
        return LDataType::Type::RAW_DATA_TYPE;
    }

    void serialize(BetterIO::OutputStream &os) const override {
        SerializationUtility::writeInt32(os, value->getSize());
        os.write(value->getData(), value->getSize());
    }

  private:
    boxed_ptr<LRawDataBuffer> value;
};
} // namespace LDatabase
