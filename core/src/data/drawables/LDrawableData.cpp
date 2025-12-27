#include "data/drawables/LColorDrawableData.h"
#include "utils/boxed_ptr.h"
#include <stdexcept>

#include <data/drawables/LBallPenDrawableData.h>
#include <data/drawables/LBezierPenDrawableData.h>
#include <data/drawables/LDrawableData.h>
#include <string>

namespace Lucid {

void LDrawableData::serialize(LDatabase::LObject &obj) const {

    obj.putField("serialization_id", getSerializationId());

    obj.putField("transformation", transformation.getMatrixValues());

    obj.putBooleanField("is_erased", isErased);
}

void LDrawableData::onDeserialize(const LDatabase::LObject &obj) {
    const float *transformationData =
        obj.get<LDatabase::LArrayFloatField>("transformation").getData();

    memcpy(&transformation.getMatrixValues()[0], transformationData,
           9 * LDatabase::LDataTypeSize::FLOAT_SIZE);

    isErased = obj.getBoolValue("is_erased");
}

boxed_ptr<LDrawableData>
LDrawableData::deserialize(const LDatabase::LObject &obj) {
    boxed_ptr<LDrawableData> drawableData;

    const LDrawableSerializationId &serialization_id =
        obj.getInt32Value("serialization_id");

    switch (serialization_id.value) {
    case LDrawableSerializationId::L_BALL_PEN_DRAWABLE:
        drawableData = make_boxed<LBallPenDrawableData>();
        break;
    case LDrawableSerializationId::L_COLOR_DRAWABLE:
        drawableData = make_boxed<LColorDrawableData>();
        break;
    default:
        std::string err = "Unknown Serialization id ";
        err += std::to_string(serialization_id);
        err += " for drawable";
        throw std::runtime_error(err);
        break;
    }

    drawableData->onDeserialize(obj);

    return drawableData;
}

} // namespace Lucid
