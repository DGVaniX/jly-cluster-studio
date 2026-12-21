#pragma once
#include <QtCore>
#include <functional>
#include "connection.h"
// The firmware side of the app: which firmware is loaded, and what a firmware file contains. Knows nothing about the emulator.
namespace fw {
inline QString root(){ return QDir::cleanPath(QCoreApplication::applicationDirPath()+"/.."); }
// The Python that comes with the app, wherever this system's virtual environment puts it.
inline QString python(){ for(auto p:{"/python/python.exe","/tools/venv/Scripts/python.exe","/tools/venv/bin/python3"}) if(QFile::exists(root()+p)) return root()+p; return QString(); }
inline QString readText(const QString&p){ QFile f(p); return f.open(QIODevice::ReadOnly)?QString::fromUtf8(f.readAll()).trimmed():QString(); }
// Checks a firmware folder before the emulator maps it into memory. Returns a message for the user, or nothing if it is fine.
inline QString checkData(const QString&dir){
  if(!QFile::exists(dir+"/layouts.bin")||!QFile::exists(dir+"/images.rcc")) return "Files are missing from this firmware. Import it again.";
  QFile r(dir+"/images.rcc"); if(!r.open(QIODevice::ReadOnly)||r.read(4)!="qres") return "The pictures of this firmware are damaged. Import it again.";
  const QString bad="The screens of this firmware are damaged. Import it again.";
  QFile f(dir+"/layouts.bin"); if(!f.open(QIODevice::ReadOnly)) return "The screens of this firmware could not be read.";
  const qint64 n=f.size(); const uchar*p=n>4?f.map(0,n):nullptr; if(!p) return bad;
  qint64 o=4; const quint32 count=qFromLittleEndian<quint32>(p); if(!count) return bad;
  for(quint32 i=0;i<count;i++) for(int part=0;part<2;part++){ // each screen: path length, path, unit length, unit
    if(o+4>n) return bad; const qint64 len=qFromLittleEndian<quint32>(p+o); o+=4; if(len>n-o) return bad;
    if(part){ if(len<16||memcmp(p+o,"qv4cdata",8)) return bad; if(qFromLittleEndian<quint32>(p+o+12)!=0x050e02) return "This firmware was made for another Qt version and can't run here."; }
    o+=len; }
  return QString(); }
}

// The firmware already loaded into the app: one data-* folder each.
class FirmwareLibrary : public QObject { Q_OBJECT
  Q_PROPERTY(QVariantList items READ items NOTIFY changed) Q_PROPERTY(QString last READ last NOTIFY changed)
  QString m_dir; QSettings*m_set; mutable QHash<QString,qint64> m_sizes;
  qint64 sizeOf(const QString&d)const{ if(!m_sizes.contains(d)){ qint64 n=0; QDirIterator i(d,QDir::Files,QDirIterator::Subdirectories); while(i.hasNext()){ i.next(); n+=i.fileInfo().size(); } m_sizes[d]=n; } return m_sizes[d]; }
public:
  FirmwareLibrary(const QString&dir,QSettings*s):m_dir(dir),m_set(s){}
  QString path(const QString&id)const{ return m_dir+"/"+id; }
  bool has(const QString&id)const{ return !id.isEmpty()&&!id.contains('/')&&!id.contains('\\')&&QFile::exists(path(id)+"/layouts.bin"); }
  QString last()const{ QString l=m_set->value("firmware","data-cn").toString(); return has(l)?l:has("data-cn")?QString("data-cn"):QString(); }
  QVariantList items()const{ QVariantList l; for(auto&n:QDir(m_dir).entryList({"data-*"},QDir::Dirs,QDir::Name)){ if(!has(n)) continue; // skips half-finished imports
      const QString d=path(n); QVariantMap m=QJsonDocument::fromJson(fw::readText(d+"/firmware.json").toUtf8()).object().toVariantMap(); QString label=fw::readText(d+"/label.txt");
      m["id"]=n; m["label"]=label.isEmpty()?n:label; m["imported"]=m.value("imported").toString(); m["builtIn"]=!QFile::exists(d+"/imported.txt");
      if(!m.contains("version")) m["version"]=label.contains(QRegularExpression("\\(r\\d+\\)"))?label:QString();
      if(!m.contains("size")) m["size"]=sizeOf(d); // no original file to measure
      m["error"]=fw::checkData(d); l<<m; } return l; }
  Q_INVOKABLE QString findFile(const QString&sha256)const{ if(!sha256.isEmpty()) for(auto&v:items()) if(v.toMap()["sha256"].toString()==sha256) return v.toMap()["id"].toString(); return QString(); }
  Q_INVOKABLE QVariantMap connection(const QString&id)const{ return has(id)?fw::connection(path(id)):QVariantMap(); }
  Q_INVOKABLE void refresh(){ emit changed(); }
  // takes a firmware out of the list, and its files off this computer; the original file can be imported again
  Q_INVOKABLE bool remove(const QString&id){ if(!has(id)||!id.startsWith("data-")) return false;
    if(!QDir(path(id)).removeRecursively()) return false;
    if(m_set->value("firmware").toString()==id) m_set->remove("firmware");
    m_sizes.remove(path(id)); emit changed(); return true; }
  void use(const QString&id){ m_set->setValue("firmware",id); m_set->sync(); emit changed(); }
signals: void changed(); };

// Describes a firmware file before it is imported. Runs the inspect tool, which only reads.
class FirmwareInspector : public QObject { Q_OBJECT
  Q_PROPERTY(QVariantMap info READ info NOTIFY changed) Q_PROPERTY(QUrl file READ file NOTIFY changed) Q_PROPERTY(bool busy READ busy NOTIFY changed)
  QProcess*m_p=nullptr; QVariantMap m_info; QUrl m_file; QByteArray m_buf;
  void finish(const QString&text){ stop(); m_info["state"]="error"; m_info["code"]="tool"; m_info["text"]=text; qWarning().noquote()<<"Firmware check:"<<text; emit changed(); }
  void stop(){ if(!m_p) return; auto p=m_p; m_p=nullptr; p->disconnect(this); connect(p,QOverload<int,QProcess::ExitStatus>::of(&QProcess::finished),p,&QObject::deleteLater); if(p->state()==QProcess::NotRunning) p->deleteLater(); else p->kill(); }
  void read(){ m_buf+=m_p->readAllStandardOutput(); int e; bool any=false; while((e=m_buf.indexOf('\n'))>=0){ auto o=QJsonDocument::fromJson(m_buf.left(e)).object(); m_buf.remove(0,e+1); if(!o.isEmpty()){ m_info=o.toVariantMap(); any=true; } } if(any) emit changed(); }
public:
  ~FirmwareInspector(){ if(m_p){ m_p->disconnect(this); m_p->kill(); m_p->waitForFinished(2000); delete m_p; } }
  QVariantMap info()const{ return m_info; } QUrl file()const{ return m_file; } bool busy()const{ return m_p; }
  Q_INVOKABLE void clear(){ stop(); m_info.clear(); m_file.clear(); emit changed(); }
  Q_INVOKABLE void inspect(const QUrl&file,const QString&password){ stop(); m_buf.clear(); m_file=file; const QString path=file.toLocalFile(); m_info={{"state","opening"},{"file",QFileInfo(path).fileName()}};
    const QString py=fw::python(),tool=fw::root()+"/importer/inspect_firmware.py"; if(py.isEmpty()||!QFile::exists(tool)){ finish("The firmware tools are missing from this copy of the app."); return; }
    if(path.isEmpty()){ finish("Only files on this computer can be opened."); return; }
    qInfo().noquote()<<"Checking firmware file"<<QFileInfo(path).fileName(); m_p=new QProcess(this); auto p=m_p;
    connect(p,&QProcess::readyReadStandardOutput,this,[this]{ read(); });
    connect(p,&QProcess::errorOccurred,this,[this](QProcess::ProcessError e){ if(e==QProcess::FailedToStart) finish("The firmware tools could not be started."); });
    connect(p,QOverload<int,QProcess::ExitStatus>::of(&QProcess::finished),this,[this,p]{ read(); const QString err=QString::fromLocal8Bit(p->readAllStandardError()).trimmed(); if(!err.isEmpty()) qWarning().noquote()<<"Firmware check:"<<err;
      const QString s=m_info["state"].toString(); if(s=="opening"||s=="reading"){ finish("This file could not be checked. See studio.log in the settings folder."); return; }
      qInfo().noquote()<<"Firmware check:"<<s<<m_info["version"].toString()<<m_info["text"].toString(); stop(); emit changed(); });
    p->start(py,{"-I",tool,"--zip",path}); p->write(password.toUtf8()+"\n"); p->closeWriteChannel(); emit changed(); }
signals: void changed(); };

// Links the start screen to the emulator without either knowing about the other.
class Launch : public QObject { Q_OBJECT Q_PROPERTY(bool running READ running NOTIFY opened)
  bool m_running=false;
public:
  std::function<QString(const QString&)> onOpen; std::function<void()> onStart;
  bool running()const{ return m_running; }
  // Opens the emulator with a firmware. Returns a message if that isn't possible.
  Q_INVOKABLE QString open(const QString&id){ const QString e=onOpen(id); if(e.isEmpty()){ m_running=true; emit opened(); } else qCritical().noquote()<<"Could not open"<<id<<":"<<e; return e; }
  Q_INVOKABLE void showStart(){ onStart(); }
signals: void opened(); void shown(); };
