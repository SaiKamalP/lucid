#pragma once

#include <cstdint>
#include <memory>

#include <betterIO/InputStream.h>
#include <betterIO/OutputStream.h>
#include <utils/SerializationUtility.h>

#include "LDataType.h"
#include "LDataTypeSizes.h"

namespace LDatabase {

#define DEFINE_SCALAR_FIELD(CLASS_NAME, CPP_TYPE, ENUM_CONST, METHOD_SUFFIX)   \
    class CLASS_NAME : public LDataType {                                      \
      public:                                                                  \
        CLASS_NAME(CPP_TYPE value) : value(value) {}                           \
                                                                               \
        static boxed_ptr<CLASS_NAME>                                           \
        fromInputStream(BetterIO::InputStream &is) {                           \
            return make_boxed<CLASS_NAME>(                                     \
                SerializationUtility::read##METHOD_SUFFIX(is));                \
        }                                                                      \
                                                                               \
        CPP_TYPE getValue() const { return value; }                            \
        void setValue(CPP_TYPE value) { this->value = value; }                 \
                                                                               \
        int getSizeBytes() const override {                                    \
            return (int)LDataTypeSize::ENUM_CONST##_SIZE;                      \
        }                                                                      \
                                                                               \
        const Type getType() const override {                                  \
            return LDataType::Type::ENUM_CONST##_TYPE;                         \
        }                                                                      \
                                                                               \
        void serialize(BetterIO::OutputStream &os) const override {            \
            SerializationUtility::write##METHOD_SUFFIX(os, value);             \
        }                                                                      \
                                                                               \
      private:                                                                 \
        CPP_TYPE value;                                                        \
    };

DEFINE_SCALAR_FIELD(LInt32Field, int32_t, INT32, Int32);
DEFINE_SCALAR_FIELD(LInt64Field, int64_t, INT64, Int64);
DEFINE_SCALAR_FIELD(LFloatField, float, FLOAT, Float);
DEFINE_SCALAR_FIELD(LDoubleField, double, DOUBLE, Double);
DEFINE_SCALAR_FIELD(LByteField, uint8_t, BYTE, Byte);
DEFINE_SCALAR_FIELD(LBooleanField, bool, BOOLEAN, Bool);

} // namespace LDatabase
