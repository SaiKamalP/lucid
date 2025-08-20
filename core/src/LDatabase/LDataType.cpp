#include <LDatabase/LRawDataType.h>
#include <LDatabase/LPrimitiveFields.h>
#include <LDatabase/LArrayDataFields.h>
#include <LDatabase/LArrayObjectField.h>

#include <LDatabase/LObject.h>

namespace LDatabase {

std::unique_ptr<LDataType> LDataType::fromInputStream(BetterIO::InputStream &is,
                                                      const Type &type) {
    std::unique_ptr<LDataType> field;

    if (isArrayType(type)) {
        switch (typeMask(type)) {
        case Type::INT32_TYPE:
            field = LArrayInt32Field::fromInputStream(is);
            break;
        case Type::INT64_TYPE:
            field = LArrayInt64Field::fromInputStream(is);
            break;
        case Type::FLOAT_TYPE:
            field = LArrayFloatField::fromInputStream(is);
            break;
        case Type::BOOLEAN_TYPE:
            field = LArrayBooleanField::fromInputStream(is);
            break;
        case Type::OBJECT_TYPE:
            field = LArrayObjectField::fromInputStream(is);
            break;
        default:
                // TODO(sai_kamal) throw an error?
            break;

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
        // TODO(sai_kamal) throw an error?
        break;
    }
    return field;
}
} // namespace LDatabase
