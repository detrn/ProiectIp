#pragma once

#include "entities/entity.h"
#include "raylib.h"
#include <map>

class EntityAppearance {
public:
    explicit EntityAppearance(AppearanceId id);
    ~EntityAppearance();
    EntityAppearance(const EntityAppearance&) = delete;
    EntityAppearance& operator=(const EntityAppearance&) = delete;
    const Texture2D& texture() const { return texture_; }

private:
    Texture2D texture_{};
};

class AppearanceFactory {
public:
    const EntityAppearance& get(AppearanceId id) { return cache_.try_emplace(id, id).first->second; }

private:
    std::map<AppearanceId, EntityAppearance> cache_;
};
