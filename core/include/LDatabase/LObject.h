#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>

#include <utils/SerializationUtility.h>

#include "LDataType.h"
#include "LDatabase/LArrayDataFields.h"
#include "LPrimitiveFields.h"
#include "LRawDataType.h"

#include <betterIO/InputStream.h>
#include <utils/boxed_ptr.h>

namespace LDatabase {
class LObject : public LDataType {
  public:
    void putField(const std::string &filedName, int32_t value) {
        fields[filedName] = make_boxed<LInt32Field>(value);
    }

    void putField(const std::string &filedName, int64_t value) {
        fields[filedName] = make_boxed<LInt64Field>(value);
    }

    void putBooleanField(const std::string &filedName, bool value) {
        // Method name different because c++ thinks
        // putField("key","stringValue"); is a call to bool type as value insted
        // of string type
        fields[filedName] = make_boxed<LBooleanField>(value);
    }

    void putField(const std::string &filedName, float value) {
        fields[filedName] = make_boxed<LFloatField>(value);
    }

    void putField(const std::string &filedName, double value) {
        fields[filedName] = make_boxed<LDoubleField>(value);
    }

    void putField(const std::string &filedName, uint8_t value) {
        fields[filedName] = make_boxed<LByteField>(value);
    }

    void putField(const std::string &filedName, const std::string &value) {
        fields[filedName] =
            make_boxed<LRawDataType>(value.c_str(), value.size());
    }

    void putField(const std::string &fieldName, boxed_ptr<LObject> value) {
        fields[fieldName] = std::move(value);
    }

    // Putting arrayFields
    template <class T>
    void putField(const std::string &fieldName, boxed_ptr<T> arrayField) {
        fields[fieldName] = std::move(arrayField);
    }

#define CREATE_ARRAY_PUT_METHOD(CPP_TYPE, NAME)                                \
    void putField(const std::string &fieldName, const CPP_TYPE *src,           \
                  int count) {                                                 \
        fields[fieldName] = make_boxed<LArray##NAME##Field>(count, src);       \
    }                                                                          \
                                                                               \
    template <size_t N>                                                        \
    void putField(const std::string &fieldName,                                \
                  const std::array<CPP_TYPE, N> &src) {                        \
        fields[fieldName] =                                                    \
            make_boxed<LArray##NAME##Field>(src.size(), src.data());           \
    }

    CREATE_ARRAY_PUT_METHOD(int32_t, Int32);
    CREATE_ARRAY_PUT_METHOD(int64_t, Int64);
    CREATE_ARRAY_PUT_METHOD(float, Float);
    CREATE_ARRAY_PUT_METHOD(double, Double);
#undef CREATE_ARRAY_PUT_METHOD

    const std::unordered_map<std::string, boxed_ptr<LDataType>> &
    getFields() const {
        return fields;
    }

    // return raw value for the primitive fields
    int32_t getInt32Value(const std::string &name) const {
        return get<LInt32Field>(name).getValue();
    }

    int64_t getInt64Value(const std::string &name) const {
        return get<LInt64Field>(name).getValue();
    }

    float getFloatValue(const std::string &name) const {
        return get<LFloatField>(name).getValue();
    }

    double getDoubleValue(const std::string &name) const {
        return get<LDoubleField>(name).getValue();
    }

    bool getBoolValue(const std::string &name) const {
        return get<LBooleanField>(name).getValue();
    }

    uint8_t getByteValue(const std::string &name) const {
        return get<LByteField>(name).getValue();
    }

    const LObject &getLObject(const std::string &name) const {
        return get<LObject>(name);
    }

    const std::string_view getStringValue(const std::string &name) const {
        auto &rawData = get<LRawDataType>(name);
        return std::string_view(rawData.getValue().getData(),
                                rawData.getValue().getSize());
    }

    LObject &getLObject(const std::string &name) { return get<LObject>(name); }

    int getSizeBytes() const override { return size; }

    void computeSize() const override {
        size = 0;
        for (auto &field : fields) {
            const boxed_ptr<LDataType> &data = field.second;
            data->computeSize();
            size += data->getSizeBytes();
        }
    }

    const Type getType() const override { return LDataType::Type::OBJECT_TYPE; }

    void serialize(BetterIO::OutputStream &os) const override {
        SerializationUtility::writeInt16(os, fields.size());

        for (auto &field : fields) {
            const std::string &fieldName = field.first;
            SerializationUtility::writeShortString(os, fieldName);

            const boxed_ptr<LDataType> &data = field.second;
            SerializationUtility::writeByte(os, (uint8_t)data->getType());
            data->serialize(os);
        }
    }

    static boxed_ptr<LObject> fromInputStream(BetterIO::InputStream &is) {
        boxed_ptr<LObject> result = make_boxed<LObject>();

        int num_fields = SerializationUtility::readInt16(is);
        for (int i = 0; i < num_fields; i++) {
            const std::string &fieldName =
                SerializationUtility::readShortString(is);

            const Type &dataType =
                static_cast<Type>(SerializationUtility::readByte(is));

            result->fields[fieldName] =
                std::move(LDataType::fromInputStream(is, dataType));
        }
        return result;
    }

    // getting fields
    template <class T> const T &get(const std::string &name) const {
        // @TODO(sai_kamal) how to handle errors?
        auto it = fields.find(name);
        // if (it == fields.end()) {
        //     throw std::runtime_error("field not found: " + name);
        // }
        auto *ptr = dynamic_cast<const T *>(it->second.get());
        // if (!ptr) {
        //     throw std::runtime_error("field has wrong type: " + name);
        // }
        return *ptr;
    }

    // getting fields
    template <class T> T &get(const std::string &name) {
        // @TODO(sai_kamal) how to handle errors?
        auto it = fields.find(name);
        // if (it == fields.end()) {
        //     throw std::runtime_error("field not found: " + name);
        // }
        auto *ptr = dynamic_cast<T *>(it->second.get());
        // if (!ptr) {
        //     throw std::runtime_error("field has wrong type: " + name);
        // }
        return *ptr;
    }

  private:
    std::unordered_map<std::string, boxed_ptr<LDataType>> fields;
    mutable int size;
};
} // namespace LDatabase
