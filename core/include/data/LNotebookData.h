#include <string>
#include <vector>

#include "LSectionMetadata.h"

namespace Lucid {
class LNotebookData {
  public:
    std::string noteId;
    std::vector<LSectionMetadata> sections;
    std::string preferedSectionId;
};
} // namespace Lucid
