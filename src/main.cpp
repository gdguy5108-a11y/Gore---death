#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <random>

using namespace geode::prelude;

static float randf(float a, float b) {
    static std::mt19937 rng{std::random_device{}()};
    return std::uniform_real_distribution<float>(a, b)(rng);
}

// One blob of goo that flies in an arc, then shrinks away
static void spawnChunk(CCNode* parent, CCPoint pos, int z) {
    auto chunk = CCDrawNode::create();
    ccColor4F color = { randf(0.45f, 0.9f), 0.f, 0.f, 1.f };
    chunk->drawDot({ 0.f, 0.f }, randf(1.5f, 5.f), color);
    chunk->setPosition(pos);
    parent->addChild(chunk, z);

    float time = randf(0.5f, 1.1f);
    CCPoint offset = { randf(-110.f, 110.f), randf(-90.f, 30.f) };

    chunk->runAction(CCSequence::create(
        CCJumpBy::create(time, offset, randf(20.f, 100.f), 1),
        CCDelayTime::create(0.2f),
        CCScaleTo::create(0.3f, 0.f),
        CCRemoveSelf::create(),
        nullptr
    ));
}

class $modify(GorePlayer, PlayerObject) {
    void playerDestroyed(bool secondPlayer) {
        PlayerObject::playerDestroyed(secondPlayer);

        auto parent = this->getParent();
        if (!PlayLayer::get() || !parent) return;

        auto amount = Mod::get()->getSettingValue<int64_t>("chunks");
        for (int i = 0; i < amount; i++) {
            spawnChunk(parent, this->getPosition(), this->getZOrder() + 10);
        }
    }
};
