#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/modify/MenuLayer.hpp>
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
CCMenu* bottomMenu = nullptr;
CCMenu* rightMenu = nullptr;
float rightX = 0.f;
float rightY = 0.f;

class $modify(AnimMenuLayer, MenuLayer) {
	bool init() override {
		if (!MenuLayer::init()) return false;

		menusAreHidden = false;
		sideLayoutActive = false;

		// Resolve runtime state only after the game has initialized the menu.
		winSize = CCDirector::sharedDirector()->getWinSize();
		speed = Mod::get()->getSettingValue<int64_t>("slide-speed");
		slideType = Mod::get()->getSettingValue<std::string>("slide-type");
		btnRepos = Mod::get()->getSettingValue<bool>("btn-repos");
		profBtnRepos = Mod::get()->getSettingValue<bool>("profbtnrepos");
		infoBtn = Mod::get()->getSettingValue<bool>("disable-info");
		linksMenu = Mod::get()->getSettingValue<bool>("toggle-links");

		reDashSupport = Loader::get()->isModLoaded("ninxout.redash");
		
		if (reDashSupport) {
			profBtnRepos = false;
		} // To prevent whatever happens with these 2 combined

		bool enable = Mod::get()->getSettingValue<bool>("enable-mod");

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
						hideBtn->setPosition({285, 176});
						hideMenu->updateLayout();
					}
				}
			}

			AnimateTitle::animate(this, winSize, speed, slideType, false);
				
			AnimateCenter::animate(this, winSize, speed, slideType, reDashSupport);

			if (btnRepos && !reDashSupport) {
				AnimateBottom::animate(this, bottomMenu, winSize, speed, slideType, reDashSupport, false);
			}

			AnimateLinks::animate(this, winSize, speed, slideType, linksMenu, reDashSupport, btnRepos, false);

			auto leftSideMenu = AnimateSide::animate(this, winSize, speed, slideType, btnRepos, reDashSupport, false);
			sideLayoutActive = leftSideMenu != nullptr;
			if (!leftSideMenu && reDashSupport) {
				leftSideMenu = typeinfo_cast<CCMenu*>(getChildByID("side-menu"));
			}

			// Recalculate Geode's controller hint after changing the menu layout.
			if (sideLayoutActive) {
				if (auto settingsButton = bottomMenu->getChildByID("settings-button")) {
					if (auto settingsHint = getChildByID("settings-gamepad-icon")) {
						settingsHint->setPosition(
							this->convertToNodeSpace(bottomMenu->convertToWorldSpace(settingsButton->getPosition()))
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
				AnimateSide::updateLayout(bottomMenu);
			} else if (reDashSupport && leftSideMenu) {
				leftSideMenu->updateLayout();
			} else if (btnRepos && !reDashSupport && bottomMenu) {
				bottomMenu->updateLayout();
			}

			// Let later MenuLayer hooks add their buttons before the final layout pass.
			if (sideLayoutActive) {
				queueInMainThread([self = WeakRef(this)] {
					if (auto layer = self.lock()) {
						if (auto menu = typeinfo_cast<CCMenu*>(layer->getChildByID("bottom-menu"))) {
							AnimateSide::updateLayout(menu);
							if (auto settingsButton = menu->getChildByID("settings-button")) {
								if (auto settingsHint = layer->getChildByID("settings-gamepad-icon")) {
									settingsHint->setPosition(
										layer->convertToNodeSpace(menu->convertToWorldSpace(settingsButton->getPosition()))
									);
								}
							}
						}
					}
				});
			}

			geode::log::info("OMM: {}", reDashSupport);
		}
		return true;

	}


	void modInfoBtnClicked(CCObject* sender) {
		FLAlertLayer::create(
			"Mod Info",
			"This Mod Reworks The Main Menu With Animations and other!",
			"OK"
		)->show();
	}

	void modSettingsBtnClicked(CCObject* sender) {
		openSettingsPopup(Mod::get(), false);
		log::info("Opened Settings");
	}
		

	void hideBtnClicked(CCObject* sender) {
		menusAreHidden = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
		if (menusAreHidden) {
			AnimateTitle::hide(this, winSize, speed, slideType);
			AnimateCenter::hide(this, winSize, speed, slideType, reDashSupport);
			if (sideLayoutActive) {
				AnimateSide::hide(this, speed, btnRepos, reDashSupport);
			} else if (btnRepos && !reDashSupport) {
				AnimateBottom::hide(this, bottomMenu, winSize, speed, slideType);
			}
			AnimateProfile::hide(this, winSize, speed, slideType, reDashSupport, linksMenu, profBtnRepos, btnRepos);
			AnimateLinks::hide(this, winSize, speed, slideType, linksMenu, btnRepos);
			AnimateRight::hide(this, winSize, speed, slideType);
		}
		else {
			AnimateTitle::animate(this, winSize, speed, slideType, true);
			AnimateCenter::animate(this, winSize, speed, slideType, reDashSupport);
			if (sideLayoutActive) {
				AnimateSide::animate(this, winSize, speed, slideType, btnRepos, reDashSupport, true);
			} else if (btnRepos && !reDashSupport) {
				AnimateBottom::animate(this, bottomMenu, winSize, speed, slideType, reDashSupport, true);
			}
			AnimateProfile::animate(this, winSize, speed, slideType, reDashSupport, linksMenu, profBtnRepos, btnRepos, true);
			AnimateLinks::animate(this, winSize, speed, slideType, linksMenu, reDashSupport, btnRepos, true);
			AnimateRight::animate(this, winSize, speed, slideType, true, rightX, rightY);
		}
	}
};