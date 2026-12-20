#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <algorithm>

using namespace geode::prelude;

// Shared visual language, starting with the main menu. The layered translucent
// surfaces imitate glass without relying on platform-specific blur APIs.
class $modify(DemianMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        const auto winSize = CCDirector::sharedDirector()->getWinSize();
        const float panelWidth = std::max(190.f, std::min(300.f, winSize.width - 32.f));
        constexpr float panelHeight = 62.f;
        const float left = (winSize.width - panelWidth) / 2.f;
        const float bottom = winSize.height - panelHeight - 18.f;

        // Soft shadow behind the translucent plate.
        auto shadow = CCLayerColor::create({ 5, 3, 14, 75 }, panelWidth, panelHeight);
        if (shadow) {
            shadow->setPosition({ left + 2.f, bottom - 3.f });
            shadow->setZOrder(998);
            this->addChild(shadow);
        }

        // Violet glass base.
        auto panel = CCLayerColor::create({ 30, 20, 52, 178 }, panelWidth, panelHeight);
        if (!panel) {
            return true;
        }
        panel->setPosition({ left, bottom });
        panel->setZOrder(999);
        this->addChild(panel);

        // Fine luminous edge and top reflection create a glass-like finish.
        auto edge = CCLayerColor::create({ 174, 139, 235, 145 }, panelWidth, 1.2f);
        if (edge) {
            edge->setPosition({ 0.f, panelHeight - 1.2f });
            panel->addChild(edge);
        }
        auto reflection = CCLayerColor::create({ 255, 255, 255, 22 }, panelWidth - 8.f, 1.f);
        if (reflection) {
            reflection->setPosition({ 4.f, panelHeight - 4.f });
            panel->addChild(reflection);
        }
        auto accent = CCLayerColor::create({ 190, 150, 255, 210 }, 2.f, panelHeight - 18.f);
        if (accent) {
            accent->setPosition({ 8.f, 9.f });
            panel->addChild(accent);
        }

        auto title = CCLabelBMFont::create("DEMIAN GDPS", "bigFont.fnt");
        if (title) {
            title->setPosition({ panelWidth / 2.f, 39.f });
            title->setScale(std::min(0.62f, (panelWidth - 28.f) / 190.f));
            title->setColor({ 239, 226, 255 });
            panel->addChild(title);
        }

        auto subtitle = CCLabelBMFont::create("GLASS EDITION", "bigFont.fnt");
        if (subtitle) {
            subtitle->setPosition({ panelWidth / 2.f, 17.f });
            subtitle->setScale(0.23f);
            subtitle->setColor({ 198, 178, 225 });
            panel->addChild(subtitle);
        }

        log::info("Demian UI glass main-menu plate initialized.");
        return true;
    }
};

$on_mod(Loaded) {
    log::info("Demian UI loaded.");
}
