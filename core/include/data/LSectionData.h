#include <string>
#include <vector>

#include "LPageMetadata.h"

namespace Lucid {
class LSectionData {
  public:
    std::string sectionId;
    std::string preferredPageId;
    std::vector<LPageMetadata> pages;
};
} // namespace Lucid
