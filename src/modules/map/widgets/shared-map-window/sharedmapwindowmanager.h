#ifndef DM_ASSIST_SHAREDMAPWINDOWMANAGER_H
#define DM_ASSIST_SHAREDMAPWINDOWMANAGER_H

#include <QList>
#include <QObject>
#include <QPointer>
#include "sharedmapwindow.h"

enum class SharedMapWindowMode {
    SingleWindow = 0,
    MultipleWindows = 1
};

class SharedMapWindowManager : public QObject {
    Q_OBJECT
public:
    explicit SharedMapWindowManager(QObject* parent = nullptr);
    ~SharedMapWindowManager() override;

    // Changing the mode closes existing windows; other settings apply in place.
    void setMode(SharedMapWindowMode mode);
    void setFollowActiveMap(bool enabled);
    void setPlayerFogOpacity(qreal opacity);
    void open(MapScene* scene);
    void setActiveScene(MapScene* scene);
    void closeForScene(MapScene* scene);
    void closeAll();

private:
    SharedMapWindow* createWindow(MapScene* scene);

    SharedMapWindowMode m_mode = SharedMapWindowMode::SingleWindow;
    bool m_followActiveMap = false;
    qreal m_playerFogOpacity = 1.0;
    QPointer<SharedMapWindow> m_singleWindow;
    QList<QPointer<SharedMapWindow>> m_windows;
};

#endif // DM_ASSIST_SHAREDMAPWINDOWMANAGER_H
