#include "LDatabase/LArrayObjectField.h"
#include <data/LNotebookData.h>

namespace Lucid {

void LNotebookData::serialize(LDatabase::LObject &notebookDataDBO) const {
    notebookDataDBO.putField("note_id", noteId);

    auto sectionMetaDatas = make_boxed<LDatabase::LArrayObjectField>();

    for (int i = 0; i < sections.size(); i++) {
        auto sectionMetaDataDBO = make_boxed<LDatabase::LObject>();
        sections[i].serialize(*sectionMetaDataDBO);
        sectionMetaDatas->push(std::move(sectionMetaDataDBO));
    }

    notebookDataDBO.putField("sections_metadata", std::move(sectionMetaDatas));

    notebookDataDBO.putField("preferred_section_id", preferedSectionId);
}

void LNotebookData::deserialize(const LDatabase::LObject &notebookDataDBO) {
    noteId = notebookDataDBO.getStringValue("note_id");

    const LDatabase::LArrayObjectField &sectionMetaDatas =
        notebookDataDBO.get<LDatabase::LArrayObjectField>("sections_metadata");
    sections.reserve(sectionMetaDatas.getSize());
    for (int i = 0; i < sectionMetaDatas.getSize(); i++) {
        sections.push_back(LSectionMetadata::fromLObject(*sectionMetaDatas[i]));
    }

    preferedSectionId = notebookDataDBO.getStringValue("preferred_section_id");
}
} // namespace Lucid
