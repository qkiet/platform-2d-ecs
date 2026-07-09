#ifndef SIMPLE_2D_SCENE_H
#define SIMPLE_2D_SCENE_H

#include "geometry.h"
#include "component.h"

namespace simple_2d {
    class Scene {
    private:
        bool mIsInitialized = false;
        RectangularDimensions<int> mDimensions;
        std::shared_ptr<ComponentManager> mAnimatedSpriteComponentManager;
        std::shared_ptr<ComponentManager> mBehaviorScriptComponentManager;
        std::shared_ptr<ComponentManager> mCollisionBodyComponentManager;
        std::shared_ptr<ComponentManager> mDownwardGravityComponentManager;
        std::shared_ptr<ComponentManager> mJsonComponentManager;
        std::shared_ptr<ComponentManager> mMotionComponentManager;
        std::shared_ptr<ComponentManager> mStaticRepetitiveSpriteComponentManager;
        std::shared_ptr<ComponentManager> mStaticSpriteComponentManager;
        std::vector<EntityId> mEntityIdsToDelete;
    public:
        Scene(RectangularDimensions<int> dimensions);
        ~Scene() = default;
        Error Init();
        RectangularDimensions<int> GetDimensions() const;
        template<class T>
        std::shared_ptr<ComponentManager> GetComponentManager();
        void RequestDeleteEntity(EntityId entityId);
        Error Step();
    };
}
#endif // SIMPLE_2D_SCENE_H
