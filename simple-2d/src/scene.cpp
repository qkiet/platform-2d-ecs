#include <simple-2d/scene.h>
#include <simple-2d/utils.h>
#include <simple-2d/components/behavior_script.h>
#include <simple-2d/components/downward_gravity.h>
#include <simple-2d/components/static_sprite.h>
#include <simple-2d/components/motion.h>
#include <simple-2d/components/animated_sprite.h>
#include <simple-2d/components/json.h>
#include <simple-2d/components/static_repetitive_sprite.h>
#include <simple-2d/components/collision_body.h>

simple_2d::Scene::Scene(RectangularDimensions<int> dimensions) : mDimensions(dimensions) {
}

simple_2d::RectangularDimensions<int> simple_2d::Scene::GetDimensions() const {
    return mDimensions;
}

simple_2d::Error simple_2d::Scene::Init() {
    if (mIsInitialized) {
        return Error::OK;
    }
    mIsInitialized = true;
    mAnimatedSpriteComponentManager = std::make_shared<AnimatedSpriteComponentManager>();
    mBehaviorScriptComponentManager = std::make_shared<BehaviorScriptComponentManager>();
    mDownwardGravityComponentManager = std::make_shared<DownwardGravityComponentManager>();
    mStaticSpriteComponentManager = std::make_shared<StaticSpriteComponentManager>();
    mMotionComponentManager = std::make_shared<MotionComponentManager>();
    mJsonComponentManager = std::make_shared<JsonComponentManager>();
    mStaticRepetitiveSpriteComponentManager = std::make_shared<StaticRepetitiveSpriteComponentManager>();
    mCollisionBodyComponentManager = std::make_shared<CollisionBodyComponentManager>();
    return Error::OK;
}

template <>
std::shared_ptr<simple_2d::ComponentManager> simple_2d::Scene::GetComponentManager<simple_2d::AnimatedSprite>() {
    return mAnimatedSpriteComponentManager;
}

template <>
std::shared_ptr<simple_2d::ComponentManager> simple_2d::Scene::GetComponentManager<simple_2d::BehaviorScript>() {
    return mBehaviorScriptComponentManager;
}

template <>
std::shared_ptr<simple_2d::ComponentManager> simple_2d::Scene::GetComponentManager<simple_2d::CollisionBodyComponent>() {
    return mDownwardGravityComponentManager;
}

template <>
std::shared_ptr<simple_2d::ComponentManager> simple_2d::Scene::GetComponentManager<simple_2d::DownwardGravity>() {
    return mDownwardGravityComponentManager;
}

template <>
std::shared_ptr<simple_2d::ComponentManager> simple_2d::Scene::GetComponentManager<simple_2d::JsonComponent>() {
    return mJsonComponentManager;
}

template <>
std::shared_ptr<simple_2d::ComponentManager> simple_2d::Scene::GetComponentManager<simple_2d::StaticSpriteComponent>() {
    return mStaticSpriteComponentManager;
}

template <>
std::shared_ptr<simple_2d::ComponentManager> simple_2d::Scene::GetComponentManager<simple_2d::MotionComponent>() {
    return mMotionComponentManager;
}

template <>
std::shared_ptr<simple_2d::ComponentManager> simple_2d::Scene::GetComponentManager<simple_2d::StaticRepetitiveSpriteComponent>() {
    return mStaticRepetitiveSpriteComponentManager;
}
simple_2d::Error simple_2d::Scene::Step() {
    mBehaviorScriptComponentManager->Step();
    mDownwardGravityComponentManager->Step();
    mStaticSpriteComponentManager->Step();
    mCollisionBodyComponentManager->Step();
    mMotionComponentManager->Step();
    mAnimatedSpriteComponentManager->Step();
    mStaticRepetitiveSpriteComponentManager->Step();
    SIMPLE_2D_LOG_DEBUG << "Stepping component managers done";
    // Delete queued entity Id
    // NOTE: I really don't know whether this is good idea for removing entity from scene. I choose
    // this solution because I think that removing it after step through all component manager is better idea
    // than remove enity inside step function
    for (auto &entityId: mEntityIdsToDelete) {
        // To remove entity is simple: just remove every component of that entity
        // RemoveEntity a non-existing component of entity is OK
        mBehaviorScriptComponentManager->RemoveComponentOfEntity(entityId);
        mDownwardGravityComponentManager->RemoveComponentOfEntity(entityId);
        mStaticSpriteComponentManager->RemoveComponentOfEntity(entityId);
        mCollisionBodyComponentManager->RemoveComponentOfEntity(entityId);
        mMotionComponentManager->RemoveComponentOfEntity(entityId);
        mAnimatedSpriteComponentManager->RemoveComponentOfEntity(entityId);
        mStaticRepetitiveSpriteComponentManager->RemoveComponentOfEntity(entityId);
    }
    mEntityIdsToDelete.clear();
    return Error::OK;
}


void simple_2d::Scene::RequestDeleteEntity(EntityId entityId) {
    SIMPLE_2D_LOG_DEBUG << "Request delete entity " << entityId;
    mEntityIdsToDelete.push_back(entityId);
}
