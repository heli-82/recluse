#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "backend.h"

#ifndef Q_OS_ANDROID
#include <QApplication>
#endif

#ifdef Q_OS_ANDROID
#include <QGuiApplication>
#include <QJniEnvironment>
#include <QJniObject>
#include <QQuickStyle>

void requestAndroidPermissions() {
    QJniObject activity = QJniObject::callStaticObjectMethod("org/qtproject/qt/android/QtNative",
                                                             "activity",
                                                             "()Landroid/app/Activity;");

    QJniEnvironment env;
    jclass stringClass = env->FindClass("java/lang/String");
    jobjectArray permissions = env->NewObjectArray(2, stringClass, nullptr);

    QJniObject perm1 = QJniObject::fromString("android.permission.READ_EXTERNAL_STORAGE");
    QJniObject perm2 = QJniObject::fromString("android.permission.MANAGE_EXTERNAL_STORAGE");

    env->SetObjectArrayElement(permissions, 0, perm1.object());
    env->SetObjectArrayElement(permissions, 1, perm2.object());

    activity.callMethod<void>("requestPermissions", "([Ljava/lang/String;I)V", permissions, 1);
}
#endif

int main(int argc, char *argv[]) {
#ifndef Q_OS_ANDROID
    QApplication app(argc, argv);
#endif

#ifdef Q_OS_ANDROID
    QGuiApplication app(argc, argv);
    requestAndroidPermissions();
    QQuickStyle::setStyle("Material");
#endif

    QQmlApplicationEngine engine;

    auto backend = new Backend(&engine);

    engine.rootContext()->setContextProperty("backend", backend);

    engine.loadFromModule("recluse", "Main");

    return app.exec();
}
