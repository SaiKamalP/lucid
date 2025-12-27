#include "data/LSectionData.h"
#include "LDatabase/LArrayObjectField.h"

namespace Lucid {
void LSectionData::serialize(LDatabase::LObject &sectionDataDBO) const {
    sectionDataDBO.putField("section_id", sectionId);

    auto pageMetaDatas = make_boxed<LDatabase::LArrayObjectField>();

    for (int i = 0; i < pages.size(); i++) {
        auto pageMetaDataDBO = make_boxed<LDatabase::LObject>();
        pages[i].serialize(*pageMetaDataDBO);
        pageMetaDatas->push(std::move(pageMetaDataDBO));
    }

    sectionDataDBO.putField("pages_metadata", std::move(pageMetaDatas));

    sectionDataDBO.putField("preferred_page_id", preferredPageId);
}

void LSectionData::deserialize(const LDatabase::LObject &sectionDataDBO) {
    sectionId = sectionDataDBO.getStringValue("section_id");

    const LDatabase::LArrayObjectField &pageMetaDatas =
        sectionDataDBO.get<LDatabase::LArrayObjectField>("pages_metadata");

    pages.reserve(pageMetaDatas.getSize());
    for (int i = 0; i < pageMetaDatas.getSize(); i++) {
        pages.push_back(LPageMetadata::fromLObject(*pageMetaDatas[i]));
    }
    preferredPageId = sectionDataDBO.getStringValue("preferred_page_id");
}
} // namespace Lucid
