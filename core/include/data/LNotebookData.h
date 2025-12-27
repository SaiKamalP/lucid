#pragma once

#include <string>
#include <vector>

#include "LDatabase/LObject.h"
#include "LSectionMetadata.h"
#include "utils/Clonable.h"
#include "utils/boxed_ptr.h"

namespace Lucid {
class LNotebookData final : public Clonable<LNotebookData> {
  private:
    std::string noteId;

  public:
    std::vector<LSectionMetadata> sections;
    std::string preferedSectionId;

    LNotebookData() {}

    LNotebookData(std::string noteId) : noteId(std::move(noteId)) {}

    void serialize(LDatabase::LObject &notebookDataDBO) const;

    void deserialize(const LDatabase::LObject &notebookDataDBO);

    const std::string &getNoteId() const { return noteId; }

    boxed_ptr<LNotebookData> clone() const override {
        return make_boxed<LNotebookData>(*this);
    }
};
} // namespace Lucid
