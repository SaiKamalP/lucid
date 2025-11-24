#pragma once

#include "LDatabase/LObject.h"
#include "betterIO/InputStream.h"
#include "betterIO/OutputStream.h"
#include "utils/boxed_ptr.h"
#include <memory>
namespace LDatabase {
class LDatabase {
  public:
    LDatabase(boxed_ptr<LObject> object) {
        this->object = std::move(object);
        this->header = make_boxed<LObject>();
        header->putField("version", "1");
        header->putField("compressionFormat", "plain");
    }

    void serialize(BetterIO::OutputStream &os) {
        header->serialize(os);
        object->serialize(os);
    }

    static boxed_ptr<LDatabase> fromInputStream(BetterIO::InputStream &is) {
        boxed_ptr<LObject> header = LObject::fromInputStream(is);

        // TODO(sai_kamal) techinically we need to decode as per
        // compressionFormat
        boxed_ptr<LObject> object = LObject::fromInputStream(is);

        auto database = make_boxed<LDatabase>(std::move(object));
        database->header = std::move(header);

        return database;
    }

    LObject &getLObject() { return *object; }

  private:
    boxed_ptr<LObject> header;
    boxed_ptr<LObject> object;
};
} // namespace LDatabase
