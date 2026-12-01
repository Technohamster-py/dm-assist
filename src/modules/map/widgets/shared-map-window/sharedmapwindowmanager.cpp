#include "sharedmapwindowmanager.h"

SharedMapWindowManager::SharedMapWindowManager(QObject* parent) : QObject(parent) {}

SharedMapWindowManager::~SharedMapWindowManager() {
    closeAll();
}

void SharedMapWindowManager::setMode(SharedMapWindowMode mode) {
    if (m_mode == mode) return;
    closeAll();
    m_mode = mode;
}

void SharedMapWindowManager::setFollowActiveMap(bool enabled) {
    m_followActiveMap = enabled;
}

void SharedMapWindowManager::setPlayerFogOpacity(qreal opacity) {
    m_playerFogOpacity = opacity;
    for (const auto& window : m_windows) {
        if (window) window->setFogOpacity(opacity);
    }
}

SharedMapWindow* SharedMapWindowManager::createWindow(MapScene* scene) {
    auto* window = new SharedMapWindow(scene);
    window->setFogOpacity(m_playerFogOpacity);
    window->resize(800, 600);
    m_windows.append(window);
    connect(window, &SharedMapWindow::closing, this, [this, window]() {
        if (m_singleWindow == window) m_singleWindow.clear();
    });
    connect(window, &QObject::destroyed, this, [this]() {
        m_windows.removeIf([](const auto& item) { return item.isNull(); });
    });
    window->show();
    return window;
}

void SharedMapWindowManager::open(MapScene* scene) {
    if (!scene) return;
    if (m_mode == SharedMapWindowMode::MultipleWindows) {
        createWindow(scene);
    } else if (!m_singleWindow) {
        m_singleWindow = createWindow(scene);
    } else {
        m_singleWindow->changeMap(scene);
        m_singleWindow->raise();
        m_singleWindow->activateWindow();
    }
}

void SharedMapWindowManager::setActiveScene(MapScene* scene) {
    if (m_mode != SharedMapWindowMode::SingleWindow || !m_followActiveMap || !m_singleWindow) return;
    m_singleWindow->changeMap(scene);
    if (scene) {
        m_singleWindow->raise();
        m_singleWindow->activateWindow();
    }
}

void SharedMapWindowManager::closeForScene(MapScene* scene) {
    // Destruction callbacks modify m_windows, so iterate over a copy.
    const auto windows = m_windows;
    for (const auto& window : windows) {
        if (window && window->mapScene() == scene) delete window.data();
    }
}

void SharedMapWindowManager::closeAll() {
    const auto windows = m_windows;
    m_singleWindow.clear();
    m_windows.clear();
    for (const auto& window : windows) delete window.data();
}
