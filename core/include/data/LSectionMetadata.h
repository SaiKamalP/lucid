#pragma once

#include "LDatabase/LObject.h"
#include <string>

namespace Lucid {
class LSectionMetadata {
  public:
    std::string sectionId;
    std::string name;

    void serialize(LDatabase::LObject &sectionMetaDataDBO) const;

    static LSectionMetadata
    fromLObject(const LDatabase::LObject &sectionMetaDataDBO);
};
} // namespace Lucid
