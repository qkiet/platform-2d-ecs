#ifndef SIMPLE_2D_ENTITY_H
#define SIMPLE_2D_ENTITY_H
#include <cstdint>
#include "error_type.h"
#include <string>
#include <memory>
#include <map>
#include "component.h"
#include "generic_types.h"
#include <simple-2d/utils.h>
#include "core.h"

namespace simple_2d {


    class Entity {
    public:
        Entity();
        ~Entity();
        EntityId GetEntityId() const;
        template<class T>
        Error AddComponent() {
            auto componentManager = Engine::GetInstance().GetComponentManager<T>();
            if (componentManager == nullptr) {
                SIMPLE_2D_LOG_ERROR << "Failed to get component manager for component";
                return Error::NOT_EXISTS;
            }
            auto component = Component::CreateComponent<T>(mEntityId);
            if (component == nullptr) {
                SIMPLE_2D_LOG_ERROR << "Failed to create component for entity " << mEntityId;
                return Error::NOT_EXISTS;
            }
            componentManager->RegisterNewEntity(mEntityId, component);
            SIMPLE_2D_LOG_INFO << "Added component \"" << componentManager->GetName() << "\" for entity " << mEntityId;
            return Error::OK;
        }

        template<class T>
        std::shared_ptr<T> GetComponent() {
            auto componentManager = Engine::GetInstance().GetComponentManager<T>();
            if (componentManager == nullptr) {
                SIMPLE_2D_LOG_ERROR << "Failed to get component manager for component";
                return nullptr;
            }
            return std::static_pointer_cast<T>(componentManager->GetComponent(mEntityId));
        }
    protected:
        EntityId mEntityId; // Entity ID is unique for each entity.
    };

    // This structure is to make callback able to access entity component quickly
    struct EntityContext {
        EntityId id;
        template<class T> std::shared_ptr<T>Get() {
            return std::static_pointer_cast<T>(simple_2d::Engine::GetInstance().GetComponentManager<T>()->GetComponent(id));
        }
    };
}

#endif // SIMPLE_2D_ENTITY_H