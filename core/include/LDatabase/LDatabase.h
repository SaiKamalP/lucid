#pragma once

#include "LDatabase/LObject.h"
#include "betterIO/InputStream.h"
#include "betterIO/OutputStream.h"
#include <memory>
namespace LDatabase {
class LDatabase {
  public:
    LDatabase(std::unique_ptr<LObject> object) {
        this->object = std::move(object);
        this->header=std::make_unique<LObject>();
        header->putField("version","1");
        header->putField("compressionFormat","plain");
    }

    void serialize(BetterIO::OutputStream &os){
        header->serialize(os);
        object->serialize(os);
    }

    static std::unique_ptr<LDatabase> fromInputStream(BetterIO::InputStream &is){
        std::unique_ptr<LObject> header=LObject::fromInputStream(is);

        // TODO(sai_kamal) techinically we need to decode as per compressionFormat
        std::unique_ptr<LObject> object=LObject::fromInputStream(is);

        auto database=std::make_unique<LDatabase>(std::move(object));
        database->header=std::move(header);

        return database;
    }

    LObject& getLObject(){
        return *object;
    }

  private:
    std::unique_ptr<LObject> header;
    std::unique_ptr<LObject> object;
};
} // namespace LDatabase
