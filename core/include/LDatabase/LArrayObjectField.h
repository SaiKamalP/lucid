#pragma once

#include <memory>
#include <vector>

#include <betterIO/InputStream.h>
#include <utils/SerializationUtility.h>

#include "LDataType.h"
#include "LObject.h"
#include "utils/boxed_ptr.h"

namespace LDatabase {
class LArrayObjectField : public LDataType {
  public:
    LArrayObjectField() {}

    void push(boxed_ptr<LObject> object) {
        objects.push_back(std::move(object));
    }

    int getSize() const { return objects.size(); }

    const boxed_ptr<LObject> &operator[](int index) const {
        return objects[index];
    }

    void computeSize() const override {
        cachedSize = 0;
        for (auto &objptr : objects) {
            objptr->computeSize();
            cachedSize += objptr->getSizeBytes();
        }
    }

    int getSizeBytes() const override { return 4 + cachedSize; }

    void serialize(BetterIO::OutputStream &os) const override {
        SerializationUtility::writeInt32(os, objects.size());
        for (auto &objptr : objects) {
            objptr->serialize(os);
        }
    }

    const Type getType() const override {
        return toArrayType(LDataType::Type::OBJECT_TYPE);
    }

    static boxed_ptr<LArrayObjectField>
    fromInputStream(BetterIO::InputStream &is) {
        int size = SerializationUtility::readInt32(is);

        auto result = make_boxed<LArrayObjectField>();
        result->objects.resize(size);
        for (int i = 0; i < size; i++) {
            result->objects[i] = LObject::fromInputStream(is);
        }
        return result;
    }

  private:
    std::vector<boxed_ptr<LObject>> objects;
    mutable int cachedSize;
};
} // namespace LDatabase
