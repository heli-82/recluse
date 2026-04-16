#ifndef BACKEND_H
#define BACKEND_H

#include <QDir>
#include <QObject>
#include <QQuickItem>
#include <QRegularExpression>
#include <QSharedDataPointer>

class Backend : public QObject {
  Q_OBJECT

  Q_PROPERTY(QString from READ from WRITE setFrom NOTIFY fromChanged FINAL)
  Q_PROPERTY(QString to READ to WRITE setTo NOTIFY toChanged FINAL)

  Q_PROPERTY(
      QString folder READ folder WRITE setFolder NOTIFY folderChanged FINAL)
  Q_PROPERTY(QString file READ file NOTIFY fileChanged FINAL)
  Q_PROPERTY(QString error READ error NOTIFY errorChanged FINAL)
  Q_PROPERTY(QString example READ example NOTIFY exampleChanged FINAL)

private:
  QString m_from = "";
  QString m_to = "";
  QString m_folder = "";
  QString m_file = "";
  QString m_error = "";
  QString m_example = "";

  QDir dir;
  QRegularExpression regex;
  QFileInfoList entries;

public:
  Backend(QObject *parent = nullptr);
  QString from() const;
  QString to() const;
  QString folder() const;
  QString file() const;
  QString error() const;
  QString example() const;

  void setFrom(QString value);
  void setTo(QString value);
  void setFolder(QString value);

  Q_INVOKABLE void reset();
  Q_INVOKABLE void rename();
  Q_INVOKABLE void requestPermissions();
  Q_INVOKABLE bool hasStoragePermission();
signals:
  void fromChanged();
  void toChanged();
  void folderChanged();
  void fileChanged();
  void errorChanged();
  void exampleChanged();
};

#endif // BACKEND_H
