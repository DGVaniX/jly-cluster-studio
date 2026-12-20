#pragma once
#include "theme.h"
// Runs the firmware's interface and shows it either in its own window or inside an item of our window.
class Cluster : public QObject { Q_OBJECT
  Q_PROPERTY(QSize size READ size NOTIFY loaded) Q_PROPERTY(bool ready READ ready NOTIFY loaded)
  Q_PROPERTY(int style READ style NOTIFY state) Q_PROPERTY(bool six READ six NOTIFY state) Q_PROPERTY(QString styleKey READ styleKey NOTIFY state) Q_PROPERTY(int driveMode READ driveMode NOTIFY state) Q_PROPERTY(bool menuOpen READ menuOpen NOTIFY state)
  Q_PROPERTY(QString firmware READ firmware NOTIFY loaded) Q_PROPERTY(QVariantList firmwares READ firmwares NOTIFY loaded) Q_PROPERTY(bool sixWB READ sixWB NOTIFY loaded)
  QQmlApplicationEngine* m_e=nullptr; QQuickWindow* m_w=nullptr; QPointer<QQuickItem> m_holder,m_content; Redirect m_red; QString m_dir,m_profile,m_rcc; bool m_embed=false;
  QTimer m_poll,m_hold,m_reload; int m_down=0,m_chosen=0; bool m_held=false; QVector<int> m_last; QHash<QString,QImage> m_seen; QHash<QString,QRect> m_box;
public:
  Cluster(const QString&dir,const QString&profile):m_dir(dir),m_profile(profile){
    m_poll.setInterval(150); connect(&m_poll,&QTimer::timeout,this,[this]{ QVector<int> n{style(),driveMode(),menuOpen(),int(qHash(styleKey()))}; if(n!=m_last){ m_last=n; emit state(); } });
    m_hold.setSingleShot(true); m_hold.setInterval(800); connect(&m_hold,&QTimer::timeout,this,[this]{ m_held=true; swc(m_down,2); });
    m_reload.setSingleShot(true); m_reload.setInterval(120); connect(&m_reload,&QTimer::timeout,this,[this]{ load(); });
    for(auto&f:QDir(profile).entryList({"theme-*.rcc"})) QFile::remove(profile+"/"+f); }
  ~Cluster(){ unload(); }
  QQuickWindow* window()const{ return m_w; } bool ready()const{ return m_w; } QSize size()const{ return QSize(1920,720); } /* the interface's design size; a real window may be squeezed by the screen */
  QString firmware()const{ return QFileInfo(m_dir).fileName(); } bool sixWB()const{ return !g_pack.list("T507/images/bmw/6wb/",{".png"}).isEmpty(); }
  QVariantList firmwares()const{ QVariantList l; QDir d(QFileInfo(m_dir).path()); for(auto&n:d.entryList({"data-*"},QDir::Dirs)){ QFile f(d.filePath(n+"/label.txt")); QString t=f.open(QIODevice::ReadOnly)?QString::fromUtf8(f.readAll()).trimmed():n; l<<QVariantMap{{"id",n},{"label",t}}; } return l; }
  Q_INVOKABLE void refreshFirmwares(){ emit loaded(); }
  Q_INVOKABLE void setFirmware(const QString&n){ if(n==firmware()) return; QString d=QFileInfo(m_dir).path()+"/"+n; if(!QFile::exists(d+"/layouts.bin")) return; unload(); m_dir=d; openData(); emit firmwareChanged(n); load(); }
  bool openData(){ g_etc=m_dir+"/etc"; if(!g_pack.open(m_dir+"/images.rcc")||!loadUnits(m_dir+"/layouts.bin")) return false;
    return true; }
  void fonts(){ QFontDatabase::removeAllApplicationFonts(); for(auto&f:QDir(m_dir+"/fonts").entryInfoList(QDir::Files)) if(!QFile::exists(g_theme+"/fonts/"+f.fileName())) QFontDatabase::addApplicationFont(f.filePath()); for(auto&f:QDir(g_theme+"/fonts").entryInfoList(QDir::Files)){ QFile q(f.filePath()); if(q.open(QIODevice::ReadOnly)) QFontDatabase::addApplicationFontFromData(q.readAll()); } } // from memory, so the file can be replaced
  bool load(){ const bool again=ready(); const int st=style(),dm=driveMode(); const QString sx=styleKey(); unload(); fonts(); m_rcc=packTheme(m_profile); if(!m_rcc.isEmpty()) QResource::registerResource(m_rcc); QResource::registerResource(m_dir+"/images.rcc");
    m_e=new QQmlApplicationEngine; m_e->setUrlInterceptor(&m_red); m_e->setOfflineStoragePath(m_profile); auto x=m_e->rootContext();
    const char* ctx[][2]={{"mSSID","BM-EMULATOR"},{"mUUID","EMULATOR"},{"mLanguage","0"},{"mSplashPlay","0"},{"mRegion","0"},{"mNoLogo","0"},{"mCustom","JLY_Dash"},{"mMD5SUM","0"},{"mPlatform","0"},{"mRCC_PREFIX_PATH","etc/"},{"mBrandModel","0"}};
    for(auto&k:ctx) x->setContextProperty(k[0],QString(k[1]));
    QObject::connect(m_e,&QQmlEngine::warnings,this,[this](const QList<QQmlError>&l){ for(auto&e:l) if(themed(e.url().path())) emit problem(e.url().fileName(),e.line(),e.description()); });
    QQmlComponent c(m_e,QUrl("qrc:/bmw.qml")); QObject*o=c.beginCreate(x); m_w=qobject_cast<QQuickWindow*>(o); if(m_w&&m_embed) { m_w->setProperty("visible",false); m_w->setProperty("width",1920); m_w->setProperty("height",720); } c.completeCreate(); if(m_w&&m_embed){ m_w->setProperty("mGlobalWidth",1920); m_w->setProperty("mGlobalHeight",720); } // PC builds assume a 1568 wide window qInfo()<<"CP completed";
    if(!m_w){ qCritical().noquote()<<"Interface failed to load:"<<c.errorString(); delete o; emit loaded(); emit failed(c.errorString()); return false; }
    qInfo()<<"window"<<m_w->size(); if(m_embed) place(); m_last.clear(); m_poll.start(); if(again){ // stay on the style and drive mode being edited
      const int chosen=m_chosen; auto back=[this,st,dm,sx,chosen]{ if(chosen!=m_chosen) return; if(styleKey()!=sx) showStyle(st,sx.size()==1?QString():sx); if(driveMode()!=dm) setGlobal("driverMode",dm); }; back(); for(int t:{250,700}) QTimer::singleShot(t,m_w,back); }
    emit loaded(); return true; }
  void unload(){ m_seen.clear(); m_box.clear(); m_poll.stop(); m_hold.stop(); m_down=0; if(m_content) m_content->setParentItem(nullptr); delete m_w; m_w=nullptr; delete m_e; m_e=nullptr; QQuickPixmap::purgeCache();
    if(!m_rcc.isEmpty()){ QResource::unregisterResource(m_rcc); QFile::remove(m_rcc); m_rcc.clear(); } QResource::unregisterResource(m_dir+"/images.rcc"); }
  Q_INVOKABLE void reloadSoon(){ m_reload.start(); }
  Q_INVOKABLE void embed(QQuickItem*holder){ m_embed=true; m_holder=holder; if(m_w){ m_w->hide(); place(); } }
  void place(){ if(!m_holder||!m_w) return; m_content=m_w->property("contentItem").value<QQuickItem*>(); if(m_content){ m_content->setParentItem(m_holder); m_content->setPosition(QPointF()); m_content->setSize(size()); } }

  QObject* globals()const{ auto l=m_w&&qmlContext(m_w)?qmlContext(m_w)->contextProperty("mGlobalId").value<QObject*>():nullptr; return l?l->property("item").value<QObject*>():nullptr; }
  Q_INVOKABLE QVariant global(const QString&n)const{ auto g=globals(); return g?g->property(n.toUtf8()):QVariant(); }
  Q_INVOKABLE bool setGlobal(const QString&n,const QVariant&x){ auto g=globals(); return g&&g->setProperty(n.toUtf8(),x); }
  int style()const{ return global("dashboard").toInt(); } int driveMode()const{ return global("driverMode").toInt(); } bool menuOpen()const{ return global("menuBarIndex").toInt(); }
  // Steering-wheel buttons, sent the way the car sends them: 1 pressed, 2 held, 0 released. Independent of window focus.
  void swc(int key,int st){ Sim::self().set("getSwcKey",key); Sim::self().set("getSwcState",st); Sim::self().fire("swcInfoNotify"); }
  static int code(const QString&b){ return QHash<QString,int>{{"back",3},{"up",19},{"down",20},{"left",21},{"right",22},{"ok",23}}.value(b); }
  Q_INVOKABLE void press(const QString&b){ int k=code(b); if(!k||m_down) return; m_down=k; m_held=false; m_hold.start(); swc(k,1); emit button(b,true); }
  Q_INVOKABLE void release(const QString&b){ int k=code(b); if(!k||m_down!=k) return; m_hold.stop(); m_down=0; if(m_held) setGlobal("swcState",0); else swc(k,0); emit button(b,false); }
  Q_INVOKABLE void tap(const QString&b){ press(b); release(b); }
  Q_INVOKABLE void toggleMenu(){ if(menuOpen()) for(auto n:{"menuPageIndex","menuBarItemIndex","menuBarItemIndexSelected","menuBarIndex"}) setGlobal(n,0); else setGlobal("menuBarIndex",1); emit state(); }
  // ---- talking to the helper inside the cluster
  static QObject* named(QQuickItem*i,const char*n){ if(i->objectName()==n) return i; for(auto k:i->childItems()) if(auto r=named(k,n)) return r; return nullptr; }
  QObject* helper()const{ return m_content?named(m_content,"studioHelper"):nullptr; }
  QString ask(const char*f)const{ auto h=helper(); QVariant r; return h&&QMetaObject::invokeMethod(h,f,Q_RETURN_ARG(QVariant,r))?r.toString():QString("[]"); }
  Q_INVOKABLE QString things()const{ return ask("things"); } Q_INVOKABLE QString elements()const{ return ask("elements"); } Q_INVOKABLE QString carList()const{ return ask("carList"); } Q_INVOKABLE QString usedPictures()const{ return ask("usedPictures"); }
  Q_INVOKABLE bool configure(const QString&json){ auto h=helper(); if(!h||!m_e) return false; return h->setProperty("cfg",QVariant::fromValue(m_e->evaluate("("+json+")"))); }
  Q_INVOKABLE void livePositions(const QString&json){ if(auto h=helper()) QMetaObject::invokeMethod(h,"livePositions",Q_ARG(QVariant,json)); }
  QString styleKey()const{ auto h=helper(); return h?h->property("styleKey").toString():QString::number(style()); } bool six()const{ return styleKey()=="7b"; }
  Q_INVOKABLE void mirrorPosition(const QString&p){ if(auto h=helper()) QMetaObject::invokeMethod(h,"mirrorPosition",Q_ARG(QVariant,p)); }
  Q_INVOKABLE void mirrorLive(const QString&json){ if(auto h=helper()) QMetaObject::invokeMethod(h,"mirrorLive",Q_ARG(QVariant,json)); }
  Q_INVOKABLE void chooseStyle(int n,const QString&six){ m_chosen++; showStyle(n,six); }
  void showStyle(int n,const QString&six){ auto h=helper(); if(!h||!QMetaObject::invokeMethod(h,"chooseStyle",Q_ARG(QVariant,n),Q_ARG(QVariant,six))) setGlobal("dashboard",n); }
  Q_INVOKABLE QString languages()const{ return ask("languages"); } Q_INVOKABLE QString visibleTexts()const{ return ask("visibleTexts"); }
  Q_INVOKABLE QString textList(int index)const{ auto h=helper(); QVariant r; return h&&QMetaObject::invokeMethod(h,"textList",Q_RETURN_ARG(QVariant,r),Q_ARG(QVariant,index))?r.toString():QString("[]"); }
  Q_INVOKABLE void chooseLanguage(int index,const QString&id){ if(auto h=helper()) QMetaObject::invokeMethod(h,"chooseLanguage",Q_ARG(QVariant,index),Q_ARG(QVariant,id)); }
  Q_INVOKABLE QString carNumbers()const{ QFile f(QCoreApplication::applicationDirPath()+"/message-ids.json"); return f.open(QIODevice::ReadOnly)?QString::fromUtf8(f.readAll()):QString("{}"); }
  Q_INVOKABLE QString messages()const{ return ask("messages"); }
  Q_INVOKABLE void showMessage(int n,int ms){ if(auto h=helper()) QMetaObject::invokeMethod(h,"showMessage",Q_ARG(QVariant,n),Q_ARG(QVariant,ms)); }
  Q_INVOKABLE void chooseCar(const QString&id,int model){ if(auto h=helper()) QMetaObject::invokeMethod(h,"choose",Q_ARG(QVariant,id),Q_ARG(QVariant,model)); }
  Q_INVOKABLE QString carInUse()const{ auto h=helper(); return h?h->property("skin").toString():QString(); }
  // Images under a point of the cluster, topmost first.
  Q_INVOKABLE QVariantList pick(double x,double y){
    QVariantList soft; if(!m_content) return soft;
    // Thin lines are hard to hit, so look a little around the pointer too. Glows and shadows only count when nothing else is there.
    for(double r:{0.,5.,11.}) for(int k=0;k<(r>0?8:1);k++){
      QVariantList all,sharp; QSet<QString> seen; hit(m_content,QPointF(x+r*cos(k*.7854),y+r*sin(k*.7854)),1,all,seen);
      QVariantList blurred; for(auto&v:all){ auto m=v.toMap(); if(m["path"].toString().contains("/wallpaper/black")) continue; if(m["soft"].toBool()) blurred<<v; else sharp<<v; }
      if(!sharp.isEmpty()) return sharp+blurred; if(soft.isEmpty()) soft=blurred;
    }
    return soft; }
signals: void loaded(); void state(); void failed(const QString&text); void problem(const QString&file,int line,const QString&text); void firmwareChanged(const QString&id); void button(const QString&name,bool down);
private:
  static QString toPath(QUrl u){ QString p=QDir::cleanPath(u.scheme()=="qrc"?u.path():u.toLocalFile()); if(u.scheme()=="qrc") p=p.mid(1); else if(p.startsWith(g_etc+"/")) p="etc"+p.mid(g_etc.size()); else if(p.startsWith(g_theme+"/")) p=p.mid(g_theme.size()+1); else if(p.startsWith("/etc/")) p=p.mid(1); else return QString();
    for(auto s:{"",".png",".jpg",".jpeg"}) if(!Theme::original(p+s).isEmpty()) return Theme::plain(p+s); return QString(); }
  void hit(QQuickItem*i,QPointF root,double op,QVariantList&out,QSet<QString>&seen){ op*=i->opacity(); if(!i->isVisible()||op<.05) return; QPointF l=i->mapFromItem(m_content,root); if(i->clip()&&!i->contains(l)) return;
    auto kids=i->childItems(); std::stable_sort(kids.begin(),kids.end(),[](QQuickItem*a,QQuickItem*b){ return a->z()<b->z(); }); for(int k=kids.size()-1;k>=0;k--) hit(kids[k],root,op,out,seen);
    if(!i->inherits("QQuickImage")||!QRectF(0,0,i->width(),i->height()).contains(l)) return; QString p=toPath(i->property("source").toUrl()); if(p.isEmpty()||seen.contains(p)||!Theme::safe(p)) return;
    if(!m_seen.contains(p)) m_seen[p]=QImage::fromData(Theme::current(p)); const QImage&m=m_seen[p]; double pw=i->property("paintedWidth").toDouble(),ph=i->property("paintedHeight").toDouble(); if(m.isNull()||pw<=0||ph<=0) return; double u=(l.x()-(i->width()-pw)/2)/pw,v=(l.y()-(i->height()-ph)/2)/ph; if(u<0||v<0||u>=1||v>=1) return;
    bool car=p.contains("/vehicles/")&&!p.endsWith("/bg.png"); int al=qAlpha(m.pixel(int(u*m.width()),int(v*m.height()))); if(car){ if(!m_box.contains(p)) m_box[p]=Theme::content(m.convertToFormat(QImage::Format_ARGB32)); if(!m_box[p].contains(QPoint(int(u*m.width()),int(v*m.height())))) return; } else if(al<24) return; seen<<p;
    bool soft=!car&&(al<90||p.endsWith("/bg.png")||p.contains("mask")); /* glows and shadows come last */ QRectF r=i->mapRectToItem(m_content,QRectF((i->width()-pw)/2,(i->height()-ph)/2,pw,ph)); out<<QVariantMap{{"path",p},{"rect",r},{"soft",soft}}; }
};
