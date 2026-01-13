#pragma once

#include <betterIO/InputStream.h>
#include <betterIO/OutputStream.h>
#include <cstring>
#include <utils/SerializationUtility.h>

#include "LDataType.h"
#include "LDataTypeSizes.h"

#include <vector>

namespace LDatabase {

#define DEFINE_ARRAY_FIELD(CLASS_NAME, CPP_TYPE, ENUM_TYPE)                    \
    class CLASS_NAME : public LDataType {                                      \
      public:                                                                  \
        CLASS_NAME(int count) {                                                \
            data.resize(count);                                                \
            this->numElements = count;                                         \
        }                                                                      \
                                                                               \
        CLASS_NAME(int count, const CPP_TYPE *src) : CLASS_NAME(count) {       \
            memcpy(data.data(), src, count * sizeof(CPP_TYPE));                \
        }                                                                      \
                                                                               \
        int getSizeBytes() const override {                                    \
            return ((int)LDataTypeSize::ENUM_TYPE##_SIZE) * numElements;       \
        }                                                                      \
                                                                               \
        const Type getType() const override {                                  \
            return toArrayType(LDataType::Type::ENUM_TYPE##_TYPE);             \
        }                                                                      \
                                                                               \
        void serialize(BetterIO::OutputStream &os) const override {            \
            SerializationUtility::writeInt32(os, numElements);                 \
            os.write((char *)data.data(), getSizeBytes());                     \
        }                                                                      \
                                                                               \
        CPP_TYPE &operator[](int x) { return data[x]; }                        \
        const CPP_TYPE &operator[](int x) const { return data[x]; }            \
                                                                               \
        CPP_TYPE *getData() { return &data[0]; }                               \
        const CPP_TYPE *getData() const { return &data[0]; }                   \
                                                                               \
        int getCount() const { return numElements; }                           \
                                                                               \
        static boxed_ptr<CLASS_NAME>                                           \
        fromInputStream(BetterIO::InputStream &is) {                           \
            int numElements = SerializationUtility::readInt32(is);             \
            auto result = make_boxed<CLASS_NAME>(numElements);                 \
            result->data.resize(numElements);                                  \
            is.read((char *)result->data.data(), result->getSizeBytes());      \
            return result;                                                     \
        }                                                                      \
                                                                               \
      private:                                                                 \
        std::vector<CPP_TYPE> data;                                            \
        int numElements;                                                       \
    };

DEFINE_ARRAY_FIELD(LArrayInt32Field, int32_t, INT32);
DEFINE_ARRAY_FIELD(LArrayInt64Field, int64_t, INT64);
DEFINE_ARRAY_FIELD(LArrayFloatField, float, FLOAT);
DEFINE_ARRAY_FIELD(LArrayDoubleField, double, DOUBLE);

} // namespace LDatabase
