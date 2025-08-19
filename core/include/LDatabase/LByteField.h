#pragma once

#include <cstdint>
#include <memory>

#include <betterIO/InputStream.h>
#include <betterIO/OutputStream.h>
#include <utils/SerializationUtility.h>

#include "LDataType.h"

namespace LDatabase {
class LByteField : public LDataType {
  public:
    LByteField(int8_t value) : value(value) {}

    static std::unique_ptr<LByteField>
    fromInputStream(BetterIO::InputStream &is) {
        return std::make_unique<LByteField>(SerializationUtility::readByte(is));
    }

    int32_t getValue() { return value; }

    void setValue(int8_t value) { this->value = value; }

    int getSize() override {
        //@TODO(sai_kamal) magic number
        return 1;
    }

    const Type getType() const override { return LDataType::Type::BYTE_TYPE; }

    void serialize(BetterIO::OutputStream &os) override {
        SerializationUtility::writeByte(os, value);
    }

  private:
    int8_t value;
};
} // namespace LDatabase
