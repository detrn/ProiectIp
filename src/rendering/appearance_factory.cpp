#include "appearance_factory.h"
#include <stdexcept>

EntityAppearance::EntityAppearance(AppearanceId id) {
    constexpr int size = 48;
    Image image = GenImageColor(size, size, BLANK);
    if (!IsImageValid(image)) throw std::runtime_error("cannot create entity image");
    if (id == AppearanceId::Player) {
        ImageDrawCircle(&image, 24, 24, 16, Color{64, 100, 121, 255});
    } else {
        ImageDrawRectangle(&image, 7, 7, 34, 34, Color{138, 106, 74, 255});
        ImageDrawRectangleLines(&image, Rectangle{10, 10, 28, 28}, 2, Color{202, 174, 135, 255});
    }
    texture_ = LoadTextureFromImage(image);
    UnloadImage(image);
    if (!IsTextureValid(texture_)) throw std::runtime_error("cannot load entity texture");
}

EntityAppearance::~EntityAppearance() {
    UnloadTexture(texture_);
}
