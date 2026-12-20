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
        const float panelWidth = std::max(250.f, std::min(520.f, winSize.width - 32.f));
        constexpr float panelHeight = 72.f;
        const float left = (winSize.width - panelWidth) / 2.f;
        const float bottom = winSize.height - panelHeight - 18.f;

        // Header glass: neutral charcoal, matching the monochrome reference.
        auto shadow = CCLayerColor::create({ 0, 0, 0, 95 }, panelWidth, panelHeight);
        if (shadow) {
            shadow->setPosition({ left + 2.f, bottom - 3.f });
            shadow->setZOrder(998);
            this->addChild(shadow);
        }

        auto glass = CCLayerColor::create({ 18, 19, 22, 192 }, panelWidth, panelHeight);
        if (!glass) return true;
        glass->setPosition({ left, bottom });
        glass->setZOrder(999);
        this->addChild(glass);

        auto inner = CCLayerColor::create({ 255, 255, 255, 8 }, panelWidth - 4.f, panelHeight - 4.f);
        if (inner) {
            inner->setPosition({ 2.f, 2.f });
            glass->addChild(inner);
        }
        auto topRim = CCLayerColor::create({ 255, 255, 255, 175 }, panelWidth - 2.f, 1.f);
        if (topRim) {
            topRim->setPosition({ 1.f, panelHeight - 1.f });
            glass->addChild(topRim);
        }
        auto bottomRim = CCLayerColor::create({ 255, 255, 255, 38 }, panelWidth - 2.f, 1.f);
        if (bottomRim) {
            bottomRim->setPosition({ 1.f, 1.f });
            glass->addChild(bottomRim);
        }

        auto title = CCLabelBMFont::create("DEMIAN GDPS", "bigFont.fnt");
        if (title) {
            title->setPosition({ panelWidth / 2.f, 45.f });
            title->setScale(std::min(0.72f, (panelWidth - 36.f) / 190.f));
            title->setColor({ 248, 248, 250 });
            glass->addChild(title);
        }
        auto subtitle = CCLabelBMFont::create("L I Q U I D   G L A S S", "bigFont.fnt");
        if (subtitle) {
            subtitle->setPosition({ panelWidth / 2.f, 19.f });
            subtitle->setScale(0.20f);
            subtitle->setColor({ 190, 192, 198 });
            glass->addChild(subtitle);
        }

        // A floating glass dock behind the existing bottom menu. Its width is
        // derived from the number of menu items, so adding shortcuts expands it.
        unsigned int dockItems = 6;
        if (auto children = this->getChildren()) {
            for (unsigned int i = 0; i < children->count(); ++i) {
                auto menu = typeinfo_cast<CCMenu*>(children->objectAtIndex(i));
                if (!menu || menu->getPositionY() > winSize.height * 0.35f) continue;
                auto menuChildren = menu->getChildren();
                if (menuChildren && menuChildren->count() >= 3) {
                    dockItems = std::max(dockItems, menuChildren->count());
                }
            }
        }

        const float dockWidth = std::min(winSize.width - 28.f,
            std::max(250.f, static_cast<float>(dockItems) * 58.f
                + static_cast<float>(dockItems - 1) * 10.f + 34.f));
        constexpr float dockHeight = 66.f;
        const float dockX = (winSize.width - dockWidth) / 2.f;
        const float dockY = 25.f;

        auto dockShadow = CCLayerColor::create({ 0, 0, 0, 105 }, dockWidth, dockHeight);
        if (dockShadow) {
            dockShadow->setPosition({ dockX + 1.f, dockY - 3.f });
            dockShadow->setZOrder(-2);
            this->addChild(dockShadow);
        }
        auto dock = CCLayerColor::create({ 29, 30, 34, 178 }, dockWidth, dockHeight);
        if (dock) {
            dock->setPosition({ dockX, dockY });
            dock->setZOrder(-1);
            this->addChild(dock);
            auto dockHighlight = CCLayerColor::create({ 255, 255, 255, 42 }, dockWidth - 2.f, 1.f);
            if (dockHighlight) {
                dockHighlight->setPosition({ 1.f, dockHeight - 1.f });
                dock->addChild(dockHighlight);
            }
            auto dockInset = CCLayerColor::create({ 255, 255, 255, 9 }, dockWidth - 4.f, dockHeight - 4.f);
            if (dockInset) {
                dockInset->setPosition({ 2.f, 2.f });
                dock->addChild(dockInset);
            }

            // Fine side reflections and a lower sheen add glass depth cheaply.
            auto dockLeftEdge = CCLayerColor::create({ 255, 255, 255, 34 }, 1.f, dockHeight - 12.f);
            if (dockLeftEdge) {
                dockLeftEdge->setPosition({ 1.f, 6.f });
                dock->addChild(dockLeftEdge);
            }
            auto dockRightEdge = CCLayerColor::create({ 255, 255, 255, 18 }, 1.f, dockHeight - 12.f);
            if (dockRightEdge) {
                dockRightEdge->setPosition({ dockWidth - 2.f, 6.f });
                dock->addChild(dockRightEdge);
            }
            auto dockLowerSheen = CCLayerColor::create({ 205, 210, 220, 10 }, dockWidth - 22.f, 8.f);
            if (dockLowerSheen) {
                dockLowerSheen->setPosition({ 11.f, 5.f });
                dock->addChild(dockLowerSheen);
            }
        }

        return true;
    }
};

$on_mod(Loaded) {
    log::info("Demian UI loaded (lightweight Liquid Glass menu).");
}
