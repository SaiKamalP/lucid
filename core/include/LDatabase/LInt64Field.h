#pragma once

#include <cstdint>
#include <memory>

#include <betterIO/InputStream.h>
#include <utils/SerializationUtility.h>

#include "LDataType.h"
#include "betterIO/OutputStream.h"

namespace LDatabase {
class LInt64Field :public LDataType{
  public:
    LInt64Field(int64_t value) : value(value) {}

    static std::unique_ptr<LInt64Field>
    fromInputStream(BetterIO::InputStream &is) {
        return std::make_unique<LInt64Field>(
            SerializationUtility::readInt64(is));
    }

    int32_t getValue() { return value; }

    void setValue(int64_t value) { this->value = value; }

    int getSize() override{
        //@TODO(sai_kamal) magic number
        return 4;
    }

    const Type getType() const override{
        return LDataType::Type::INT64_TYPE;
    }

    void serialize(BetterIO::OutputStream &os) override{
        SerializationUtility::writeInt64(os, value);
    }

  private:
    int32_t value;
};
} // namespace LDatabase
