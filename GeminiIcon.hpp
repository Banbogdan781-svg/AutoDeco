#pragma once

#include <Geode/Geode.hpp>
#include <cmath>

using namespace geode::prelude;

namespace autobuild {

// Draws a small 4-point Gemini-style sparkle star using Cocos2d vector primitives
inline CCNode* createGeminiSparkleIcon(float radius = 11.f) {
    auto* container = CCNode::create();
    container->setContentSize({ radius * 2.4f, radius * 2.4f });
    container->setAnchorPoint({ 0.5f, 0.5f });

    auto* draw = CCDrawNode::create();
    draw->setPosition({ container->getContentSize().width * 0.5f, container->getContentSize().height * 0.5f });

    const int segments = 32;
    const float outerR = radius;
    const float innerR = radius * 0.24f;

    // Outer 4-point curved star (Gemini-inspired silhouette)
    CCPoint outerPts[segments];
    for (int i = 0; i < segments; i++) {
        float t = (static_cast<float>(i) / segments) * static_cast<float>(M_PI) * 2.f;
        // Pinch between the 4 cardinal points so it looks like a 4-point sparkle
        float pinch = std::pow(std::abs(std::cos(t * 2.f)), 1.6f);
        float r = innerR + (outerR - innerR) * pinch;
        outerPts[i] = { std::cos(t) * r, std::sin(t) * r };
    }

    ccColor4F cyanGlow   = { 0.10f, 0.85f, 1.00f, 0.95f };
    ccColor4F violetEdge = { 0.58f, 0.35f, 1.00f, 1.00f };
    draw->drawPolygon(outerPts, segments, cyanGlow, 1.2f, violetEdge);

    // Inner bright core sparkle
    const int innerSegs = 16;
    CCPoint innerPts[innerSegs];
    for (int i = 0; i < innerSegs; i++) {
        float t = (static_cast<float>(i) / innerSegs) * static_cast<float>(M_PI) * 2.f;
        float pinch = std::pow(std::abs(std::cos(t * 2.f)), 1.8f);
        float r = (innerR * 0.4f) + (outerR * 0.48f) * pinch;
        innerPts[i] = { std::cos(t) * r, std::sin(t) * r };
    }
    draw->drawPolygon(innerPts, innerSegs, { 0.82f, 0.96f, 1.00f, 1.00f }, 0.f, { 0, 0, 0, 0 });

    container->addChild(draw);
    return container;
}

} // namespace autobuild