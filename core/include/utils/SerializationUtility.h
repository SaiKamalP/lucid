#pragma once

#include <cassert>
#include <cstdint>
#include <string>

#include <betterIO/InputStream.h>
#include <betterIO/OutputStream.h>

namespace SerializationUtility {

inline void writeInt16(BetterIO::OutputStream &os, const int16_t &value) {
    os.write((char *)&value, 2);
}

inline int16_t readInt16(BetterIO::InputStream &is) {
    int16_t result;
    is.read((char *)&result, 2);
    return result;
}

inline void writeInt32(BetterIO::OutputStream &os, const int32_t &value) {
    os.write((char *)&value, 4);
}

inline int32_t readInt32(BetterIO::InputStream &is) {
    int32_t result;
    is.read((char *)&result, 4);
    return result;
}

inline void writeInt64(BetterIO::OutputStream &os, const int64_t &value) {
    os.write((char *)&value, 8);
}

inline int64_t readInt64(BetterIO::InputStream &is) {
    int64_t result;
    is.read((char *)&result, 8);
    return result;
}

inline void writeBool(BetterIO::OutputStream &os, const bool &value) {
    os.write((char *)&value, 1);
}

inline bool readBool(BetterIO::InputStream &is) {
    bool result;
    is.read((char *)&result, 1);
    return result;
}

inline void writeFloat(BetterIO::OutputStream &os, const float &value) {
    os.write((char *)&value, 4);
}

inline float readFloat(BetterIO::InputStream &is) {
    float result;
    is.read((char *)&result, 4);
    return result;
}

inline void writeDouble(BetterIO::OutputStream &os, const double &value) {
    os.write((char *)&value, 8);
}

inline double readDouble(BetterIO::InputStream &is) {
    double result;
    is.read((char *)&result, 8);
    return result;
}

inline void writeByte(BetterIO::OutputStream &os, const uint8_t &value) {
    os.write((char *)&value, 1);
}

inline uint8_t readByte(BetterIO::InputStream &is) {
    uint8_t result;
    is.read((char *)&result, 1);
    return result;
}

inline void writeString(BetterIO::OutputStream &os, const std::string &value) {
    writeInt32(os, value.size());
    os.write(value.c_str(), value.size());
}

inline std::string readString(BetterIO::InputStream &is) {
    int length = readInt32(is);

    std::string result;
    result.resize(length);
    is.read(&result[0], length);
    return result;
}

inline void writeShortString(BetterIO::OutputStream &os, const std::string &value) {
    assert(value.size()<INT16_MAX);
    writeInt16(os, value.size());
    os.write(value.c_str(), value.size());
}

inline std::string readShortString(BetterIO::InputStream &is) {
    int length = readInt16(is); // @TODO(sai_kamal) potential excpetion of reading negative value

    std::string result;
    result.resize(length);
    is.read(&result[0], length);
    return result;
}
} // namespace SerializationUtility
