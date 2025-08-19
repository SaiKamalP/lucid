#include "LDatabase/LRawDataType.h"
#include <LDatabase/LBooleanField.h>
#include <LDatabase/LByteField.h>
#include <LDatabase/LDataType.h>
#include <LDatabase/LDoubleField.h>
#include <LDatabase/LFloatField.h>
#include <LDatabase/LInt32Field.h>
#include <LDatabase/LInt64Field.h>
#include <LDatabase/LObject.h>

namespace LDatabase {

std::unique_ptr<LDataType> LDataType::fromInputStream(BetterIO::InputStream &is,
                                                      const Type &type) {
    std::unique_ptr<LDataType> field;

    if (isArrayType(type)) {
        switch (typeMask(type)) {
        case Type::INT32_TYPE:
            field = ArrayIntField.fromInputStream(is);
            break;
        case Type::INT64_TYPE:
            field = ArrayLongField.fromInputStream(is);
            break;
        case Type::FLOAT_TYPE:
            field = ArrayFloatField.fromInputStream(is);
            break;
        case Type::BOOLEAN_TYPE:
            field = ArrayBooleanField.fromInputStream(is);
            break;
        case Type::OBJECT_TYPE:
            field = ArrayObjectDataField.fromInputStream(is);
            break;
        default:
            throw new SerializationUtility.FileCorrupted("Unknown field type " +
                                                         type);
        }
        return field;
    }

    switch (typeMask(type)) {
    case Type::BYTE_TYPE:
        field = LByteField::fromInputStream(is);
        break;
    case Type::INT32_TYPE:
        field = LInt32Field::fromInputStream(is);
        break;
    case Type::INT64_TYPE:
        field = LInt64Field::fromInputStream(is);
        break;
    case Type::FLOAT_TYPE:
        field = LFloatField::fromInputStream(is);
        break;
    case Type::DOUBLE_TYPE:
        field = LDoubleField::fromInputStream(is);
        break;
    case Type::BOOLEAN_TYPE:
        field = LBooleanField::fromInputStream(is);
        break;
    case Type::OBJECT_TYPE:
        field = LObject::fromInputStream(is);
        break;
    case Type::RAW_DATA_TYPE:
        field = LRawDataType::fromInputStream(is);
        break;
    default:
        throw new SerializationUtility.FileCorrupted("Unknown field type " +
                                                     type);
    }
    return field;
}
} // namespace LDatabase
