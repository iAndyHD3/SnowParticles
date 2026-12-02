#include <Geode/Geode.hpp>
#include "Geode/binding/GJGameLevel.hpp"
#include "Geode/binding/PlayLayer.hpp"
#include "Geode/cocos/cocoa/CCObject.h"
#include "Geode/cocos/particle_nodes/CCParticleExamples.h"
#include "Geode/loader/Mod.hpp"
#include "Geode/loader/SettingV3.hpp"
#include "Geode/ui/Notification.hpp"
#include "Geode/ui/OverlayManager.hpp"



using namespace geode::prelude;

#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>


bool currentlyPersistent = false;
bool pl = Mod::get()->getSettingValue<bool>("playlayer");

CCNode* createParticleSnow() {
    return cocos2d::CCParticleSnow::createWithTotalParticles((Mod::get()->getSettingValue<int64_t>("particle-count")));
}

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;
        auto particle = createParticleSnow();
        particle->setTag(3314);
        // createParticleSnow()->setTag(3314);

        if (!particle) {
            geode::Notification::create("Snow particles mod - Could not create particle!", NotificationIcon::Error);
            return true;
        }

        if (currentlyPersistent)
            return true;

        if (Mod::get()->getSettingValue<bool>("across-layers")) {
            currentlyPersistent = true;
            OverlayManager::get()->addChild(particle);
            return true;
        }

        addChild(particle);

        return true;
    }
};

CCNode* getPersistent() {
    if (!currentlyPersistent)
        return nullptr;

    for (const auto& ref : OverlayManager::get()->getChildrenExt()) {
        if (ref->getTag() == 3314)
            return ref;
    }
    return nullptr;
}

class $modify(PL, PlayLayer) {
    
    void showParticle(float dt) {
        if (auto p = getPersistent()) {
            p->setVisible(true);
            geode::log::info("SET TRUE");
        }
    }

    void hideParticle(float dt) {
    	if (auto p = getPersistent()) {
    	    p->setVisible(false);
    	}
    }

    void setupHasCompleted() {
		if (!pl && currentlyPersistent) {
			this->scheduleOnce(schedule_selector(PL::hideParticle), 0);
		} else if (pl && !currentlyPersistent) {
		    addChild(createParticleSnow());
		}
		if (!pl && currentlyPersistent) {
    		OverlayManager::get()->removeAllChildren();
    		log::info("Attempted to remove snow.");
    	}		
   		return PlayLayer::setupHasCompleted();
    }
 	
    void onQuit() {
		auto particle = createParticleSnow();
      	particle->setTag(3314);
		if (Mod::get()->getSettingValue<bool>("across-layers")) {
			currentlyPersistent = true;
             OverlayManager::get()->addChild(particle);
        }    	
    	GameManager::get()->scheduleOnce(schedule_selector(PL::showParticle), 0);
        return PlayLayer::onQuit();
    }
};
