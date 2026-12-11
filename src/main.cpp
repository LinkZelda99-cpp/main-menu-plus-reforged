#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/ui/NodeEvent.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "includes/TitleAnim.hpp"
#include "includes/CenterAnim.hpp"
#include "includes/BottomAnim.hpp"
#include "includes/LinksAnim.hpp"
#include "includes/SideAnim.hpp"
#include "includes/ProfileAnim.hpp"
#include "includes/RightAnim.hpp"
#include "includes/GamesAnim.hpp"
#include "includes/HideMenu.hpp"

using namespace geode::prelude;


static void setExtraMenuVisibility(CCNode* parent, bool visible) {
    if (!parent) return;

    constexpr const char* ids[] = {
        "main-title", "main-menu", "bottom-menu", "profile-menu",
        "player-username", "social-media-menu", "right-side-menu",
        "news-menu", "close-menu", "top-right-menu", "side-menu",
        "side-menu-navigation-menu",
        "more-games-menu", "character-select-hint", "level-editor-hint",
        "view-profile-hint", "play-gamepad-icon", "editor-gamepad-icon",
        "icon-kit-gamepad-icon", "settings-gamepad-icon",
        "mouse-gamepad-icon", "click-gamepad-icon",
        "mouse-gamepad-label", "click-gamepad-label",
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

static void setVanillaSocialVisibility(CCNode* menu, bool visible) {
    if (!menu) return;

    constexpr const char* ids[] = {
        "robtop-logo-button", "facebook-button", "twitter-button",
        "youtube-button", "twitch-button", "discord-button"
    };

    for (auto id : ids) {
        auto node = menu->getChildByID(id);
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
	struct Fields {
		CCSize winSize;
		int64_t speed = 2;
		std::string slideType = "Back Out";
		bool reDashSupport = false;
		bool btnRepos = false;
		bool profBtnRepos = false;
		bool infoBtn = false;
		bool linksMenu = false;
		bool sideLayoutActive = false;
		bool layoutApplied = false;
		bool rightPositionInitialized = false;
		bool moreGamesBtn = false;
		float rightX = 0.f;
		float rightY = 0.f;
		float startPos = 0.f;
	};

	void applyDeferredLayout(float) {
		if (m_fields->layoutApplied) return;

		m_fields->winSize = CCDirector::sharedDirector()->getWinSize();
		const bool customSlides = Mod::get()->getSettingValue<bool>("enable-change-slide");
		m_fields->speed = customSlides ? Mod::get()->getSettingValue<int64_t>("slide-speed") : 2;
		m_fields->slideType = customSlides
			? Mod::get()->getSettingValue<std::string>("slide-type")
			: "Back Out";
		m_fields->btnRepos = Mod::get()->getSettingValue<bool>("btn-repos");
		m_fields->moreGamesBtn = Mod::get()->getSettingValue<bool>("toggle-moreGames");
		m_fields->profBtnRepos = Mod::get()->getSettingValue<bool>("profbtnrepos");
		m_fields->infoBtn = Mod::get()->getSettingValue<bool>("disable-info");
		m_fields->linksMenu = !Mod::get()->getSettingValue<bool>("toggle-links");
		m_fields->reDashSupport = Loader::get()->isModLoaded("ninxout.redash");
		if (m_fields->reDashSupport) m_fields->profBtnRepos = false;

		const bool enable = Mod::get()->getSettingValue<bool>("enable-mod");
		setVanillaSocialVisibility(getChildByID("social-media-menu"), !enable || m_fields->linksMenu);
		if (!enable) {
			m_fields->layoutApplied = true;
			return;
		}

		if (!getChildByID("bottom-menu") || !getChildByID("side-menu")) {
			log::warn("MMP deferred layout waiting for the main-menu nodes");
			return;
		}

		if (!m_fields->rightPositionInitialized) {
			if (auto rightMenu = typeinfo_cast<CCMenu*>(getChildByID("right-side-menu"))) {
				m_fields->rightX = rightMenu->getPositionX();
				m_fields->rightY = rightMenu->getPositionY() + mmpScaleY(m_fields->winSize, 20.f);
				m_fields->rightPositionInitialized = true;
			}
		}

		const auto winSize = m_fields->winSize;
		const auto speed = m_fields->speed;
		const auto& slideType = m_fields->slideType;
		const bool reDashSupport = m_fields->reDashSupport;
		const bool btnRepos = m_fields->btnRepos;
		const bool moreGamesBtn = m_fields->moreGamesBtn;
		const bool linksMenu = m_fields->linksMenu;
		const bool profBtnRepos = m_fields->profBtnRepos;
		const bool infoBtn = m_fields->infoBtn;

		auto bottomMenuForLog = typeinfo_cast<CCMenu*>(getChildByID("bottom-menu"));
		auto sideNodeForLog = getChildByID("side-menu");
		log::info(
			"MMP deferred layout pass: enable={}, ReDash={}, bottom={}, side={}, bottomChildren={}, sideChildren={}, hide={}",
			enable,
			reDashSupport,
			bottomMenuForLog != nullptr,
			sideNodeForLog != nullptr,
			bottomMenuForLog ? bottomMenuForLog->getChildrenCount() : 0,
			sideNodeForLog ? sideNodeForLog->getChildrenCount() : 0,
			getChildByID("hide-menu"_spr) != nullptr
		);

		log::info("MMP deferred layout pass: enable={}, ReDash={}", enable, reDashSupport);

		if (!reDashSupport) {
			if (!getChildByID("hide-menu"_spr)) {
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
						hideBtn->setScale(0.8f);
						hideBtn->setOpacity(210);
						hideBtn->setCascadeOpacityEnabled(true);
						hideMenu->addChild(hideBtn);
						hideBtn->setPosition({22.f, 22.f});
					}
				}
			}
		}

		auto bottomMenu = typeinfo_cast<CCMenu*>(getChildByID("bottom-menu"));
		auto sideNode = getChildByID("side-menu");
		bool sideLayoutActive = false;

		if (!reDashSupport && !btnRepos && bottomMenu && sideNode) {
			auto sideMenuNode = typeinfo_cast<CCMenu*>(sideNode);
			if (sideMenuNode) {
				auto sideMenu = static_cast<PageMenu*>(sideMenuNode);
				auto children = bottomMenu->getChildrenExt();
				for (auto child : children) {
					child->retain();
					child->removeFromParentAndCleanup(false);
					sideMenu->addChild(child);
					child->release();
				}

				sideMenu->setContentSize({
					mmpScaleX(winSize, 39.124f),
					mmpScaleY(winSize, 212.f)
				});
				sideMenu->setVisible(true);
				sideMenu->setPosition({
					mmpScaleX(winSize, 25.f),
					winSize.height / 2.f
				});
				bottomMenu->setVisible(false);
				sideLayoutActive = true;
				log::info(
					"MMP transferred bottom buttons: bottomChildren={}, sideChildren={}",
					bottomMenu->getChildrenCount(),
					sideMenu->getChildrenCount()
				);
			}
		}
		m_fields->sideLayoutActive = sideLayoutActive;

		auto infoButtonParent = (btnRepos || !sideLayoutActive) && !reDashSupport && bottomMenu
			? static_cast<CCNode*>(bottomMenu)
			: sideNode;
		if (!infoBtn && infoButtonParent && !infoButtonParent->getChildByID("main-menu-plus-info-button"_spr)) {
			auto modInfoBtn = CCMenuItemSpriteExtra::create(
				CCSprite::createWithSpriteFrameName("GJ_plainBtn_001.png"),
				this,
				menu_selector(AnimMenuLayer::modInfoBtnClicked)
			);
			if (modInfoBtn) {
				modInfoBtn->setID("main-menu-plus-info-button"_spr);
				infoButtonParent->addChild(modInfoBtn);
				auto modInfoBtnText = CCLabelBMFont::create("?", "bigFont.fnt");
				if (modInfoBtnText) {
					modInfoBtnText->setID("main-menu-plus-info-label"_spr);
					modInfoBtn->addChild(modInfoBtnText);
					modInfoBtnText->setPosition({23.875f, 25.500f});
				}
			}
		}

		auto settingsButtonParent = (btnRepos || !sideLayoutActive) && !reDashSupport && bottomMenu
			? static_cast<CCNode*>(bottomMenu)
			: sideNode;
		if (settingsButtonParent && !settingsButtonParent->getChildByID("main-menu-plus-settings-button"_spr)) {
			auto modSettingsBtn = CCMenuItemSpriteExtra::create(
				CCSprite::createWithSpriteFrameName("accountBtn_settings_001.png"),
				this,
				menu_selector(AnimMenuLayer::modSettingsBtnClicked)
			);
			if (modSettingsBtn) {
				modSettingsBtn->setID("main-menu-plus-settings-button"_spr);
				settingsButtonParent->addChild(modSettingsBtn);
			}
		}

		if (sideLayoutActive) {
			AnimateSide::configurePaging(static_cast<PageMenu*>(typeinfo_cast<CCMenu*>(sideNode)));
			bottomMenu->setVisible(false);
		} else if (bottomMenu) {
			bottomMenu->setVisible(true);
		}

		AnimateTitle::animate(this, winSize, speed, slideType, true);
		AnimateCenter::animate(this, winSize, speed, slideType, reDashSupport);
		AnimateLinks::animate(this, winSize, speed, slideType, linksMenu, reDashSupport, btnRepos, true);
		AnimateProfile::animate(this, winSize, speed, slideType, reDashSupport, linksMenu, profBtnRepos, btnRepos, true);
		AnimateRight::animate(this, winSize, speed, slideType, true, m_fields->rightX, m_fields->rightY);
		AnimateGames::animate(this, winSize, speed, slideType, reDashSupport, moreGamesBtn, true, m_fields->startPos);
		if (auto newsMenu = getChildByID("news-menu")) newsMenu->setScale(0.8f);
		setExtraMenuVisibility(this, true);
		m_fields->layoutApplied = true;
	}

	void onEnter() override {
		MenuLayer::onEnter();
		this->resetLayoutForEntry();
		this->scheduleOnce(schedule_selector(AnimMenuLayer::applyDeferredLayout), 0.05f);
		this->scheduleOnce(schedule_selector(AnimMenuLayer::applyDeferredLayout), 0.25f);
	}

	void resetLayoutForEntry() {
		m_fields->layoutApplied = false;
	}

	void onEnterTransitionDidFinish() override {
		MenuLayer::onEnterTransitionDidFinish();
		this->scheduleOnce(schedule_selector(AnimMenuLayer::applyDeferredLayout), 0.10f);
	}

	static void onModify(auto& self) {
		if (!self.setHookPriority("MenuLayer::init", Priority::Last)) {
			log::warn("Could not set Main Menu Plus Reforged's MenuLayer hook to last priority");
		}
	}

	bool init() override {
		if (!MenuLayer::init()) return false;
		m_fields->sideLayoutActive = false;

		// Geode 6 provides MenuLayer node IDs before this hook runs.
		// Do not register the same IDs a second time; only inspect the nodes below.
		bool nodeIDsProvided = getChildByID("bottom-menu") != nullptr &&
			getChildByID("side-menu") != nullptr;


		// Resolve runtime state only after the game has initialized the menu.
		m_fields->winSize = CCDirector::sharedDirector()->getWinSize();
		const bool customSlides = Mod::get()->getSettingValue<bool>("enable-change-slide");
		m_fields->speed = customSlides ? Mod::get()->getSettingValue<int64_t>("slide-speed") : 2;
		m_fields->slideType = customSlides
			? Mod::get()->getSettingValue<std::string>("slide-type")
			: "Back Out";
		m_fields->btnRepos = Mod::get()->getSettingValue<bool>("btn-repos");
		m_fields->moreGamesBtn = Mod::get()->getSettingValue<bool>("toggle-moreGames");
		m_fields->profBtnRepos = Mod::get()->getSettingValue<bool>("profbtnrepos");
		m_fields->infoBtn = Mod::get()->getSettingValue<bool>("disable-info");
		m_fields->linksMenu = !Mod::get()->getSettingValue<bool>("toggle-links");

		m_fields->reDashSupport = Loader::get()->isModLoaded("ninxout.redash");
		
		if (m_fields->reDashSupport) {
			m_fields->profBtnRepos = false;
		} // To prevent whatever happens with these 2 combined

		bool enable = Mod::get()->getSettingValue<bool>("enable-mod");
		const auto winSize = m_fields->winSize;
		const auto speed = m_fields->speed;
		const auto& slideType = m_fields->slideType;
		const auto btnRepos = m_fields->btnRepos;
		const auto moreGamesBtn = m_fields->moreGamesBtn;
		const auto profBtnRepos = m_fields->profBtnRepos;
		const auto infoBtn = m_fields->infoBtn;
		const auto linksMenu = m_fields->linksMenu;
		const auto reDashSupport = m_fields->reDashSupport;
		float startPos = 0.f;
		float rightX = 0.f;
		float rightY = 0.f;
		bool sideLayoutActive = false;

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
		float profileY = mmpScaleY(winSize, 45.f);
		auto profileMenu = getChildByID("profile-menu");
		auto userName = getChildByID("player-username");
		
		// If the mod isnt enabled & linksMenu isnt on, do this
		if (!linksMenu && !enable) {
			if (profileMenu) profileMenu->setPositionY(profileY);
			if (userName) userName->setPositionY(mmpScaleY(winSize, 85.f));
		}

		auto links = getChildByID("social-media-menu");

		auto moreGames = getChildByID("more-games-menu");
		if (moreGames && enable) {
			startPos = moreGames->getPositionX();
			if (!moreGamesBtn) {
				moreGames->setVisible(false);
				moreGames->setPosition({
					-moreGames->getScaledContentSize().width,
					winSize.height + moreGames->getScaledContentSize().height
				});
			}
		}

		setVanillaSocialVisibility(links, !enable || linksMenu);


		auto rightMenu = typeinfo_cast<CCMenu*>(getChildByID("right-side-menu"));
		if (rightMenu) {
			rightX = rightMenu->getPositionX();
			rightY = rightMenu->getPositionY() + mmpScaleY(winSize, 20.f);
			m_fields->rightPositionInitialized = true;
		} else {
			rightX = 0.f;
			rightY = 0.f;
		}
		m_fields->startPos = startPos;
		m_fields->rightX = rightX;
		m_fields->rightY = rightY;

		if (enable) {
			auto bottomMenu = typeinfo_cast<CCMenu*>(getChildByID("bottom-menu"));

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
						hideBtn->setScale(0.8f);
						hideBtn->setOpacity(210);
						hideBtn->setCascadeOpacityEnabled(true);
						hideMenu->addChild(hideBtn);
						hideBtn->setPosition({22.f, 22.f});
					}
				}
			}

			AnimateTitle::animate(this, winSize, speed, slideType, false);
			AnimateCenter::animate(this, winSize, speed, slideType, reDashSupport);

			AnimateLinks::animate(this, winSize, speed, slideType, linksMenu, reDashSupport, btnRepos, false);

			auto sideAnimation = AnimateSide::animate(this, winSize, speed, slideType, btnRepos, reDashSupport, false);
			sideLayoutActive = sideAnimation != nullptr;
			m_fields->sideLayoutActive = sideLayoutActive;
			if (!sideLayoutActive) {
				AnimateBottom::animate(this, bottomMenu, winSize, speed, slideType, reDashSupport, false);
			}
			auto leftSideMenu = getChildByID("side-menu");

			log::info(
				"MMP PageMenu layout: active={}, ReDash={}, bottom-menu-children={}, side-menu-children={}",
				sideLayoutActive,
				reDashSupport,
				bottomMenu ? bottomMenu->getChildrenCount() : 0,
				leftSideMenu ? leftSideMenu->getChildrenCount() : 0
			);

			AnimateProfile::animate(this, winSize, speed, slideType, reDashSupport, linksMenu, profBtnRepos, btnRepos, false);

			AnimateRight::animate(this, winSize, speed, slideType, false, rightX, rightY);
			AnimateGames::animate(this, winSize, speed, slideType, reDashSupport, moreGamesBtn, false, startPos);



			if (!infoBtn) {
				auto modInfoBtn = CCMenuItemSpriteExtra::create(
					CCSprite::createWithSpriteFrameName("GJ_plainBtn_001.png"),
					this,
					menu_selector(AnimMenuLayer::modInfoBtnClicked)
				);

				if (modInfoBtn) {
					modInfoBtn->setID("main-menu-plus-info-button"_spr);
					if ((btnRepos || !sideLayoutActive) && !reDashSupport && bottomMenu) {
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
				if ((btnRepos || !sideLayoutActive) && !reDashSupport && bottomMenu) {
					bottomMenu->addChild(modSettingsBtn);
				} else if (leftSideMenu) {
					leftSideMenu->addChild(modSettingsBtn);
				} else if (bottomMenu) {
					bottomMenu->addChild(modSettingsBtn);
				}
			}

			if (sideLayoutActive) {
				AnimateSide::doMisc(this, reDashSupport);
				if (auto settingsButton = leftSideMenu->getChildByID("settings-button")) {
					if (auto settingsHint = getChildByID("settings-gamepad-icon")) {
						settingsHint->setPosition(
							this->convertToNodeSpace(leftSideMenu->convertToWorldSpace(settingsButton->getPosition()))
						);
					}
				}
			}
			if (leftSideMenu && reDashSupport) leftSideMenu->updateLayout();
			if (bottomMenu && !sideLayoutActive) bottomMenu->updateLayout();
			}

			geode::log::info("OMM: {}", reDashSupport);
			m_fields->layoutApplied = true;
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
		const auto winSize = m_fields->winSize;
		const auto speed = m_fields->speed;
		const auto& slideType = m_fields->slideType;
		const auto reDashSupport = m_fields->reDashSupport;
		const auto btnRepos = m_fields->btnRepos;
		const auto profBtnRepos = m_fields->profBtnRepos;
		const auto linksMenu = m_fields->linksMenu;
		const auto sideLayoutActive = m_fields->sideLayoutActive;
		const auto moreGamesBtn = m_fields->moreGamesBtn;
		const auto rightX = m_fields->rightX;
		const auto rightY = m_fields->rightY;
		const auto startPos = m_fields->startPos;
		const bool menusAreHidden = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
		if (menusAreHidden) {
			AnimateTitle::hide(this, winSize, speed, slideType);
			AnimateGames::hide(this, winSize, speed, slideType, reDashSupport, moreGamesBtn);
			AnimateCenter::hide(this, winSize, speed, slideType, reDashSupport);
			if (sideLayoutActive) {
				AnimateSide::hide(this, winSize, speed, slideType, btnRepos, reDashSupport);
			} else {
				AnimateBottom::hide(
					this,
					getChildByID("bottom-menu"),
					winSize,
					speed,
					slideType
				);
			}
			AnimateProfile::hide(this, winSize, speed, slideType, reDashSupport, linksMenu, profBtnRepos, btnRepos);
			AnimateLinks::hide(this, winSize, speed, slideType, linksMenu, btnRepos);
			AnimateRight::hide(this, winSize, speed, slideType);
			setExtraMenuVisibility(this, false);
		} else {
			setExtraMenuVisibility(this, true);
			AnimateTitle::animate(this, winSize, speed, slideType, true);
			AnimateGames::animate(this, winSize, speed, slideType, reDashSupport, moreGamesBtn, true, startPos);
			AnimateCenter::animate(this, winSize, speed, slideType, reDashSupport);
			if (sideLayoutActive) {
				AnimateSide::animate(this, winSize, speed, slideType, btnRepos, reDashSupport, true);
			} else {
				AnimateBottom::animate(
					this,
					getChildByID("bottom-menu"),
					winSize,
					speed,
					slideType,
					reDashSupport,
					true
				);
			}
			AnimateProfile::animate(this, winSize, speed, slideType, reDashSupport, linksMenu, profBtnRepos, btnRepos, true);
			AnimateLinks::animate(this, winSize, speed, slideType, linksMenu, reDashSupport, btnRepos, true);
			AnimateRight::animate(this, winSize, speed, slideType, true, rightX, rightY);
		}
	}

};

static AnimMenuLayer* findAnimMenuLayer(CCNode* node) {
	if (!node) return nullptr;
	if (auto menu = typeinfo_cast<MenuLayer*>(node)) {
		return static_cast<AnimMenuLayer*>(menu);
	}
	if (auto children = node->getChildren()) {
		for (auto child : CCArrayExt<CCNode*>(children)) {
			if (auto menu = findAnimMenuLayer(child)) return menu;
		}
	}
	return nullptr;
}

$on_game(Loaded) {
	queueInMainThread([] {
		auto scene = CCDirector::sharedDirector()->getRunningScene();
		auto menu = findAnimMenuLayer(scene);
		if (!menu) {
			log::warn("MMP Loaded event could not find MenuLayer");
			return;
		}

		log::info("MMP Loaded event applying MenuLayer layout");
		menu->applyDeferredLayout(0.f);
		menu->scheduleOnce(schedule_selector(AnimMenuLayer::applyDeferredLayout), 0.05f);
		menu->scheduleOnce(schedule_selector(AnimMenuLayer::applyDeferredLayout), 0.25f);
		menu->scheduleOnce(schedule_selector(AnimMenuLayer::applyDeferredLayout), 0.50f);
		menu->scheduleOnce(schedule_selector(AnimMenuLayer::applyDeferredLayout), 1.00f);
		menu->scheduleOnce(schedule_selector(AnimMenuLayer::applyDeferredLayout), 2.00f);
	});
}

$execute {
	NodeEvent().listen([](CCNode* node, NodeEventType event) {
		if (event != NodeEventType::OnEnter) return;

		auto menuLayer = typeinfo_cast<MenuLayer*>(node);
		if (!menuLayer) return;

		auto menu = static_cast<AnimMenuLayer*>(menuLayer);
		menu->resetLayoutForEntry();
		log::info("MMP detected MenuLayer entering a scene");
		menu->scheduleOnce(schedule_selector(AnimMenuLayer::applyDeferredLayout), 0.05f);
		menu->scheduleOnce(schedule_selector(AnimMenuLayer::applyDeferredLayout), 0.25f);
	}).leak();
}