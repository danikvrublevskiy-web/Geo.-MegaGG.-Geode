#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/CCScheduler.hpp>

using namespace geode::prelude;

// --- Speedhack implementation ---
class $modify(CCScheduler) {
    void update(float dt) {
        float speed = Mod::get()->getSettingValue<double>("speedhack");
        CCScheduler::update(dt * speed);
    }
};

// --- Noclip & Level Hacks ---
class $modify(MyPlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* p0, GameObject* p1) {
        if (Mod::get()->getSettingValue<bool>("noclip")) return;
        PlayLayer::destroyPlayer(p0, p1);
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (Mod::get()->getSettingValue<bool>("instant-complete")) {
            this->playLayerDisplayed();
            this->levelComplete();
        }
    }
};

// --- Unlock All & Practice Music ---
class $modify(GameManager) {
    bool isIconUnlocked(int p0, IconType p1) {
        if (Mod::get()->getSettingValue<bool>("unlock-all")) return true;
        return GameManager::isIconUnlocked(p0, p1);
    }

    bool getGameVariable(const char* key) {
        if (std::string(key) == "0001" && Mod::get()->getSettingValue<bool>("practice-music")) return true;
        return GameManager::getGameVariable(key);
    }
};

// --- Player Hacks (Solid Wave, Trail, Jump) ---
class $modify(PlayerObject) {
    void pushButton(PlayerButton btn) {
        if (Mod::get()->getSettingValue<bool>("jump-hack")) {
            this->m_isOnGround = true;
        }
        PlayerObject::pushButton(btn);
    }

    void update(float dt) {
        PlayerObject::update(dt);
        
        if (Mod::get()->getSettingValue<bool>("no-trail")) {
            if (this->m_trail) this->m_trail->setVisible(false);
        }

        if (Mod::get()->getSettingValue<bool>("invisible-player")) {
            this->setVisible(false);
        }
    }
};

// --- Object Filtering (No Spikes/Liquid) ---
class $modify(GJBaseGameLayer) {
    void addObject(GameObject* obj) {
        int id = obj->m_objectID;
        
        // No Spikes (Rough IDs)
        if (Mod::get()->getSettingValue<bool>("no-spikes")) {
            if (id == 8 || id == 39 || id == 103) return;
        }

        // No Liquid
        if (Mod::get()->getSettingValue<bool>("no-liquid")) {
            if (id == 1292 || id == 1293) return;
        }

        GJBaseGameLayer::addObject(obj);
    }
};

$on_mod(Loaded) {
    log::info("Android Mega Cheat Pack loaded successfully!");
}