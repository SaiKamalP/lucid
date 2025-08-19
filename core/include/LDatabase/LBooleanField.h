#pragma once

#include <betterIO/InputStream.h>
#include <betterIO/OutputStream.h>
#include <utils/SerializationUtility.h>

#include "LDataType.h"

namespace LDatabase {
class LBooleanField : public LDataType {
  public:
    LBooleanField(bool value) : value(value) {}

    static std::unique_ptr<LBooleanField>
    fromInputStream(BetterIO::InputStream &is) {
        return std::make_unique<LBooleanField>(
            SerializationUtility::readBool(is));
    }

    bool getValue() { return value; }

    void setValue(bool value) { this->value = value; }

    int getSize() override {
        //@TODO(sai_kamal) magic number
        return 1;
    }

    const Type getType() const override {
        return LDataType::Type::BOOLEAN_TYPE;
    }

    void serialize(BetterIO::OutputStream &os) override {
        SerializationUtility::writeBool(os, value);
    }

  private:
    bool value;
};
} // namespace LDatabase
