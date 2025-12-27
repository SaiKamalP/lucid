#include <data/LPageMetadata.h>

namespace Lucid {

void LPageMetadata::serialize(LDatabase::LObject &pageMetadataDbo) const {
    pageMetadataDbo.putField("page_id", pageId);
    pageMetadataDbo.putField("name", name);
    pageMetadataDbo.putField("width", width);
    pageMetadataDbo.putField("height", height);
}

LPageMetadata
LPageMetadata::fromLObject(const LDatabase::LObject &pageMetadataDbo) {
    LPageMetadata metaData;
    metaData.pageId = pageMetadataDbo.getStringValue("page_id");
    metaData.name = pageMetadataDbo.getStringValue("name");
    metaData.width = pageMetadataDbo.getInt32Value("width");
    metaData.height = pageMetadataDbo.getInt32Value("height");
    return metaData;
}
} // namespace Lucid
