#pragma once

#include <cstdint>
#include <memory>

#include <betterIO/InputStream.h>
#include <betterIO/OutputStream.h>
#include <utils/SerializationUtility.h>

#include "LDataType.h"

namespace LDatabase {
class LFloatField : public LDataType {
  public:
    LFloatField(float value) : value(value) {}

    static std::unique_ptr<LFloatField>
    fromInputStream(BetterIO::InputStream &is) {
        return std::make_unique<LFloatField>(
            SerializationUtility::readFloat(is));
    }

    int32_t getValue() { return value; }

    void setValue(float value) { this->value = value; }

    int getSize() override {
        //@TODO(sai_kamal) magic number
        return 4;
    }

    const Type getType() const override { return LDataType::Type::FLOAT_TYPE; }

    void serialize(BetterIO::OutputStream &os) override {
        SerializationUtility::writeFloat(os, value);
    }

  private:
    float value;
};
} // namespace LDatabase
