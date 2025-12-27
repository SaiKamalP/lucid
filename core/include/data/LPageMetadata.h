#pragma once

#include "LDatabase/LObject.h"
#include <string>

namespace Lucid {
class LPageMetadata {
  public:
    std::string pageId;
    std::string name;

    int width, height;

    void serialize(LDatabase::LObject &pageMetadataDbo) const;

    static LPageMetadata fromLObject(const LDatabase::LObject &pageMetadataDbo);
};
} // namespace Lucid
