#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;

// A private action tag lets MMP replace only its own in-flight animation.
// It does not stop or overwrite actions created by other mods.
inline constexpr int MMP_ANIMATION_ACTION_TAG = 0x4D4D50;

inline void runMMPAnimation(CCNode* node, CCActionInterval* action) {
    if (!node || !action) return;

    node->stopActionByTag(MMP_ANIMATION_ACTION_TAG);
    action->setTag(MMP_ANIMATION_ACTION_TAG);
    node->runAction(action);
}
