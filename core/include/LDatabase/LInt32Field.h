#pragma once

#include <cstdint>
#include <memory>

#include <betterIO/InputStream.h>
#include <betterIO/OutputStream.h>
#include <utils/SerializationUtility.h>

#include "LDataType.h"

namespace LDatabase {
class LInt32Field : public LDataType {
  public:
    LInt32Field(int32_t value) : value(value) {}

    static std::unique_ptr<LInt32Field>
    fromInputStream(BetterIO::InputStream &is) {
        return std::make_unique<LInt32Field>(
            SerializationUtility::readInt32(is));
    }

    int32_t getValue() { return value; }

    void setValue(int32_t value) { this->value = value; }

    int getSize() override {
        //@TODO(sai_kamal) magic number
        return 4;
    }

    const Type getType() const override { return LDataType::Type::INT32_TYPE; }

    void serialize(BetterIO::OutputStream &os) override {
        SerializationUtility::writeInt32(os, value);
    }

  private:
    int32_t value;
};
} // namespace LDatabase
