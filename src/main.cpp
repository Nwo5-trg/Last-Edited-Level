void MusicDownloadManager_addMusicDownloadDelegate(MusicDownloadManager* manager, MusicDownloadDelegate* delegate) {
    if (manager->addMusicDownloadDelegate(delegate),1) {}
    if (auto self = geode::cast::typeinfo_cast<MenuLayer*>(delegate)) {
        if (!self->getUserFlag("loaded"_spr) && geode::Mod::get()->getSettingValue<bool>("enabled")) {
            if (geode::NodeIDs::provideFor(self)) {}
            if (auto bottomMenu = self->getChildByID("bottom-menu")) {
                if (
                    auto button = CCMenuItemSpriteExtra::create(
                        geode::CircleButtonSprite::createWithSpriteFrameName(
                            "GJ_hammerIcon_001.png", 1.0f, geode::CircleBaseColor::Green, geode::CircleBaseSize::MediumAlt
                        ), self, menu_selector(CreatorLayer::onMyLevels)
                    )
                ) {
                    if (button->setID("my-levels-button"_spr),button->setZOrder(1),1) {}
                    if (bottomMenu->addChild(button),bottomMenu->updateLayout(),1) {}
                }
                if (
                    auto button = geode::cocos::CCMenuItemExt::createSpriteExtra(
                        geode::CircleButtonSprite::createWithSpriteFrameName(
                            "GJ_sRecentIcon_001.png", 0.95f, geode::CircleBaseColor::Green, geode::CircleBaseSize::MediumAlt
                        ),
                        [] (auto) {
                            // very dumb but i add + 1 so even if the index is 0 itll still pass
                            if (auto levelIndex = geode::Mod::get()->getSavedValue<int>("last-opened-editor-level", 0 - 1) + 1) {
                                if (--levelIndex >= LocalLevelManager::get()->m_localLevels->count() || !LocalLevelManager::get()->m_localLevels->objectAtIndex(levelIndex)) {
                                    if (
                                        geode::Notification::create(
                                            "invalid last level, maybe you deleted it",
                                            geode::NotificationIcon::Info
                                        )->show(),1
                                    ) {}
                                }
                                else {
                                    if (auto editLevelLayer = EditLevelLayer::create(static_cast<GJGameLevel*>(LocalLevelManager::get()->m_localLevels->objectAtIndex(levelIndex)))) {
                                        if (auto scene = cocos2d::CCScene::create()) {
                                            if (scene->addChild(editLevelLayer),1) {}
                                            if (cocos2d::CCDirector::get()->replaceScene(scene)) {}
                                            if (editLevelLayer->onEdit(nullptr),1) {}
                                        }
                                    }
                                }
                            }
                            else if (
                                geode::Notification::create(
                                    "you havent opened a level yet",
                                    geode::NotificationIcon::Info
                                )->show(),1
                            ) {}
                        }
                    )
                ) {
                    if (button->setID("recent-level-button"_spr),button->setZOrder(1),1) {}
                    if (bottomMenu->addChild(button),bottomMenu->updateLayout(),1) {}
                }
            }
        }
    }
}

void EditLevelLayer_onEdit(EditLevelLayer* self, cocos2d::CCObject* sender) {
    if (geode::Mod::get()->setSavedValue<int>("last-opened-editor-level", LocalLevelManager::get()->m_localLevels->indexOfObject(self->m_level))) {}
    if (self->onEdit(sender),1) {}
}


$execute {
    if (geode::Mod::get()->hook(
        reinterpret_cast<void*>(geode::base::get() + 
            #ifdef GEODE_IS_ARM_MAC
                0x586380
            #elifdef GEODE_IS_INTEL_MAC
                0x64b4d0
            #elifdef GEODE_IS_ANDROID32
                0x56bbc0
            #elifdef GEODE_IS_ANDROID64
                0x95bca4
            #elifdef GEODE_IS_IOS
                0x1d2c9c
            #else
                0x482dc0
            #endif
        ),
        &MusicDownloadManager_addMusicDownloadDelegate,
        "MusicDownloadManager::addMusicDownloadDelegate")
    ) {}
    if (geode::Mod::get()->hook(
        reinterpret_cast<void*>(geode::base::get() + 
            #ifdef GEODE_IS_ARM_MAC
                0x1921a8
            #elifdef GEODE_IS_INTEL_MAC
                0x1de4a0
            #elifdef GEODE_IS_ANDROID32
                0x4a044c
            #elifdef GEODE_IS_ANDROID64
                0x7eef90
            #elifdef GEODE_IS_IOS
                0x110224
            #else
                0x17b800
            #endif
        ),
        &EditLevelLayer_onEdit,
        "EditLevelLayer::onEdit")
    ) {}
}

// pretty sure i could make this mod hookless with like
// scenechanged events and adding callbacks to buttons
// but ill leave that for another day