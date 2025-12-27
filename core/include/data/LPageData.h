#pragma once

#include "LDatabase/LObject.h"
#include "drawables/LDrawableData.h"
#include "utils/Clonable.h"
#include "utils/boxed_ptr.h"
#include <string>
#include <vector>

namespace Lucid {
class LPageData final : public Clonable<LPageData> {

  private:
    std::string pageId;

  public:
    std::vector<boxed_ptr<LDrawableData>> lDrawableDataList;

    LPageData() {}

    LPageData(std::string pageId) : pageId(std::move(pageId)) {}

    LPageData(const LPageData &obj);

    void serialize(LDatabase::LObject &pageData) const;

    void deserialize(const LDatabase::LObject &pageData);

    const std::string &getPageId() const { return pageId; }

    boxed_ptr<LPageData> clone() const override {
        return make_boxed<LPageData>(*this);
    }
};
} // namespace Lucid
