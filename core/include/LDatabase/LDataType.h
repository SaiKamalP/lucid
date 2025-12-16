#pragma once

#include <cstdint>
#include <memory>

#include <betterIO/InputStream.h>
#include <betterIO/OutputStream.h>
#include <utils/boxed_ptr.h>

namespace LDatabase {
class LDataType {
  public:
    struct Type {
        enum Value : uint8_t {
            UNSPECIFIED_TYPE = 0,
            BYTE_TYPE = 1,
            INT32_TYPE = 2,
            INT64_TYPE = 3,
            FLOAT_TYPE = 4,
            DOUBLE_TYPE = 5,
            BOOLEAN_TYPE = 6,
            OBJECT_TYPE = 8,
            RAW_DATA_TYPE = 9,
            ARRAY_TYPE = 16
        } value;

        constexpr Type(Value v) : value(v) {}
        constexpr Type(uint8_t v) : value(static_cast<Value>(v)) {}
        constexpr operator uint8_t() const {
            return static_cast<uint8_t>(value);
        }
    };

    virtual ~LDataType() = default;

    virtual const Type getType() const = 0;

    virtual void serialize(BetterIO::OutputStream &os) const = 0;

    virtual void computeSize() const {}

    virtual int getSizeBytes() const = 0;

    static boxed_ptr<LDataType> fromInputStream(BetterIO::InputStream &is,
                                                const Type &type);

    inline constexpr static bool isArrayType(const Type &type) {
        return static_cast<uint8_t>(type) &
               static_cast<uint8_t>(LDataType::Type::ARRAY_TYPE);
    }

    inline constexpr static Type typeMask(const Type &type) {
        return type & (Type::ARRAY_TYPE - 1);
    }

    inline constexpr static Type toArrayType(const Type &type) {
        return type | LDataType::Type::ARRAY_TYPE;
    }
};
} // namespace LDatabase
