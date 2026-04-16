#include "backend.h"

Backend::Backend(QObject *parent) : QObject(parent) {}

QString Backend::from() const { return m_from; }
QString Backend::to() const { return m_to; }
QString Backend::file() const { return m_file; }
QString Backend::error() const { return m_error; }
QString Backend::example() const { return m_example; }

void Backend::setFrom(QString value) {
    m_from = value;
    emit fromChanged();
    regex = QRegularExpression(m_from);
    if (!regex.isValid()) {
        m_error = regex.errorString();
        m_example = m_file;
        emit exampleChanged();
        emit errorChanged();
    } else {
        QString copy = m_file;
        m_example = copy.replace(regex, m_to);
        m_error = "";
        emit errorChanged();
        emit exampleChanged();
    }
}

void Backend::setTo(QString value) {
    m_to = value;
    emit toChanged();
    if (regex.isValid()) {
        QString copy = m_file;
        m_example = copy.replace(regex, m_to);

        emit exampleChanged();
    }
}

void Backend::reset() {
    m_file = "";
    m_folder = "";
    m_from = "";
    m_to = "";
    m_error = "";
    m_example = "";

    dir = QDir();
    regex = QRegularExpression();
    entries = QFileInfoList();

    emit fileChanged();
    emit folderChanged();
    emit fromChanged();
    emit toChanged();
    emit errorChanged();
    emit exampleChanged();
}

QString Backend::folder() const { return m_folder; }
void Backend::setFolder(QString value) {
    if (value.startsWith("file://")) {
        value = QUrl(value).toLocalFile();
    } else if (value.startsWith("content://")) {
        // Сначала декодируем %3A и %2F
        QString decoded = QUrl::fromPercentEncoding(value.toUtf8());
        // decoded: "content://.../tree/primary:DCIM/Camera"
        int idx = decoded.indexOf("primary:");
        if (idx != -1) {
            value = "/storage/emulated/0/" + decoded.mid(idx + 8);
        }
    }

    // Декодируем ещё раз на случай двойного кодирования
    value = QUrl::fromPercentEncoding(value.toUtf8());

    qDebug() << "Resolved path:" << value; // проверь в логах

    m_folder = value;
    dir = QDir(m_folder);
    if (!dir.exists()) {
        m_error = "Dir doesnt exists";
        emit errorChanged();
        return;
    }
    entries = dir.entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot);
    if (entries.isEmpty()) {
        m_error = "Empty folder or access denied";
        emit errorChanged();
        return;
    }
    m_file = entries.first().fileName();

    if (regex.isValid()) {
        m_example = m_file.replace(regex, m_to);
        emit exampleChanged();
    }

    emit folderChanged();
    emit fileChanged();
}

void Backend::rename() {
    if (!regex.isValid()) {
        return;
    }
    for (const QFileInfo &info : std::as_const(entries)) {
        QString oldName = info.fileName();
        QString newName = oldName;
        newName.replace(regex, m_to);

        if (newName != oldName) {
            bool res = QFile::rename(info.absoluteFilePath(), info.absolutePath() + "/" + newName);
            if (!res) {
                m_error = "Rename error with " + oldName;
                emit errorChanged();
            }
        }
    }
    m_example = "successfully replaced!";
    emit exampleChanged();
    setFolder(m_folder);
}

#ifdef Q_OS_ANDROID
#include <QCoreApplication>
#include <QJniEnvironment>
#include <QJniObject>
#endif

void Backend::requestPermissions() {
#ifdef Q_OS_ANDROID
    // 1. Стандартные разрешения через Qt API (Qt 6.5+)
    auto checkAndRequest = [](const char *permStr) {
        QJniObject perm = QJniObject::fromString(permStr);
        QJniObject activity
            = QJniObject::callStaticObjectMethod("org/qtproject/qt/android/QtNative",
                                                 "activity",
                                                 "()Landroid/app/Activity;");

        jint result
            = QJniObject::callStaticMethod<jint>("androidx/core/content/ContextCompat",
                                                 "checkSelfPermission",
                                                 "(Landroid/content/Context;Ljava/lang/String;)I",
                                                 activity.object(),
                                                 perm.object());

        if (result != 0) { // PERMISSION_GRANTED = 0
            QJniEnvironment env;
            jclass stringClass = env->FindClass("java/lang/String");
            jobjectArray perms = env->NewObjectArray(1, stringClass, nullptr);
            env->SetObjectArrayElement(perms, 0, perm.object());
            activity.callMethod<void>("requestPermissions", "([Ljava/lang/String;I)V", perms, 42);
        }
    };

    checkAndRequest("android.permission.READ_EXTERNAL_STORAGE");
    checkAndRequest("android.permission.WRITE_EXTERNAL_STORAGE");

    // 2. MANAGE_EXTERNAL_STORAGE — только через системный Intent
    if (!hasStoragePermission()) {
        QJniObject activity
            = QJniObject::callStaticObjectMethod("org/qtproject/qt/android/QtNative",
                                                 "activity",
                                                 "()Landroid/app/Activity;");

        QJniObject packageName = activity.callObjectMethod("getPackageName", "()Ljava/lang/String;");

        QJniObject uri = QJniObject::callStaticObjectMethod(
            "android/net/Uri",
            "parse",
            "(Ljava/lang/String;)Landroid/net/Uri;",
            QJniObject::fromString("package:" + packageName.toString()).object());

        QJniObject intent("android/content/Intent");

        QJniObject action = QJniObject::getStaticObjectField<jstring>(
            "android/provider/Settings", "ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION");

        intent.callObjectMethod("setAction",
                                "(Ljava/lang/String;)Landroid/content/Intent;",
                                action.object());
        intent.callObjectMethod("setData",
                                "(Landroid/net/Uri;)Landroid/content/Intent;",
                                uri.object());

        activity.callMethod<void>("startActivity", "(Landroid/content/Intent;)V", intent.object());
    }
#endif
}

bool Backend::hasStoragePermission() {
#ifdef Q_OS_ANDROID
    return QJniObject::callStaticMethod<jboolean>("android/os/Environment",
                                                  "isExternalStorageManager");
#else
    return true;
#endif
}
