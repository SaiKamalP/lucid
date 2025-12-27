#include "utils/boxed_ptr.h"
#include <LDatabase/LArrayObjectField.h>
#include <data/LPageData.h>
#include <models/LPage.h>

namespace Lucid {
LPageData::LPageData(const LPageData &obj) {
    pageId = obj.pageId;
    for (auto &drawableData : obj.lDrawableDataList) {
        lDrawableDataList.push_back(drawableData->clone());
    }
}

void LPageData::serialize(LDatabase::LObject &pageData) const {
    pageData.putField("page_id", pageId);

    auto drawableDataDbos = make_boxed<LDatabase::LArrayObjectField>();

    for (auto &drawableData : lDrawableDataList) {
        auto drawableDataDbo = make_boxed<LDatabase::LObject>();
        drawableData->serialize(*drawableDataDbo);
        drawableDataDbos->push(std::move(drawableDataDbo));
    }

    pageData.putField("drawables", std::move(drawableDataDbos));
}

void LPageData::deserialize(const LDatabase::LObject &pageData) {
    pageId = pageData.getStringValue("page_id");

    auto &drawableDataDbos =
        pageData.get<LDatabase::LArrayObjectField>("drawables");

    lDrawableDataList.clear();
    for (int i = 0; i < drawableDataDbos.getSize(); i++) {
        lDrawableDataList.push_back(
            LDrawableData::deserialize(*drawableDataDbos[i]));
    }
}
} // namespace Lucid
