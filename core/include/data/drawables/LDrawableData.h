#pragma once

#include "LMatrix.h"
#include "utils/boxed_ptr.h"
#include <LDatabase/LObject.h>
#include <utils/Clonable.h>

namespace Lucid {
class LDrawable;

class LDrawableData : public Clonable<LDrawableData> {

  public:
    LDrawableData() {}

    virtual ~LDrawableData() = default;

    struct LDrawableSerializationId {
        enum Value : int {
            L_BALL_PEN_DRAWABLE = 24,
            L_PRESSURE_PEN_DRAWABLE = 25,
            L_FOUNTAIN_PEN_DRAWABLE = 26,
            L_IMAGE_DRAWABLE = 126,
            L_COLOR_DRAWABLE = 224,
            L_CONTINOUS_PAGE_PDF_DRAWABLE = 300
        } value;

        constexpr LDrawableSerializationId(int v)
            : value(static_cast<Value>(v)) {}
        constexpr operator int() const { return static_cast<int>(value); }
    };

    Renderer::LMatrix transformation;
    bool isErased = false;

    virtual void serialize(LDatabase::LObject &obj) const;

    static boxed_ptr<LDrawableData> deserialize(const LDatabase::LObject &obj);

    virtual LDrawableSerializationId::Value getSerializationId() const = 0;

  protected:
    virtual void onDeserialize(const LDatabase::LObject &obj);

  private:
};
} // namespace Lucid
