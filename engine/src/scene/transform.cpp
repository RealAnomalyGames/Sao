#include <sao/scene/transform.hpp>

namespace sao {

void Transform::set_position(float new_x, float new_y) {
    x = new_x;
    y = new_y;
}

void Transform::set_scale(float new_x, float new_y) {
    scale_x = new_x;
    scale_y = new_y;
}

WorldTransform Transform::get_local_transform() const {
    WorldTransform result;
    result.x = x;
    result.y = y;
    result.rotation = rotation;
    result.scale_x = scale_x;
    result.scale_y = scale_y;
    return result;
}

}
