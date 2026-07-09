#include "ground.h"
#include <simple-2d/core.h>
#include <simple-2d/components/static_repetitive_sprite.h>
#include <simple-2d/components/motion.h>
#include <simple-2d/components/collision_body.h>
#include <simple-2d/components/json.h>
#include <simple-2d/utils.h>

simple_2d::Error Ground::Init() {
    auto &engine = simple_2d::Engine::GetInstance();
    auto error = AddComponent<simple_2d::StaticRepetitiveSpriteComponent>();
    if (error != simple_2d::Error::OK) {
        SIMPLE_2D_LOG_ERROR << "Failed to add static_repetitive_sprite component";
        return error;
    }
    error = AddComponent<simple_2d::MotionComponent>();
    if (error != simple_2d::Error::OK) {
        SIMPLE_2D_LOG_ERROR << "Failed to add motion component";
        return error;
    }
    error = AddComponent<simple_2d::CollisionBodyComponent>();
    if (error != simple_2d::Error::OK) {
        SIMPLE_2D_LOG_ERROR << "Failed to add collision_body component";
        return error;
    }
    error = AddComponent<simple_2d::JsonComponent>();
    if (error != simple_2d::Error::OK) {
        SIMPLE_2D_LOG_ERROR << "Failed to add json component";
        return error;
    }
    auto jsonComponent = GetComponent<simple_2d::JsonComponent>();
    jsonComponent->SetJson(nlohmann::json::object({{"type", "ground"}}));
    auto groundBitmapBundle = engine.GetGraphics().LoadImageFromFile("assets/ground_tile.png");
    auto repetitiveSprite = GetComponent<simple_2d::StaticRepetitiveSpriteComponent>();
    repetitiveSprite->SetUnitSurface(groundBitmapBundle.surface);
    repetitiveSprite->SetDimensions(simple_2d::RectangularDimensions<int>(1024, 128));
    auto motion = GetComponent<simple_2d::MotionComponent>();
    motion->SetPosition(simple_2d::XYCoordinate<float>(100, 400));
    auto collisionBody = GetComponent<simple_2d::CollisionBodyComponent>();
    collisionBody->SetSize(simple_2d::RectangularDimensions<float>(1024, 128));
    collisionBody->SetEnabled(true);
    return simple_2d::Error::OK;
}

