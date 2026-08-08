#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Windows.h>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) {
			return false;
		}

		/*boilerplate code
		log::debug("Hello from my MenuLayer::init hook! This layer has {} children.", this->getChildrenCount());

		auto myButton = CCMenuItemSpriteExtra::create(
			CCSprite::createWithSpriteFrameName("GJ_likeBtn_001.png"),
			this,
			menu_selector(MyMenuLayer::onMyButton)
		);

		auto menu = this->getChildByID("bottom-menu");
		menu->addChild(myButton);

		myButton->setID("my-button"_spr);
		menu->updateLayout();
		*/

		MessageBox(NULL, "Test", "Geode", MB_OK);

		return true;
	}

	/*
	void onMyButton(CCObject*) {
		MessageBox(NULL, "Hello from my custom mod!", "Geode", MB_OK);
	}
	*/
};