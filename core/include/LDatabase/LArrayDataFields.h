#pragma once

#include <betterIO/InputStream.h>
#include <betterIO/OutputStream.h>
#include <cstring>
#include <utils/SerializationUtility.h>

#include "LDataType.h"
#include "LDataTypeSizes.h"

namespace LDatabase {

#define DEFINE_ARRAY_FIELD(CLASS_NAME, CPP_TYPE, ENUM_TYPE)                    \
    class CLASS_NAME : public LDataType {                                      \
      public:                                                                  \
        CLASS_NAME(int count) {                                                \
            data = std::make_unique<CPP_TYPE[]>(count);                        \
            this->numElements = count;                                         \
        }                                                                      \
                                                                               \
        CLASS_NAME(int count, const CPP_TYPE *src) : CLASS_NAME(count) {       \
            memcpy(&data.get()[0], src, count * sizeof(CPP_TYPE));             \
        }                                                                      \
                                                                               \
        int getSizeBytes() override {                                          \
            return ((int)LDataTypeSize::ENUM_TYPE##_SIZE) * numElements;       \
        }                                                                      \
                                                                               \
        const Type getType() const override {                                  \
            return toArrayType(LDataType::Type::ENUM_TYPE##_TYPE);             \
        }                                                                      \
                                                                               \
        void serialize(BetterIO::OutputStream &os) override {                  \
            SerializationUtility::writeInt32(os, numElements);                 \
            os.write((char *)data.get(), getSizeBytes());                      \
        }                                                                      \
                                                                               \
        CPP_TYPE &operator[](int x) { return data.get()[x]; }                  \
                                                                               \
        CPP_TYPE *getData() { return &data.get()[0]; }                         \
                                                                               \
        int getCount() const { return numElements; }                           \
                                                                               \
        static std::unique_ptr<CLASS_NAME>                                     \
        fromInputStream(BetterIO::InputStream &is) {                           \
            int numElements = SerializationUtility::readInt32(is);             \
            auto result = std::make_unique<CLASS_NAME>(numElements);           \
            is.read((char *)result->data.get(), result->getSizeBytes());       \
            return result;                                                     \
        }                                                                      \
                                                                               \
      private:                                                                 \
        std::unique_ptr<CPP_TYPE[]> data;                                      \
        int numElements;                                                       \
    };

DEFINE_ARRAY_FIELD(LArrayInt32Field, int32_t, INT32);
DEFINE_ARRAY_FIELD(LArrayInt64Field, int64_t, INT64);
DEFINE_ARRAY_FIELD(LArrayFloatField, float, FLOAT);
DEFINE_ARRAY_FIELD(LArrayDoubleField, double, DOUBLE);
DEFINE_ARRAY_FIELD(LArrayBooleanField, bool, BOOLEAN);

} // namespace LDatabase
