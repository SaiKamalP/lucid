#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include "LDatabase/LDataType.h"
#include "betterIO/InputStream.h"
#include "utils/SerializationUtility.h"

namespace LDatabase {
class LArrayObjectField : public LDataType {
  public:
    LArrayObjectField() {}

    void push(std::unique_ptr<LDataType> object) { objects.push_back(std::move(object)); }

    std::unique_ptr<LDataType> &operator[](int index) { return objects[index]; }

    void computeSize() override {
        size = 0;
        for (auto &objptr : objects) {
            objptr->computeSize();
            size += objptr->getSizeBytes();
        }
    }

    int getSizeBytes() override { return size; }

    void serialize(BetterIO::OutputStream &os) override {
        SerializationUtility::writeInt32(os, objects.size());
        for (auto &objptr : objects) {
            Type type = objptr->getType();
            SerializationUtility::writeByte(os, static_cast<uint8_t>(type));
            objptr->serialize(os);
        }
    }

    const Type getType() const override {
        return toArrayType(LDataType::Type::OBJECT_TYPE);
    }

    static std::unique_ptr<LArrayObjectField>
    fromInputStream(BetterIO::InputStream &is) {
        int size = SerializationUtility::readInt32(is);

        auto result = std::make_unique<LArrayObjectField>();
        result->objects.resize(size);
        for (int i = 0; i < size; i++) {
            Type type = static_cast<Type>(SerializationUtility::readByte(is));
            result->objects[i] = LDataType::fromInputStream(is, type);
        }
        return result;
    }

  private:
    std::vector<std::unique_ptr<LDataType>> objects;
    int size;
};
} // namespace LDatabase
