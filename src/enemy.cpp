#include "enemy.h"
#include <simple-2d/core.h>
#include <simple-2d/utils.h>
#include <simple-2d/components/animated_sprite.h>
#include <simple-2d/components/motion.h>
#include <simple-2d/components/behavior_script.h>
#include <simple-2d/components/json.h>
#include <simple-2d/components/collision_body.h>
#include <simple-2d/components/downward_gravity.h>

#define MOVE_SPEED_PER_TICKS 2
#define JUMP_INITIAL_SPEED_WHEN_PLAYER_HIT_HEAD 6


simple_2d::Error Enemy::Init() {
    auto &engine = simple_2d::Engine::GetInstance();
    auto error = AddComponent<simple_2d::AnimatedSprite>();
    if (error != simple_2d::Error::OK) {
        SIMPLE_2D_LOG_ERROR << "Failed to add animated_sprite component";
        return error;
    }
    error = AddComponent<simple_2d::MotionComponent>();
    if (error != simple_2d::Error::OK) {
        SIMPLE_2D_LOG_ERROR << "Failed to add motion component";
        return error;
    }
    error = AddComponent<simple_2d::DownwardGravity>();
    if (error != simple_2d::Error::OK) {
        SIMPLE_2D_LOG_ERROR << "Failed to add downward_gravity component";
        return error;
    }
    error = AddComponent<simple_2d::JsonComponent>();
    if (error != simple_2d::Error::OK) {
        SIMPLE_2D_LOG_ERROR << "Failed to add json component";
        return error;
    }
    error = AddComponent<simple_2d::CollisionBodyComponent>();
    if (error != simple_2d::Error::OK) {
        SIMPLE_2D_LOG_ERROR << "Failed to add collision_body component";
        return error;
    }
    error = AddComponent<simple_2d::BehaviorScript>();
    if (error != simple_2d::Error::OK) {
        SIMPLE_2D_LOG_ERROR << "Failed to add behaviro_script component";
        return error;
    }
    auto animatedSprite = GetComponent<simple_2d::AnimatedSprite>();
    auto bitmap = engine.GetGraphics().LoadImageFromFile("assets/player_idle_1.png");
    animatedSprite->AddAnimation(0, bitmap.texture, 5);
    bitmap = engine.GetGraphics().LoadImageFromFile("assets/player_idle_2.png");
    animatedSprite->AddAnimation(0, bitmap.texture, 5);
    bitmap = engine.GetGraphics().LoadImageFromFile("assets/player_idle_3.png");
    animatedSprite->AddAnimation(0, bitmap.texture, 5);
    animatedSprite->PlayAnimation(0);
    auto motion = GetComponent<simple_2d::MotionComponent>();
    motion->SetPosition(simple_2d::XYCoordinate<float>(600, 200));
    motion->SetVelocityOneAxis(simple_2d::Axis::X, -MOVE_SPEED_PER_TICKS);
    auto json = GetComponent<simple_2d::JsonComponent>();
    json->SetJson(nlohmann::json::parse(R"(
        {
            "type": "enemy",
            "is_dead": true
        }
    )"));
    auto collisionBody = GetComponent<simple_2d::CollisionBodyComponent>();
    // @TODO: Very hard-cody. Will use another method to get size of sprite then apply to collision body
    collisionBody->SetSize(simple_2d::RectangularDimensions<float>(60, 112));
    collisionBody->SetEnabled(true);
    collisionBody->SetOnCollisionCallback([](simple_2d::EntityContext ctx1, simple_2d::EntityContext ctx2, simple_2d::CollisionBodyComponent::CollisionType collisionType) {
        SIMPLE_2D_LOG_INFO << "Enemy collide with entity " << ctx2.id;
        auto &engine = simple_2d::Engine::GetInstance();
        auto jsonComponent1 = ctx1.Get<simple_2d::JsonComponent>();
        auto jsonComponent2 = ctx2.Get<simple_2d::JsonComponent>();
        auto jsonData1 = jsonComponent1->GetJson();
        auto jsonData2 = jsonComponent2->GetJson();
        if (jsonData2.contains("type") && jsonData2["type"] == "player") {
            SIMPLE_2D_LOG_INFO << "Enemy hit player";
            if (collisionType != simple_2d::CollisionBodyComponent::CollisionType::Cb1TopEdgeCollidingWithCb2BottomEdge) {
                // simple this is the case that player will die
                return;
            }
            auto motionComponent1 = ctx1.Get<simple_2d::MotionComponent>();
            auto collisionBody1 = ctx1.Get<simple_2d::CollisionBodyComponent>();
            collisionBody1->SetEnabled(false);
            motionComponent1->SetVelocityOneAxis(simple_2d::Axis::Y, -JUMP_INITIAL_SPEED_WHEN_PLAYER_HIT_HEAD);
            SIMPLE_2D_LOG_INFO << "Enemy is dead";
            jsonData1["is_dead"] = true;
        }
    });
    // This ontick callback is simple for cleaning up enemy if they're dead and fall to certain distance
    auto behaviorScript = GetComponent<simple_2d::BehaviorScript>();
    behaviorScript->SetOnTickEventCallback([](simple_2d::EntityContext ctx){\
        auto &engine = simple_2d::Engine::GetInstance();
        auto jsonComponent = ctx.Get<simple_2d::JsonComponent>();
        auto jsonData = jsonComponent->GetJson();
        if (!jsonData["is_dead"]) {
            return;
        }
        auto motionComponent = ctx.Get<simple_2d::MotionComponent>();
        auto posY = motionComponent->GetPositionOneAxis(simple_2d::Axis::Y);
        SIMPLE_2D_LOG_DEBUG << "Position of enemy is " << posY;
        if (posY > 500) {
            auto scene = engine.GetCurrentScene();
            SIMPLE_2D_LOG_DEBUG << "Enemy is requested to be deleted now!";
            scene->RequestDeleteEntity(ctx.id);
        }

    });
    return simple_2d::Error::OK;
}


