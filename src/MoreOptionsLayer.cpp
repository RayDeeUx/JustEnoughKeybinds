#include <Geode/modify/GameSettingsLayer.hpp>
#include "Utils.hpp"

using namespace geode::prelude;

#define DEFINE_KEYBIND\
	void defineKeybind(std::string id, std::function<void()> callback) {\
		this->addEventListener(\
			KeybindSettingPressedEventV3(Mod::get(), id),\
			[this, callback](Keybind const& keybind, bool down, bool repeat, double timestamp) {\
				if (!down || repeat) return;\
				callback();\
			}\
		);\
	}

#define PRESS(query) Utils::activateButtonSafe(query, this);
#define RETURN_IF_DISABLED(setting) if (!Utils::modEnabled() || !Utils::getBool(setting)) return ret;

class $modify(MyGameSettingsLayer, GameSettingsLayer) {
	DEFINE_KEYBIND
	static GameSettingsLayer* create(GJBaseGameLayer* bgl, int probPage) {
		auto ret = GameSettingsLayer::create(bgl, probPage);
		if (!ret) return nullptr;
		RETURN_IF_DISABLED("moreOptionsLayer")
		ret->defineKeybind("previous-options-page", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > button-menu > prev-button")
		});
		ret->defineKeybind("next-options-page", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > button-menu > next-button")
		});
		ret->defineKeybind("gameplay-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > gameplay-button")
		});
		ret->defineKeybind("visual-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > visual-button")
		});
		ret->defineKeybind("practice-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > practice-button")
		});
		ret->defineKeybind("editor-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > editor-button")
		});
		ret->defineKeybind("audio-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > audio-button")
		});
		ret->defineKeybind("other-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > other-button")
		});
		ret->defineKeybind("keys-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > keys-button")
		});
		return ret;
	}
};
