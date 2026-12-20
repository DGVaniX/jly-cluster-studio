#pragma once
#include <QtGui>
#include <QtQml>
#include <QtQuick>
#include <qqmlprivate.h>
#include <private/qv4compileddata_p.h>
#include <private/qquickpixmapcache_p.h>
#include <future>
#include <QtEndian>
#include "mocks.h"

inline QHash<QString,QQmlPrivate::CachedQmlUnit*> g_units;
inline QHash<QString,QQmlPrivate::CachedQmlUnit*> g_extra; // compiled layouts that come with the theme
inline QString g_theme, g_etc; // inline: one copy shared by every source file
inline QSet<QString> g_skipped; // theme files left out in favour of the firmware's own
inline bool themed(const QString&p){ return !g_theme.isEmpty() && !g_skipped.contains(p) && QFileInfo(g_theme+p).isFile(); }
inline const QQmlPrivate::CachedQmlUnit* lookup(const QUrl&u){
  if(u.scheme()!="qrc") return nullptr;
  QString p=QDir::cleanPath(u.path()); if(p=="/common/Debug.qml"||p=="/T507/bmw/studio/Style.qml"||themed(p)) return nullptr; // the theme has its own source for this file
  if(auto u2=g_extra.value(p,nullptr)) return u2;
  return g_units.value(p,nullptr);
}
// Maps the cluster's /etc to the data folder, or to the theme when it has that file. Icons are requested without a suffix.
struct Redirect : QQmlAbstractUrlInterceptor {
  QUrl intercept(const QUrl&u, DataType) override {
    if(u.scheme()!="file"||!u.path().startsWith("/etc/")) return u;
    QString p=QDir::cleanPath(u.path());
    for(auto x:{"",".png",".jpg",".jpeg"}) if(themed(p+x)) return QUrl::fromLocalFile(g_theme+p+x);
    return QUrl::fromLocalFile(g_etc+p.mid(4));
  }
};
// What the 6WB style adds to two of the cluster's shared files.
inline QList<QPair<QString,QByteArray>> sixAdditions(){ const QByteArray mark="\n    // added by Cluster Studio for the 6WB style\n";
  return {{"common/Global.qml",mark+"    property int shiftWarningSpeed: 0\n    property int isBmwComfort: !isBmwSport && !isBmwEcoPro\n    property int isBmwSport: driverMode===3 || driverMode===7 || driverMode===8 || driverMode===9\n    property int isBmwEcoPro: driverMode===6 || driverMode===11\n"},
          {"common/Translation.qml",mark+"    property var mN: \"N\"\n    property var mNE: \"NE\"\n    property var mE: \"E\"\n    property var mSE: \"SE\"\n    property var mS: \"S\"\n    property var mSW: \"SW\"\n    property var mW: \"W\"\n    property var mNW: \"NW\"\n"}}; }
// A theme stores those two as whole files. When one is just another firmware's file plus the additions, the open
// firmware's own file is used instead, so an older copy never replaces newer code. Edited files are left alone.
// Returns the file to load, or nothing to leave it out.
inline QString sixFile(const QString&rel,const QString&path,const QString&work){
  auto read=[](const QString&f){ QFile q(f); return q.open(QIODevice::ReadOnly)?q.readAll().replace("\r\n","\n"):QByteArray(); };
  for(auto&k:sixAdditions()){ if(k.first!=rel) continue;
    QByteArray base=read(path); if(!base.contains(k.second)) return path; base.replace(k.second,"");
    const QByteArray own=read(g_etc+"/"+rel); if(own.isEmpty()||own==base) return path;
    bool copy=false; QDir all(QFileInfo(QFileInfo(g_etc).path()).path()); for(auto&n:all.entryList({"data-*"},QDir::Dirs)) if(read(all.filePath(n)+"/etc/"+rel)==base){ copy=true; break; }
    if(!copy) return path;
    if(own.contains("isBmwComfort:")||own.contains("property var mNE:")) return QString(); // the firmware has them already
    const int e=own.lastIndexOf('}'); const QString d=work+"/six-"+QFileInfo(rel).fileName(); QFile o(d); if(e<0||!o.open(QIODevice::WriteOnly)) return path; o.write(own.left(e)+k.second+own.mid(e)); return d; }
  return path; }
// Packs the theme into a resource file. Registered before the firmware's resources, so the theme's copies win.
inline QString packTheme(const QString&work){
  static int serial=0; QDir root(g_theme);
  QDir().mkpath(work); QString qrc=work+"/theme.qrc", out=work+QString("/theme-%1-%2.rcc").arg(QCoreApplication::applicationPid()).arg(++serial);
  QFile f(qrc); if(!f.open(QIODevice::WriteOnly)) return QString();
  int n=0; bool helper=false; g_extra.clear(); g_skipped.clear(); QString none=work+"/empty"; { QFile e(none); e.open(QIODevice::WriteOnly); } QXmlStreamWriter x(&f); x.writeStartElement("RCC"); x.writeStartElement("qresource"); x.writeAttribute("prefix","/");
  QDirIterator it(g_theme,QDir::Files,QDirIterator::Subdirectories);
  while(it.hasNext()){ QString p=it.next(), r=root.relativeFilePath(p); if(r.startsWith("etc/")||r.startsWith("fonts/")||r=="theme.json") continue; if(r=="common/Debug.qml") helper=true;
    if(r.endsWith(".unit")){ QFile u(p); if(!u.open(QIODevice::ReadOnly)||u.size()<128) continue; char*m=(char*)qMallocAligned(size_t(u.size()),64); u.read(m,u.size()); if(memcmp(m,"qv4cdata",8)){ qFreeAligned(m); continue; } r.chop(5); g_extra["/"+r]=new QQmlPrivate::CachedQmlUnit{reinterpret_cast<const QV4::CompiledData::Unit*>(m),nullptr,nullptr}; p=none; }
    p=sixFile(r,p,work); if(p.isEmpty()){ g_skipped<<"/"+r; continue; }
    x.writeStartElement("file"); x.writeAttribute("alias",r); x.writeCharacters(p); x.writeEndElement(); n++; }
  if(!helper){ QString d=work+"/helper.qml"; QFile::remove(d); QFile::copy(":/studio/helper.qml",d); QFile::setPermissions(d,QFile::ReadOwner|QFile::WriteOwner); x.writeStartElement("file"); x.writeAttribute("alias","common/Debug.qml"); x.writeCharacters(d); x.writeEndElement(); }
  for(auto&k:{QPair<QString,QString>{":/studio/style.qml","T507/bmw/studio/Style.qml"},{":/studio/menu.png","T507/images/studio/menu.png"}}) if(!QFile::exists(g_theme+"/"+k.second)){ QString d=work+"/"+QFileInfo(k.first).fileName(); QFile::remove(d); QFile::copy(k.first,d); QFile::setPermissions(d,QFile::ReadOwner|QFile::WriteOwner); x.writeStartElement("file"); x.writeAttribute("alias",k.second); x.writeCharacters(d); x.writeEndElement(); }
  x.writeEndElement(); x.writeEndElement(); f.close();
  QProcess r; r.start(QCoreApplication::applicationDirPath()+"/rcc.exe",{"-binary","-no-compress",qrc,"-o",out}); r.waitForFinished(30000);
  if(r.exitStatus()!=QProcess::NormalExit||r.exitCode()){ qCritical().noquote()<<"Theme could not be loaded:"<<r.readAllStandardError(); return QString(); }
  qInfo()<<"Theme files loaded:"<<n; return out;
}
// Reads the firmware's own files straight from images.rcc. (Registering that file twice with Qt would make it hide the theme.)
struct Pack { QFile f; const uchar*p=nullptr; qint64 n=0; QHash<QString,QPair<quint32,quint32>> at;
  quint32 u32(quint32 o)const{ return qint64(o)+4<=n?qFromBigEndian<quint32>(p+o):0; } quint16 u16(quint32 o)const{ return qint64(o)+2<=n?qFromBigEndian<quint16>(p+o):0; }
  bool open(const QString&fn){ at.clear(); if(f.isOpen()) f.close(); f.setFileName(fn); if(!f.open(QIODevice::ReadOnly)) return false; n=f.size(); p=f.map(0,n); if(!p||n<24||memcmp(p,"qres",4)) return false; walk(0,QString(),0); return !at.isEmpty(); }
  void walk(quint32 node,const QString&dir,int depth){ if(depth>20) return; quint32 tree=u32(8),data=u32(12),names=u32(16),o=tree+node*(u32(4)>=2?22:14),nm=names+u32(o); quint16 fl=u16(o+4); QString name;
    if(node){ int l=u16(nm); for(int i=0;i<l;i++) name+=QChar(u16(nm+6+2*i)); } QString path=dir.isEmpty()?name:dir+"/"+name;
    if(fl&2){ quint32 c=u32(o+6),first=u32(o+10); for(quint32 i=0;i<c&&i<20000;i++) walk(first+i,path,depth+1); } else if(!(fl&5)){ quint32 d=data+u32(o+10),z=u32(d); if(qint64(d)+4+z<=n) at[path]={d+4,z}; } }
  QByteArray read(const QString&path)const{ auto i=at.constFind(path); return i==at.constEnd()?QByteArray():QByteArray(reinterpret_cast<const char*>(p)+i->first,int(i->second)); }
  QStringList list(const QString&prefix,const QStringList&ends)const{ QStringList l; for(auto i=at.begin();i!=at.end();++i) if(i.key().startsWith(prefix)) for(auto&e:ends) if(i.key().endsWith(e)){ l<<i.key(); break; } return l; } };
inline Pack g_pack;
inline bool loadUnits(const QString&fn){
  QFile f(fn); if(!f.open(QIODevice::ReadOnly)) return false;
  g_units.clear(); QDataStream s(&f); s.setByteOrder(QDataStream::LittleEndian); quint32 n; s>>n;
  for(quint32 i=0;i<n;i++){ quint32 pl,ul; s>>pl; QByteArray p(pl,0); s.readRawData(p.data(),pl); s>>ul;
    char*m=(char*)qMallocAligned(ul,64); s.readRawData(m,ul);
    g_units[QString::fromUtf8(p)]=new QQmlPrivate::CachedQmlUnit{reinterpret_cast<const QV4::CompiledData::Unit*>(m),nullptr,nullptr}; }
  return s.status()==QDataStream::Ok && n;
}
