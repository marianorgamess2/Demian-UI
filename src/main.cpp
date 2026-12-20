#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

// First visual pass: a translucent violet title plate on the main menu.
// The original menu remains intact; this avoids breaking navigation or buttons.
class $modify(DemianMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        constexpr float panelWidth = 250.f;
        constexpr float panelHeight = 54.f;

        auto panel = CCLayerColor::create(
            { 22, 14, 43, 225 },
            panelWidth,
            panelHeight
        );
        if (!panel) {
            return true;
        }

        panel->setPosition({
            (winSize.width - panelWidth) / 2.f,
            winSize.height - panelHeight - 22.f
        });
        panel->setZOrder(1000);
        this->addChild(panel);

        auto title = CCLabelBMFont::create("DEMIAN GDPS", "bigFont.fnt");
        if (title) {
            title->setPosition({ panelWidth / 2.f, panelHeight / 2.f + 3.f });
            title->setScale(0.62f);
            title->setColor({ 226, 207, 255 });
            panel->addChild(title);
        }

        auto subtitle = CCLabelBMFont::create("GLASS EDITION", "bigFont.fnt");
        if (subtitle) {
            subtitle->setPosition({ panelWidth / 2.f, 10.f });
            subtitle->setScale(0.22f);
            subtitle->setColor({ 183, 161, 215 });
            panel->addChild(subtitle);
        }

        log::info("Demian UI main-menu branding initialized.");
        return true;
    }
};

$on_mod(Loaded) {
    log::info("Demian UI loaded.");
}
