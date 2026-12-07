#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/IDManager.hpp>
#include "includes/TitleAnim.hpp"
#include "includes/CenterAnim.hpp"
#include "includes/BottomAnim.hpp"
#include "includes/LinksAnim.hpp"
#include "includes/SideAnim.hpp"
#include "includes/ProfileAnim.hpp"
#include "includes/RightAnim.hpp"
#include "includes/HideMenu.hpp"

using namespace geode::prelude;


bool menusAreHidden = false;
CCSize winSize;
int64_t speed = 2;
std::string slideType = "Back Out";
bool reDashSupport = false;
bool btnRepos = false;
bool profBtnRepos = false;
bool infoBtn = false;
bool linksMenu = false;
bool sideLayoutActive = false;
AnimateSide::Config sideConfig;
CCMenu* bottomMenu = nullptr;
CCMenu* rightMenu = nullptr;
float rightX = 0.f;
float rightY = 0.f;

void setActiveMenuLayer(CCNode* layer);

static void setExtraMenuVisibility(CCNode* parent, bool visible) {
    if (!parent) return;

    constexpr const char* ids[] = {
        "main-title", "main-menu", "bottom-menu", "profile-menu",
        "player-username", "social-media-menu", "right-side-menu",
        "news-menu", "close-menu", "top-right-menu", "side-menu",
        "more-games-menu", "character-select-hint", "level-editor-hint",
        "view-profile-hint", "play-gamepad-icon", "editor-gamepad-icon",
        "icon-kit-gamepad-icon", "settings-gamepad-icon",
        "mouse-gamepad-icon", "click-gamepad-icon",
        "mouse-gamepad-label", "click-gamepad-label",
        "main-menu-plus-scroll-layer", "main-menu-plus-side-background",
        "main-menu-plus-scroll-controls"
    };

    for (auto id : ids) {
        auto node = parent->getChildByID(id);
        if (!node) continue;

        if (!visible) {
            if (!node->getUserObject("mmp-original-visibility")) {
                node->setUserObject(
                    "mmp-original-visibility",
                    CCFloat::create(node->isVisible() ? 1.f : 0.f)
                );
            }
            node->setVisible(false);
        } else if (auto original = typeinfo_cast<CCFloat*>(
            node->getUserObject("mmp-original-visibility")
        )) {
            node->setVisible(original->getValue() > 0.5f);
        }
    }
}

class $modify(AnimMenuLayer, MenuLayer) {
	static void onModify(auto& self) {
		if (!self.setHookPriority("MenuLayer::init", Priority::Last)) {
			log::warn("Could not set Main Menu Plus Reforged's MenuLayer hook to last priority");
		}
	}

	bool init() override {
		if (!MenuLayer::init()) return false;

		// Geode 6 provides MenuLayer node IDs before this hook runs.
		// Do not register the same IDs a second time; only inspect the nodes below.
		bool nodeIDsProvided = getChildByID("bottom-menu") != nullptr &&
			getChildByID("side-menu") != nullptr;


		setActiveMenuLayer(nullptr);
		bottomMenu = nullptr;
		rightMenu = nullptr;
		rightX = 0.f;
		rightY = 0.f;
		menusAreHidden = false;
		sideLayoutActive = false;

		// Resolve runtime state only after the game has initialized the menu.
		winSize = CCDirector::sharedDirector()->getWinSize();
		speed = Mod::get()->getSettingValue<int64_t>("slide-speed");
		slideType = Mod::get()->getSettingValue<std::string>("slide-type");
		// The side-menu layout is now the standard layout; ignore the old
		// horizontal-row setting so saved configurations cannot disable it.
		btnRepos = false;
		profBtnRepos = Mod::get()->getSettingValue<bool>("profbtnrepos");
		infoBtn = Mod::get()->getSettingValue<bool>("disable-info");
		linksMenu = Mod::get()->getSettingValue<bool>("toggle-links");

		sideConfig.viewportWidth = static_cast<float>(Mod::get()->getSettingValue<int64_t>("side-menu-width"));
		sideConfig.viewportHeight = static_cast<float>(Mod::get()->getSettingValue<int64_t>("side-menu-height"));
		sideConfig.iconScale = static_cast<float>(Mod::get()->getSettingValue<int64_t>("side-icon-scale")) / 100.f;
		sideConfig.spacing = static_cast<float>(Mod::get()->getSettingValue<int64_t>("side-icon-spacing"));
		sideConfig.leftOffset = static_cast<float>(Mod::get()->getSettingValue<int64_t>("side-menu-left-offset"));
		sideConfig.mouseWheel = Mod::get()->getSettingValue<bool>("scroll-mouse-wheel");
		sideConfig.background = Mod::get()->getSettingValue<bool>("side-menu-background");
		sideConfig.showArrows = Mod::get()->getSettingValue<bool>("show-scroll-arrows");
		sideConfig.backgroundOpacity = static_cast<float>(Mod::get()->getSettingValue<int64_t>("side-menu-background-opacity"));

		reDashSupport = Loader::get()->isModLoaded("ninxout.redash");
		
		if (reDashSupport) {
			profBtnRepos = false;
		} // To prevent whatever happens with these 2 combined

		bool enable = Mod::get()->getSettingValue<bool>("enable-mod");

		log::info(
			"MMP Reforged: IDs provided={}, bottom-menu={}, side-menu={}, enabled={}, horizontal={}, ReDash={}",
			nodeIDsProvided,
			getChildByID("bottom-menu") != nullptr,
			getChildByID("side-menu") != nullptr,
			enable,
			btnRepos,
			reDashSupport
		);

		// Needed for the mod to work even if its disabled with the toggle
		float profileY = 45.0f;
		auto profileMenu = getChildByID("profile-menu");
		auto userName = getChildByID("player-username");
		
		// If the mod isnt enabled & linksMenu isnt on, do this
		if (!linksMenu && !enable) {
			if (profileMenu) profileMenu->setPositionY(profileY);
			if (userName) userName->setPositionY(profileY * 2 - 5.0f);
		}

		auto links = getChildByID("social-media-menu");

		if (!linksMenu && links) {
			// Hide only vanilla social buttons. Leave third-party children visible.
			constexpr const char* socialButtonIDs[] = {
				"robtop-logo-button", "facebook-button", "twitter-button",
				"youtube-button", "twitch-button", "discord-button"
			};
			for (auto id : socialButtonIDs) {
				if (auto button = links->getChildByID(id)) button->setVisible(false);
			}
		}


		rightMenu = typeinfo_cast<CCMenu*>(getChildByID("right-side-menu"));
		if (rightMenu) {
			rightX = rightMenu->getPositionX();
			rightY = rightMenu->getPositionY() - 20.f;
		} else {
			rightX = 0.f;
			rightY = 0.f;
		}

		if (enable) {
			bottomMenu = typeinfo_cast<CCMenu*>(getChildByID("bottom-menu"));

			if (!reDashSupport) {
				auto hideMenu = HideMenu::create(winSize, reDashSupport);
				if (hideMenu) {
					this->addChild(hideMenu);
					auto hideBtn = CCMenuItemToggler::create(
						CCSprite::createWithSpriteFrameName("hideBtn_001.png"),
						CCSprite::create("MMP_showBtn_001.png"_spr),
						this,
						menu_selector(AnimMenuLayer::hideBtnClicked)
					);
					if (hideBtn) {
						hideMenu->addChild(hideBtn);
						hideBtn->setPosition({22.f, 22.f});
					}
				}
			}

			AnimateTitle::animate(this, winSize, speed, slideType, false);
				
			AnimateCenter::animate(this, winSize, speed, slideType, reDashSupport);

			if (btnRepos && !reDashSupport) {
				AnimateBottom::animate(this, bottomMenu, winSize, speed, slideType, reDashSupport, false);
			}

			AnimateLinks::animate(this, winSize, speed, slideType, linksMenu, reDashSupport, btnRepos, false);

			auto leftSideMenu = AnimateSide::animate(this, bottomMenu, winSize, speed, slideType, btnRepos, reDashSupport, sideConfig, false);
			sideLayoutActive = leftSideMenu != nullptr;
			setActiveMenuLayer(sideLayoutActive ? this : nullptr);

			log::info(
				"MMP side layout: active={}, horizontal-setting={}, ReDash={}, bottom-buttons={}, content-buttons={}, scroll-layer={}",
				sideLayoutActive,
				btnRepos,
				reDashSupport,
				bottomMenu ? bottomMenu->getChildrenCount() : 0,
				leftSideMenu ? leftSideMenu->getChildrenCount() : 0,
				AnimateSide::getScrollLayer(this) != nullptr
			);

			if (sideLayoutActive) {
				AnimateSide::updateArrowButtons(
					this,
					this,
					menu_selector(AnimMenuLayer::scrollUpClicked),
					menu_selector(AnimMenuLayer::scrollDownClicked),
					sideConfig,
					winSize,
					speed,
					slideType,
					false
				);
			}
			if (!leftSideMenu && reDashSupport) {
				leftSideMenu = typeinfo_cast<CCMenu*>(getChildByID("side-menu"));
			}

						// Recalculate Geode's controller hint after changing the menu layout.
			if (sideLayoutActive) {
				if (auto settingsButton = leftSideMenu->getChildByID("settings-button")) {
					if (auto settingsHint = getChildByID("settings-gamepad-icon")) {
						settingsHint->setPosition(
							this->convertToNodeSpace(leftSideMenu->convertToWorldSpace(settingsButton->getPosition()))
						);
					}
				}
			}

			AnimateProfile::animate(this, winSize, speed, slideType, reDashSupport, linksMenu, profBtnRepos, btnRepos, false);

			AnimateRight::animate(this, winSize, speed, slideType, false, rightX, rightY);


			if (!infoBtn) {
				auto modInfoBtn = CCMenuItemSpriteExtra::create(
					CCSprite::createWithSpriteFrameName("GJ_plainBtn_001.png"),
					this,
					menu_selector(AnimMenuLayer::modInfoBtnClicked)
				);

				if (modInfoBtn) {
					modInfoBtn->setID("main-menu-plus-info-button"_spr);
					if (btnRepos && !reDashSupport && bottomMenu) {
						bottomMenu->addChild(modInfoBtn);
					} else if (leftSideMenu) {
						leftSideMenu->addChild(modInfoBtn);
					} else if (bottomMenu) {
						bottomMenu->addChild(modInfoBtn);
					}

					auto modInfoBtnText = CCLabelBMFont::create("?", "bigFont.fnt");
					if (modInfoBtnText) {
						modInfoBtnText->setID("main-menu-plus-info-label"_spr);
						modInfoBtn->addChild(modInfoBtnText);
						modInfoBtnText->setPosition({23.875, 25.500});
					}
				}
			}

			auto modSettingsBtn = CCMenuItemSpriteExtra::create(
				CCSprite::createWithSpriteFrameName("accountBtn_settings_001.png"),
				this,
				menu_selector(AnimMenuLayer::modSettingsBtnClicked)
			);

			if (modSettingsBtn) {
				modSettingsBtn->setID("main-menu-plus-settings-button"_spr);
				if (btnRepos && !reDashSupport && bottomMenu) {
					bottomMenu->addChild(modSettingsBtn);
				} else if (leftSideMenu) {
					leftSideMenu->addChild(modSettingsBtn);
				} else if (bottomMenu) {
					bottomMenu->addChild(modSettingsBtn);
				}
			}

			if (sideLayoutActive) {
				AnimateSide::updateLayout(leftSideMenu, AnimateSide::getScrollLayer(this), sideConfig);
				if (leftSideMenu) leftSideMenu->updateLayout();
			} else if (reDashSupport && leftSideMenu) {
				leftSideMenu->updateLayout();
			} else if (btnRepos && !reDashSupport && bottomMenu) {
				bottomMenu->updateLayout();
			}

			// The menu is laid out synchronously above. Avoid scheduling a second
			// pass against MenuLayer children after init has returned.
			}

			geode::log::info("OMM: {}", reDashSupport);
		return true;

	}


	void modInfoBtnClicked(CCObject* sender) {
		FLAlertLayer::create(
			"Mod Info",
			"This Mod Reworks The Main Menu With Animations and other!",
			"OK"
		)->show();
	}

	void scrollUpClicked(CCObject*) {
		AnimateSide::scrollBy(this, -static_cast<float>(Mod::get()->getSettingValue<int64_t>("scroll-step")));
	}

	void scrollDownClicked(CCObject*) {
		AnimateSide::scrollBy(this, static_cast<float>(Mod::get()->getSettingValue<int64_t>("scroll-step")));
	}

	void modSettingsBtnClicked(CCObject* sender) {
		openSettingsPopup(Mod::get(), false);
		log::info("Opened Settings");
	}
		

	void hideBtnClicked(CCObject* sender) {
		menusAreHidden = static_cast<CCMenuItemToggler*>(sender)->isToggled();
		if (menusAreHidden) {
			AnimateTitle::hide(this, winSize, speed, slideType);
			AnimateCenter::hide(this, winSize, speed, slideType, reDashSupport);
			if (sideLayoutActive) {
				AnimateSide::hide(this, speed);
			} else if (btnRepos && !reDashSupport) {
				AnimateBottom::hide(this, bottomMenu, winSize, speed, slideType);
			}
			AnimateProfile::hide(this, winSize, speed, slideType, reDashSupport, linksMenu, profBtnRepos, btnRepos);
			AnimateLinks::hide(this, winSize, speed, slideType, linksMenu, btnRepos);
			AnimateRight::hide(this, winSize, speed, slideType);
			setExtraMenuVisibility(this, false);
		}
		else {
			setExtraMenuVisibility(this, true);
			AnimateTitle::animate(this, winSize, speed, slideType, true);
			AnimateCenter::animate(this, winSize, speed, slideType, reDashSupport);
			if (sideLayoutActive) {
				AnimateSide::animate(this, bottomMenu, winSize, speed, slideType, btnRepos, reDashSupport, sideConfig, true);
				AnimateSide::updateArrowButtons(
					this,
					this,
					menu_selector(AnimMenuLayer::scrollUpClicked),
					menu_selector(AnimMenuLayer::scrollDownClicked),
					sideConfig,
					winSize,
					speed,
					slideType,
					true
				);
			} else if (btnRepos && !reDashSupport) {
				AnimateBottom::animate(this, bottomMenu, winSize, speed, slideType, reDashSupport, true);
			}
			AnimateProfile::animate(this, winSize, speed, slideType, reDashSupport, linksMenu, profBtnRepos, btnRepos, true);
			AnimateLinks::animate(this, winSize, speed, slideType, linksMenu, reDashSupport, btnRepos, true);
			AnimateRight::animate(this, winSize, speed, slideType, true, rightX, rightY);
		}
	}
};