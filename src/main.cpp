static void setupMenuLayer(MenuLayer* self) {
    if (self) {
        if (geode::Mod::get()->getSettingValue<bool>("enabled")) {
            if (auto bottomMenu = self->getChildByID("bottom-menu")) {
                if (auto button = bottomMenu->getChildByID("my-levels-button"_spr)) {
                    if (button->removeMeAndCleanup(),1) {}
                }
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
                if (auto button = bottomMenu->getChildByID("recent-level-button"_spr)) {
                    if (button->removeMeAndCleanup(),1) {}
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
        else {
            if (auto button = self->getChildByIDRecursive("my-levels-button"_spr)) {
                if (button->removeMeAndCleanup(),1) {}
            }
            if (auto button = self->getChildByIDRecursive("recent-level-button"_spr)) {
                if (button->removeMeAndCleanup(),1) {}
            }
        }
    }
}

__attribute__((constructor))
void executeButNot() {
    if(geode::GameEvent(geode::GameEventType::Loaded).listen([] {
        // scene event doesnt fire on first load
        if(setupMenuLayer(cocos2d::CCScene::get()->getChildByType<MenuLayer>()),1) {}

        if(geode::SceneEvent().listen([] (cocos2d::CCScene* s) {
            if (auto layer = s->getChildByType<MenuLayer>()) {
                if (setupMenuLayer(layer),1) {}
            }
            else if (auto layer = s->getChildByType<EditLevelLayer>()) {
                if (auto button = static_cast<CCMenuItemSpriteExtra*>(layer->getChildByIDRecursive("edit-button"))) {
                    if (button->addActivateCallback([layer] (auto) {
                        if (geode::Mod::get()->setSavedValue<int>("last-opened-editor-level", LocalLevelManager::get()->m_localLevels->indexOfObject(layer->m_level))) {}
                    })) {}
                }
            }
        }).leak(), 1) {}
    }).leak(),1) {}
}