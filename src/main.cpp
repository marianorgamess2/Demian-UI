#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <algorithm>

using namespace geode::prelude;

// Lightweight Liquid Glass treatment. All decoration is static: no blur pass,
// shader, scheduled callback, or per-frame animation is added.
class $modify(DemianMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        const auto winSize = CCDirector::sharedDirector()->getWinSize();
        const float panelWidth = std::max(190.f, std::min(300.f, winSize.width - 32.f));
        constexpr float panelHeight = 64.f;
        const float left = (winSize.width - panelWidth) / 2.f;
        const float bottom = winSize.height - panelHeight - 18.f;

        // Soft, static shadow; a single flat layer keeps the GPU cost tiny.
        auto shadow = CCLayerColor::create({ 3, 2, 12, 58 }, panelWidth, panelHeight);
        if (shadow) {
            shadow->setPosition({ left + 1.f, bottom - 2.f });
            shadow->setZOrder(998);
            this->addChild(shadow);
        }

        // Deep tinted glass body with a restrained alpha level.
        auto glass = CCLayerColor::create({ 35, 25, 59, 174 }, panelWidth, panelHeight);
        if (!glass) {
            return true;
        }
        glass->setPosition({ left, bottom });
        glass->setZOrder(999);
        this->addChild(glass);

        // Inner cool tint and bottom rim add depth without expensive blur.
        auto innerTint = CCLayerColor::create({ 111, 82, 157, 28 }, panelWidth - 4.f, panelHeight - 4.f);
        if (innerTint) {
            innerTint->setPosition({ 2.f, 2.f });
            glass->addChild(innerTint);
        }

        // Thin specular highlight along the top edge.
        auto topRim = CCLayerColor::create({ 244, 232, 255, 170 }, panelWidth - 2.f, 1.1f);
        if (topRim) {
            topRim->setPosition({ 1.f, panelHeight - 1.1f });
            glass->addChild(topRim);
        }
        auto topGlow = CCLayerColor::create({ 210, 190, 255, 42 }, panelWidth - 10.f, 2.f);
        if (topGlow) {
            topGlow->setPosition({ 5.f, panelHeight - 4.f });
            glass->addChild(topGlow);
        }

        // Narrow side reflections suggest curved glass edges.
        auto leftRim = CCLayerColor::create({ 232, 213, 255, 90 }, 1.f, panelHeight - 8.f);
        if (leftRim) {
            leftRim->setPosition({ 1.f, 4.f });
            glass->addChild(leftRim);
        }
        auto rightRim = CCLayerColor::create({ 160, 132, 205, 65 }, 1.f, panelHeight - 8.f);
        if (rightRim) {
            rightRim->setPosition({ panelWidth - 2.f, 4.f });
            glass->addChild(rightRim);
        }

        // A small violet accent anchors the branding.
        auto accent = CCLayerColor::create({ 196, 160, 255, 210 }, 2.f, panelHeight - 22.f);
        if (accent) {
            accent->setPosition({ 9.f, 11.f });
            glass->addChild(accent);
        }

        auto title = CCLabelBMFont::create("DEMIAN GDPS", "bigFont.fnt");
        if (title) {
            title->setPosition({ panelWidth / 2.f, 41.f });
            title->setScale(std::min(0.62f, (panelWidth - 28.f) / 190.f));
            title->setColor({ 247, 239, 255 });
            glass->addChild(title);
        }

        auto subtitle = CCLabelBMFont::create("LIQUID GLASS", "bigFont.fnt");
        if (subtitle) {
            subtitle->setPosition({ panelWidth / 2.f, 18.f });
            subtitle->setScale(0.23f);
            subtitle->setColor({ 207, 190, 231 });
            glass->addChild(subtitle);
        }

        return true;
    }
};

$on_mod(Loaded) {
    log::info("Demian UI loaded (lightweight Liquid Glass menu).");
}
