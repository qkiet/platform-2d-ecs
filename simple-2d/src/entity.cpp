#include <simple-2d/entity.h>
#include <simple-2d/core.h>

static simple_2d::EntityId currentEntityId = 0;

simple_2d::Entity::Entity() : mEntityId(currentEntityId++) {
    SIMPLE_2D_LOG_INFO << "Created entity " << mEntityId;
}

simple_2d::Entity::~Entity() {
}

simple_2d::EntityId simple_2d::Entity::GetEntityId() const {
    return mEntityId;
}
