#pragma once

namespace sao
{
    class Texture;

    struct Sprite
    {
        Texture* texture = nullptr;

        float x = 0.0f;
        float y = 0.0f;

        float width = 64.0f;
        float height = 64.0f;

        float rotation = 0.0f;

        int layer = 0;

        float red = 1.0f;
        float green = 1.0f;
        float blue = 1.0f;
        float alpha = 1.0f;

        bool visible = true;
    };
}
