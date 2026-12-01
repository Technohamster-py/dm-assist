#include "sharedmapwindow.h"
#include <QCloseEvent>
#include <QShowEvent>
#include <QVBoxLayout>

SharedMapWindow::SharedMapWindow(MapScene* originalScene, QWidget* parent)
    : QWidget(parent, Qt::Window) {
    view = new SharedMapView(nullptr, this);
    view->setDragMode(QGraphicsView::NoDrag);
    view->setInteractive(false);
    view->setTransformationAnchor(QGraphicsView::AnchorViewCenter);
    view->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(view);
    setAttribute(Qt::WA_DeleteOnClose);
    changeMap(originalScene);
}

void SharedMapWindow::fitMap() {
    if (auto* scene = view->mapScene())
        view->fitInView(scene->mapRect(), Qt::KeepAspectRatio);
}

void SharedMapWindow::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    fitMap();
}

void SharedMapWindow::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);
    fitMap();
}

void SharedMapWindow::closeEvent(QCloseEvent* event) {
    QWidget::closeEvent(event);
    if (event->isAccepted()) emit closing();
}

void SharedMapWindow::changeMap(MapScene* newScene) {
    disconnect(m_sceneDestroyedConnection);
    disconnect(m_fogUpdatedConnection);
    view->updateMap(newScene);
    if (!newScene) return;

    m_sceneDestroyedConnection = connect(newScene, &QObject::destroyed, this, [this]() {
        view->updateMap(nullptr);
        close();
    });
    m_fogUpdatedConnection = connect(newScene, &MapScene::fogUpdated, view, [this]() {
        view->viewport()->update();
    });
    fitMap();
}
