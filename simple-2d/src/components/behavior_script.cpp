#include <simple-2d/components/behavior_script.h>
#include <simple-2d/core.h>

void simple_2d::BehaviorScript::SetOnTickEventCallback(std::function<void(EntityContext)> callback) {
    mOnTickCallback = callback;
}

void simple_2d::BehaviorScript::SetOnKeyPressedEventCallback(std::function<void(EntityContext, const SDL_Event &)> callback) {
    mOnKeyPressedCallback = callback;
}

void simple_2d::BehaviorScript::SetOnKeyReleasedEventCallback(std::function<void(EntityContext, const SDL_Event &)> callback) {
    mOnKeyReleasedCallback = callback;
}

simple_2d::BehaviorScript::BehaviorScript(EntityId entityId) {
    mEntityId = entityId;
    mCtx = EntityContext{
        .id = entityId
    };
}

simple_2d::Error simple_2d::BehaviorScript::Step() {
    // Handle all key events first before tick
    for (auto& event : Engine::GetInstance().GetEvents()) {
        if (event.type == SDL_EVENT_KEY_DOWN) {
            if (mOnKeyPressedCallback) {
                mOnKeyPressedCallback(mCtx, event);
            }
        } else if (event.type == SDL_EVENT_KEY_UP) {
            if (mOnKeyReleasedCallback) {
                mOnKeyReleasedCallback(mCtx, event);
            }
        }
    }
    // Handle tick
    if (mOnTickCallback) {
        mOnTickCallback(mCtx);
    }

    return Error::OK;
}

simple_2d::BehaviorScriptComponentManager::BehaviorScriptComponentManager() {
    SetName("behavior_script");
}

void simple_2d::BehaviorScriptComponentManager::DoStep() {
    for (auto &component : mComponents) {
        auto behaviorScript = std::static_pointer_cast<BehaviorScript>(component.second);
        behaviorScript->Step();
    }
}
