#pragma once

namespace sao {

struct WorldTransform {
    float x = 0.0f;
    float y = 0.0f;
    float rotation = 0.0f;
    float scale_x = 1.0f;
    float scale_y = 1.0f;
};

class Transform {
public:
    float x = 0.0f;
    float y = 0.0f;
    float rotation = 0.0f;
    float scale_x = 1.0f;
    float scale_y = 1.0f;

    void set_position(float new_x, float new_y);
    void set_scale(float new_x, float new_y);

    WorldTransform get_local_transform() const;
};

}
