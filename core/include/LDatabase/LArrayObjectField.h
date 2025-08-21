#pragma once

#include <memory>
#include <vector>

#include <betterIO/InputStream.h>
#include <utils/SerializationUtility.h>

#include "LDataType.h"
#include "LObject.h"

namespace LDatabase {
class LArrayObjectField : public LDataType {
  public:
    LArrayObjectField() {}

    void push(std::unique_ptr<LObject> object) {
        objects.push_back(std::move(object));
    }

    int getSize() const {
        return objects.size();
    }

    const std::unique_ptr<LObject> &operator[](int index) const { return objects[index]; }

    void computeSize() override {
        size = 0;
        for (auto &objptr : objects) {
            objptr->computeSize();
            size += objptr->getSizeBytes();
        }
    }

    int getSizeBytes() override { return 4 + size; }

    void serialize(BetterIO::OutputStream &os) override {
        SerializationUtility::writeInt32(os, objects.size());
        for (auto &objptr : objects) {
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
            result->objects[i] = LObject::fromInputStream(is);
        }
        return result;
    }

  private:
    std::vector<std::unique_ptr<LObject>> objects;
    int size;
};
} // namespace LDatabase
