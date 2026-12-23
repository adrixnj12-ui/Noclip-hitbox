#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(NHPlayLayer, PlayLayer) {
    struct Fields {
        float showTime = 0.f;
        bool touched = false;
    };

    void resetLevel() {
        m_fields->showTime = 0.f;
        m_fields->touched = false;
        PlayLayer::resetLevel();
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (object == m_anticheatSpike) {
            PlayLayer::destroyPlayer(player, object);
            return;
        }
        // Noclip: no llamar al original evita la muerte
        m_fields->showTime = 0.1f;
        m_fields->touched = true;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (!m_debugDrawNode) return;

        bool show = m_fields->showTime > 0.f;
        m_isDebugDrawEnabled = show;
        m_debugDrawNode->setVisible(show);
        if (show) {
            this->updateDebugDraw();
            m_fields->showTime -= dt;
        } else {
            m_debugDrawNode->clear();
        }
    }

    void levelComplete() {
        // Modo seguro: si hubo toques, no guardar el progreso
        bool testMode = m_isTestMode;
        if (m_fields->touched) m_isTestMode = true;
        PlayLayer::levelComplete();
        m_isTestMode = testMode;
    }
};
