#ifndef FRMMAIN_H
#define FRMMAIN_H

#include <QtWidgets/QMainWindow>
#include <QtWidgets/QSystemTrayIcon>
#include <QtCore/QEvent>
#include <QtGui/QShowEvent>
#include <QtGui/QMovie>
#include <QtCore/QMargins>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtCore/QPoint>

namespace Ui {
class FrmMain;
}

class WidgetFactory;
class QGridLayout;
class QMouseEvent;
class QResizeEvent;

class FrmMain : public QMainWindow
{
    Q_OBJECT

    enum UpDateState {Init, UpToDate, UpdateError, NewVersion};

private:
    bool isReconnect;
    int tapCount;
    bool installingTap;


public:
    static FrmMain *instance ();
    static bool instanceCheck();
    ~FrmMain();

    void taskBarMove();
    WidgetFactory *mainWidget ();
    //
    QString version;

    void checkForNewConfigAndRefreshUI ();

    bool startDaemon();
    bool initDaemon();
    void connectToService();

    void showTrayIcon();
    void setMenuToShowWindow ();

    void sendClose();

    void setIcon();
    void checkIfSendToTrayIsNeeded();

    void SetReconnect(bool bReconnect) {
        this->isReconnect = bReconnect;
    }

    void showDiffieHellmanWarning();

protected:
    void showEvent(QShowEvent *event);
    void hideEvent(QHideEvent *event);
    void resizeEvent(QResizeEvent *event);
    void paintEvent(QPaintEvent*);
    bool nativeEvent(const QByteArray &eventType, void *message, long *result);
    bool eventFilter(QObject *object, QEvent *event);
public slots:
    void setDisconnected (int id);
    void setError (int id, QString message);
    void userInputIsNeeded (int id, int type);
    void receivedIP (int id, QString ip);
    void receivedReconnect (int id);
    void receivedTapControl(int type);
    void receivedTapCount(int count);
    void receivedRemoveTap (QString state);
    void saveUserData (int id, int type, QString value, bool save);
    void receivedStatus (int id, bool isConnected, bool isConnecting, int lastAction, QString ip);
    void refreshUI();
    void dummyReceived(quint32);
    void closeApplication ();
private slots:
    void on_cmdCloseWindow_clicked();
    void on_cmdSettingMenu_clicked();

    void trayActivated(QSystemTrayIcon::ActivationReason reason);

    void updateAvailable(QString version);

    void on_cmdUpdateState_clicked();

    void showHideTrayMenu();

    void showWizard();

    void screensChanged();
    void checkWindowOnScreens();

private:
    static FrmMain* mInst;
    explicit FrmMain();
    Ui::FrmMain *ui;

    QImage *qArrowBottom;
    QImage *qArrowTop;
    QImage *qArrowLeft;
    QImage *qArrowRight;

    QImage *qCurrentArrow;

    QSystemTrayIcon *trayIcon;
    WidgetFactory *widgetFactory;

    QTimer *updateUITimer;

    bool m_bTaskBarAutoHide;
    void checkTaskBarAutoHideProperty ();
    QString updateVersion;

    // Window geometry handling (resize, move, persistence)
    QGridLayout *centralLayout;
    QSize defaultFrameSize;
    QRect customGeometry;
    bool hasCustomGeometry;
    bool usingCustomGeometry;
    bool geometryChanged;

    // Move/resize with the mouse (hit test code of the grabbed area)
    int geometryDragZone;
    bool geometryDragActive;
    QPoint geometryDragStartPos;
    QRect geometryDragStartGeometry;
    int geometryCursorZone;

    void setFrameMargins (const QMargins &margins);
    QRect frameRectInWindow () const;
    QSize clampedFrameSize (const QSize &size, const QSize &available) const;
    QSize trayFrameSize (const QRect &available) const;
    QRect validatedGeometry (const QRect &geometry) const;
    bool applyCustomGeometry ();
    void finishShow (QShowEvent *event);
    void userChangedGeometry (const QRect &windowRect);
    void loadWindowGeometry ();
    void saveWindowGeometry ();
    int hitTest (int x, int y) const;
    bool handleGeometryMouseEvent (QMouseEvent *event);
    QRect draggedGeometry (const QPoint &globalPos) const;
    void updateGeometryCursor (int zone);
};

#endif // FRMMAIN_H
