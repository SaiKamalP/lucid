#include <data/LSectionMetadata.h>
namespace Lucid {

void LSectionMetadata::serialize(LDatabase::LObject &sectionMetaDataDBO) const {
    sectionMetaDataDBO.putField("section_id", sectionId);
    sectionMetaDataDBO.putField("name", name);
}

LSectionMetadata
LSectionMetadata::fromLObject(const LDatabase::LObject &sectionMetaDataDBO) {
    LSectionMetadata meatadata;
    meatadata.sectionId = sectionMetaDataDBO.getStringValue("section_id");
    meatadata.name = sectionMetaDataDBO.getStringValue("name");
    return meatadata;
}
} // namespace Lucid
