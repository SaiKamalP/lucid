#pragma once

namespace LDatabase {
struct LDataTypeSize {
    enum Value : int {
        INT32_SIZE   = 4,
        INT64_SIZE   = 8,
        FLOAT_SIZE   = 4,
        DOUBLE_SIZE  = 8,
        BYTE_SIZE    = 1,
        BOOLEAN_SIZE = 1,
    } value;

    constexpr LDataTypeSize(Value v) : value(v) {}

    // automatic conversion
    constexpr operator int() const { return static_cast<int>(value); }
};
} // namespace LDatabase
