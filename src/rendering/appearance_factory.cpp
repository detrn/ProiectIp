#include "appearance_factory.h"
#include "palette.h"
#include <stdexcept>

EntityAppearance::EntityAppearance(AppearanceId id) {
    constexpr int size = 48;
    Image image = GenImageColor(size, size, BLANK);
    if (!IsImageValid(image)) throw std::runtime_error("cannot create entity image");
    if (id == AppearanceId::Player) {
        ImageDrawCircle(&image, 24, 24, 16, palette::player);
    } else {
        // A neutral texture takes either box color at draw time.
        ImageDrawRectangle(&image, 7, 7, 34, 34, WHITE);
        ImageDrawRectangleLines(&image, Rectangle{10, 10, 28, 28}, 2, Color{190, 190, 190, 255});
    }
    texture_ = LoadTextureFromImage(image);
    UnloadImage(image);
    if (!IsTextureValid(texture_)) throw std::runtime_error("cannot load entity texture");
}

EntityAppearance::~EntityAppearance() {
    UnloadTexture(texture_);
}
