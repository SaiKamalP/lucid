#pragma once

#include <cstdint>
#include <memory>

#include <betterIO/InputStream.h>
#include <utils/SerializationUtility.h>

#include "LDataType.h"
#include "betterIO/OutputStream.h"

namespace LDatabase {
class LDoubleField : public LDataType {
  public:
    LDoubleField(double value) : value(value) {}

    static std::unique_ptr<LDoubleField>
    fromInputStream(BetterIO::InputStream &is) {
        return std::make_unique<LDoubleField>(
            SerializationUtility::readDouble(is));
    }

    int32_t getValue() { return value; }

    void setValue(double value) { this->value = value; }

    int getSize() override {
        //@TODO(sai_kamal) magic number
        return 8;
    }

    const Type getType() const override { return LDataType::Type::DOUBLE_TYPE; }

    void serialize(BetterIO::OutputStream &os) override {
        SerializationUtility::writeDouble(os, value);
    }

  private:
    double value;
};
} // namespace LDatabase
