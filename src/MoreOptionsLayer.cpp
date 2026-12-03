#include <Geode/modify/GameSettingsLayer.hpp>
#include "Utils.hpp"

using namespace geode::prelude;

#define RETURN_IF_DISABLED(setting) if (!Utils::modEnabled() || !Utils::getBool(setting)) return;
#define PRESS(query) Utils::activateButtonSafe(query, this);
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

class $modify(MyGameSettingsLayer, GameSettingsLayer) {
	DEFINE_KEYBIND
	void setupTabs() {
		GameSettingsLayer::setupTabs();
		this->defineKeybind("previous-options-page", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > button-menu > prev-button")
		});
		this->defineKeybind("next-options-page", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > button-menu > next-button")
		});
		this->defineKeybind("gameplay-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > gameplay-button")
		});
		this->defineKeybind("visual-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > visual-button")
		});
		this->defineKeybind("practice-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > practice-button")
		});
		this->defineKeybind("editor-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > editor-button")
		});
		this->defineKeybind("audio-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > audio-button")
		});
		this->defineKeybind("other-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > other-button")
		});
		this->defineKeybind("keys-tab", [this]() {
			RETURN_IF_DISABLED("moreOptionsLayer")
			PRESS("main-layer > tab-menu > keys-button")
		});
	}
};
