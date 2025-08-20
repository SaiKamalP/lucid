#pragma once

#include <cstring>
#include <memory>

#include <betterIO/InputStream.h>
#include <betterIO/OutputStream.h>
#include <utils/SerializationUtility.h>

#include "LDataType.h"

namespace LDatabase {
class LRawDataBuffer {
  public:
    int size;
    std::unique_ptr<char[]> data;
};

class LRawDataType : public LDataType {
  public:
    LRawDataType(const char *src, int count) {
        value=std::make_unique<LRawDataBuffer>();
        value->size = count;
        value->data = std::make_unique<char[]>(count);
        memcpy(value->data.get(), src, count);
    }

    LRawDataType(std::unique_ptr<LRawDataBuffer> data) {
        value = std::move(data);
    }

    static std::unique_ptr<LRawDataType>
    fromInputStream(BetterIO::InputStream &is) {
        int size = SerializationUtility::readInt32(is);
        auto rawDataBuffer = std::make_unique<LRawDataBuffer>();
        rawDataBuffer->size = size;
        rawDataBuffer->data = std::make_unique<char[]>(size);
        is.read(rawDataBuffer->data.get(), size);

        return std::make_unique<LRawDataType>(std::move(rawDataBuffer));
    }

    LRawDataBuffer &getValue() { return *value; }

    void setValue(std::unique_ptr<LRawDataBuffer> data) {
        this->value = std::move(data);
    }

    int getSizeBytes() override {
        //@TODO(sai_kamal) magic number
        return 4 + value->size;
    }

    const Type getType() const override {
        return LDataType::Type::RAW_DATA_TYPE;
    }

    void serialize(BetterIO::OutputStream &os) override {
        SerializationUtility::writeInt32(os, value->size);
        os.write(value->data.get(), value->size);
    }

  private:
    std::unique_ptr<LRawDataBuffer> value;
};
} // namespace LDatabase
