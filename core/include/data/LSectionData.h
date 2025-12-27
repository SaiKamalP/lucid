#pragma once

#include <string>
#include <vector>

#include "LDatabase/LObject.h"
#include "LPageMetadata.h"
#include "utils/Clonable.h"
#include "utils/boxed_ptr.h"

namespace Lucid {
class LSectionData final : public Clonable<LSectionData> {
  public:
    std::string preferredPageId;
    std::vector<LPageMetadata> pages;

    void serialize(LDatabase::LObject &sectionDataDBO) const;

    void deserialize(const LDatabase::LObject &sectionDataDBO);

    const std::string &getSectionId() const { return sectionId; }

    boxed_ptr<LSectionData> clone() const {
        return make_boxed<LSectionData>(*this);
    }

  private:
    std::string sectionId;
};
} // namespace Lucid
