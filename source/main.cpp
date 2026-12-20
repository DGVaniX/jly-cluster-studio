#include "cluster.h"
#include "firmware.h"
static QFile* g_log=nullptr;
static void logger(QtMsgType t,const QMessageLogContext&,const QString&m){
  static QMutex mx; QMutexLocker l(&mx); QByteArray b=(QString("DIWCF").mid(t==QtInfoMsg?1:t==QtDebugMsg?0:t==QtWarningMsg?2:t==QtCriticalMsg?3:4,1)+" "+m+"\n").toUtf8();
  if(g_log){ g_log->write(b); g_log->flush(); } fwrite(b.data(),1,b.size(),stderr);
}
// Runs the update builder and reports back.
class Exporter : public QObject { Q_OBJECT Q_PROPERTY(bool busy READ busy NOTIFY busyChanged) Q_PROPERTY(bool available READ available CONSTANT)
  QProcess p; QString root=fw::root(), py=fw::python();
public:
  Exporter(){ connect(&p,QOverload<int,QProcess::ExitStatus>::of(&QProcess::finished),this,[this](int c,QProcess::ExitStatus s){ QString t=QString::fromLocal8Bit(p.readAll()).trimmed(); emit busyChanged(); emit finished(c==0&&s==QProcess::NormalExit,t); });
    connect(&p,&QProcess::errorOccurred,this,[this](QProcess::ProcessError e){ if(e==QProcess::FailedToStart){ emit busyChanged(); emit finished(false,"The update builder could not be started."); } }); }
  bool busy()const{ return p.state()!=QProcess::NotRunning; } bool available()const{ return QFile::exists(py)&&QFile::exists(root+"/update-builder/build_update.py"); }
  QString out()const{ return root+"/update-builder/out/"+QFileInfo(g_theme).fileName(); }
  // Sep 2025 comes as a worldwide and a Chinese build, so only there is the region a choice
  Q_INVOKABLE bool choosesRegion()const{ QFile f(QFileInfo(g_etc).path()+"/etc/qtenv.sh"); return f.open(QIODevice::ReadOnly)&&QCryptographicHash::hash(f.readAll(),QCryptographicHash::Md5).toHex()=="4f8dc5fe95ce4374d89e3983ed2912e4"; }
  Q_INVOKABLE void start(int region){ if(busy()) return; p.setProcessChannelMode(QProcess::MergedChannels); p.start(py,{"-I",root+"/update-builder/build_update.py","--theme",g_theme,"--out",out(),"--region",QString::number(region),"--data",QFileInfo(g_etc).path()}); emit busyChanged(); }
  Q_INVOKABLE void openFolder(){ QDesktopServices::openUrl(QUrl::fromLocalFile(out())); }
signals: void finished(bool ok,const QString&text); void busyChanged(); };
// Imports a cluster firmware zip by running the import script.
#include "online.h"
#include "updater.h"
class Importer : public QObject { Q_OBJECT
  Q_PROPERTY(bool busy READ busy NOTIFY busyChanged) Q_PROPERTY(bool available READ available CONSTANT) Q_PROPERTY(QString step READ step NOTIFY stepChanged)
public: QString baseFile;
private: QProcess p; QString m_step, m_out, m_log, root=fw::root(), py=fw::python();
public:
  ~Importer(){ p.disconnect(this); if(busy()){ p.kill(); p.waitForFinished(2000); } }
  Importer(){ p.setProcessChannelMode(QProcess::MergedChannels);
    connect(&p,&QProcess::readyRead,this,[this]{ m_log+=QString::fromLocal8Bit(p.readAll()); for(auto&l:m_log.split('\n')) if(l.startsWith("STEP ")){ m_step=l.mid(5).trimmed(); } emit stepChanged(); });
    connect(&p,QOverload<int,QProcess::ExitStatus>::of(&QProcess::finished),this,[this](int c,QProcess::ExitStatus s){ m_log+=QString::fromLocal8Bit(p.readAll()); emit busyChanged();
      if(m_log.contains("NEEDPASS")){ emit needPassword(); return; }
      bool ok=c==0&&s==QProcess::NormalExit; QString err; for(auto&l:m_log.split('\n')) if(l.startsWith("ERROR ")) err=l.mid(6).trimmed();
      emit finished(ok,ok?m_out:(err.isEmpty()?"The firmware could not be imported.":err)); });
    connect(&p,&QProcess::errorOccurred,this,[this](QProcess::ProcessError e){ if(e==QProcess::FailedToStart){ emit busyChanged(); emit finished(false,"The import tool could not be started."); } }); }
  bool busy()const{ return p.state()!=QProcess::NotRunning; } QString step()const{ return m_step; }
  bool available()const{ return QFile::exists(py)&&QFile::exists(root+"/importer/import_firmware.py"); }
  Q_INVOKABLE QString folderFor(const QString&zip){ QString base="data-"+QFileInfo(zip).completeBaseName().toLower().replace(QRegularExpression("[^a-z0-9]+"),"-").remove(QRegularExpression("^-+|-+$")); if(base=="data-") base="data-import"; QString d=root+"/emulator/"+base,x=d; int k=2; while(QFile::exists(x+"/layouts.bin")){ x=d+"-"+QString::number(k++); } return x; }
  Q_INVOKABLE void start(const QUrl&zip,const QString&password,const QString&name){ if(busy()) return; m_step="Starting"; m_log.clear(); m_out=folderFor(zip.toLocalFile()); emit stepChanged();
    QStringList a{"-I",root+"/importer/import_firmware.py","--zip",zip.toLocalFile(),"--out",m_out}; if(!password.isEmpty()) a<<"--password"<<password; if(!name.isEmpty()) a<<"--name"<<name; if(!baseFile.isEmpty()) a<<"--base"<<baseFile; p.start(py,a); emit busyChanged(); }
signals: void finished(bool ok,const QString&folderOrError); void needPassword(); void busyChanged(); void stepChanged(); };

// Keyboard control of the cluster, unless the user is typing text.
class Keys : public QObject { Q_OBJECT public: Cluster*c; QQuickWindow*w; Keys(Cluster*c,QQuickWindow*w):c(c),w(w){ w->installEventFilter(this); }
  bool eventFilter(QObject*,QEvent*e) override { if(e->type()!=QEvent::KeyPress&&e->type()!=QEvent::KeyRelease) return false; auto k=static_cast<QKeyEvent*>(e);
    if((w->property("arranging").toBool()||(w->property("picking").toBool()&&k->key()==Qt::Key_Escape))&&!w->property("blockKeys").toBool()&&!(w->activeFocusItem()&&w->activeFocusItem()->inherits("QQuickTextInput"))){ int n=k->modifiers()&Qt::ShiftModifier?10:1,x=k->key()==Qt::Key_Left?-n:k->key()==Qt::Key_Right?n:0,y=k->key()==Qt::Key_Up?-n:k->key()==Qt::Key_Down?n:0; if(x||y||k->key()==Qt::Key_Escape){ if(e->type()==QEvent::KeyPress) QMetaObject::invokeMethod(w,"arrangeKey",Q_ARG(QVariant,x),Q_ARG(QVariant,y)); return true; } }
    if(k->modifiers()&~Qt::KeypadModifier) return false; if(w->property("blockKeys").toBool()) return false; auto f=w->activeFocusItem(); if(f&&(f->inherits("QQuickTextInput")||f->inherits("QQuickTextEdit"))) return false;
    QString b; switch(k->key()){ case Qt::Key_Up:b="up";break;case Qt::Key_Down:b="down";break;case Qt::Key_Left:b="left";break;case Qt::Key_Right:b="right";break;case Qt::Key_Return:case Qt::Key_Enter:b="ok";break;case Qt::Key_Escape:b="back";break;case Qt::Key_M:if(e->type()==QEvent::KeyPress&&!k->isAutoRepeat()) c->toggleMenu();return true;default:return false; }
    if(!k->isAutoRepeat()){ if(e->type()==QEvent::KeyPress) c->press(b); else c->release(b); } return true; } };
// Helpers for the test scripts.
class Emu : public QObject { Q_OBJECT public: QQuickWindow*ui=nullptr; Cluster*c=nullptr; QQuickWindow*w(){ return ui?ui:c->window(); }
  Q_INVOKABLE QObject* window(){ return w(); }
  Q_INVOKABLE void quit(){ QCoreApplication::quit(); } Q_INVOKABLE bool grab(const QString&f){ return w()&&w()->grabWindow().save(f); }
  Q_INVOKABLE QVariant global(const QString&n){ return c->global(n); } Q_INVOKABLE bool setGlobal(const QString&n,const QVariant&x){ return c->setGlobal(n,x); }
  Q_INVOKABLE void key(int k){ for(auto t:{QEvent::KeyPress,QEvent::KeyRelease}){ QKeyEvent e(t,k,Qt::NoModifier); QCoreApplication::sendEvent(w(),&e); } }
  static QQuickItem* find(QQuickItem*i,const QString&n,bool any=false){ if(i->objectName()==n&&(any||i->isVisible())) return i; for(auto k:i->childItems()) if(auto r=find(k,n,any)) return r; return nullptr; }
  // scrolls like a user would, until the item can be clicked
  static void reveal(QQuickItem*i){ for(auto p=i->parentItem();p;p=p->parentItem()) if(p->inherits("QQuickFlickable")){ double y=i->mapToItem(p,QPointF(0,i->height()/2)).y(),c=p->property("contentY").toDouble(); if(y<20||y>p->height()-20) p->setProperty("contentY",qBound(0.,c+y-p->height()/2,qMax(0.,p->property("contentHeight").toDouble()-p->height()))); } }
  Q_INVOKABLE bool click(const QString&n,double fx=.5,double fy=.5){ auto i=find(w()->contentItem(),n); if(!i){ qCritical().noquote()<<"TEST no item"<<n; return false; } reveal(i); QPointF p=i->mapToScene(QPointF(i->width()*fx,i->height()*fy)); if(!QRectF(QPointF(),w()->size()).contains(p)) qCritical().noquote()<<"TEST off screen"<<n<<p;
    QMouseEvent a(QEvent::MouseButtonPress,p,p,p,Qt::LeftButton,Qt::LeftButton,Qt::NoModifier),b(QEvent::MouseButtonRelease,p,p,p,Qt::LeftButton,Qt::NoButton,Qt::NoModifier); QCoreApplication::sendEvent(w(),&a); QCoreApplication::sendEvent(w(),&b); return true; }
  Q_INVOKABLE QColor pixel(int x,int y){ QImage i=w()->grabWindow(); double k=double(i.width())/w()->width(); return i.pixelColor(int(x*k),int(y*k)); }
  static void walk(QQuickItem*i,QQuickItem*root,const QRegularExpression&re,QStringList&out,QString path,bool vis){ vis=vis&&i->isVisible()&&i->opacity()>.02; QString cls=QString::fromLatin1(i->metaObject()->className()).section("_QML",0,0); QString src=i->property("source").toString(); QVariant a=i->property("mAlarmIndex"); QString info=cls+(src.isEmpty()?"":" "+src)+(a.isValid()?" ALARM "+a.toString()+"/"+i->property("mIndex").toString():"");
    if(re.match(info).hasMatch()){ QRectF r=i->mapRectToItem(root,QRectF(0,0,i->width(),i->height())); out<<QString("%1 %2 [%3,%4 %5x%6]").arg(vis?"V":"-",info).arg(r.x(),0,'f',0).arg(r.y(),0,'f',0).arg(r.width(),0,'f',0).arg(r.height(),0,'f',0); } for(auto k:i->childItems()) walk(k,root,re,out,path,vis); }
  Q_INVOKABLE QStringList dump(const QString&re){ QStringList o; auto r=c->window()->property("contentItem").value<QQuickItem*>(); if(r) walk(r,r,QRegularExpression(re),o,QString(),true); return o; }
  Q_INVOKABLE bool drag(const QString&n,double dx,double dy){ auto i=find(w()->contentItem(),n); if(!i){ qCritical().noquote()<<"TEST no item"<<n; return false; } QPointF p=i->mapToScene(QPointF(i->width()/2,i->height()/2)); auto send=[&](QEvent::Type t,QPointF q){ QMouseEvent e(t,q,q,q,t==QEvent::MouseMove?Qt::NoButton:Qt::LeftButton,t==QEvent::MouseButtonRelease?Qt::NoButton:Qt::LeftButton,Qt::NoModifier); QCoreApplication::sendEvent(w(),&e); }; send(QEvent::MouseButtonPress,p); for(int k=1;k<=10;k++) send(QEvent::MouseMove,p+QPointF(dx*k/10,dy*k/10)); send(QEvent::MouseButtonRelease,p+QPointF(dx,dy)); return true; }
  Q_INVOKABLE QObject* item(const QString&n){ auto i=find(w()->contentItem(),n); return i?i:find(w()->contentItem(),n,true); }
  Q_INVOKABLE void hover(const QString&n,double fx,double fy){ auto i=find(w()->contentItem(),n); if(!i) return; for(int k:{3,0}){ QPointF p=i->mapToScene(QPointF(i->width()*fx+k,i->height()*fy)); QMouseEvent e(QEvent::MouseMove,p,p,p,Qt::NoButton,Qt::NoButton,Qt::NoModifier); QCoreApplication::sendEvent(w(),&e); } }
  static int marked(QQuickItem*i){ if(QString::fromLatin1(i->metaObject()->className()).startsWith("MenuItemSelectStyleButton")&&i->property("mChecked").toInt()) return i->property("mIndex").toInt(); for(auto k:i->childItems()){ int r=marked(k); if(r>=0) return r; } return -1; }
  Q_INVOKABLE int menuIndex(){ auto r=c->window()->property("contentItem").value<QQuickItem*>(); return r?marked(r):-1; }
  Q_INVOKABLE void resize(int x,int y){ w()->resize(x,y); }
  Q_INVOKABLE void check(const QString&n,bool ok){ qInfo().noquote()<<(ok?"PASS":"FAIL")<<n; } };

int main(int c,char**v){
  QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling); QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps); QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
  QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
  QGuiApplication app(c,v); app.setOrganizationName("jlyemu"); app.setApplicationName("jlyemu"); QString here=app.applicationDirPath();
  QCommandLineParser a; a.addHelpOption();
  QCommandLineOption oD("data","Firmware data folder","dir"),oT("theme","Use this theme folder","dir"),oR("themes","Folder that holds all themes","dir",here+"/themes"),oS("script","Run a QML/JS scenario file","file"),oN("no-panel","Show only the cluster"),oL("log","Log file","file"),oX("trace","Log calls made to the car"),oP("profile","Settings folder","dir",here+"/settings"),oF("start","Show the start screen even when a script or firmware is given");
  a.addOptions({oD,oT,oR,oS,oN,oL,oX,oP,oF}); a.process(app);
  QString profile=QDir(a.value(oP)).absolutePath(); QDir().mkpath(profile);
  g_log=new QFile(a.isSet(oL)?a.value(oL):profile+"/studio.log"); if(!g_log->open(QIODevice::WriteOnly)){ delete g_log; g_log=nullptr; } qInstallMessageHandler(logger); QSettings set(profile+"/studio.ini",QSettings::IniFormat);
  QString data=a.isSet(oD)?QDir(a.value(oD)).absolutePath():here+"/"+set.value("firmware","data-cn").toString(); if(!QFile::exists(data+"/layouts.bin")) data=here+"/data-cn";
  Sim&sim=Sim::self(); sim.trace=a.isSet(oX);
  qmlRegisterType<VehicleEvent>("plugins.VehicleEvent",1,0,"VehicleEvent"); qmlRegisterType<LinkEvent>("plugins.LinkEvent",1,0,"LinkEvent"); qmlRegisterType<QuickDownload>("plugins.QuickDownload",1,0,"QuickDownload"); qmlRegisterType<QmlQmqtt>("QmlQmqtt",1,0,"QmlQmqtt");
  QQmlPrivate::RegisterQmlUnitCacheHook h{0,&lookup}; QQmlPrivate::qmlregister(QQmlPrivate::QmlUnitCacheHookRegistration,&h);
  Theme theme(QDir(a.value(oR)).absolutePath(),a.isSet(oT)?QDir(a.value(oT)).absolutePath():QString(),&set); FirmwareLibrary library(here,&set); FirmwareInspector inspector; Launch launch; std::unique_ptr<Cluster> cluster;
  Updater updater(profile+"/downloads",QDir::cleanPath(here+"/..")); Online online(profile+"/downloads",here); Emu emu; Exporter exporter; Importer importer; importer.baseFile=online.base(); QObject::connect(&online,&Online::ready,&importer,[&]{ importer.baseFile=online.base(); }); QQmlApplicationEngine front,ui; QQmlEngine te;
  auto ctx=[&](QQmlContext*x){ x->setContextProperty("sim",&sim); x->setContextProperty("cluster",cluster.get()); x->setContextProperty("theme",&theme); x->setContextProperty("updater",&updater); x->setContextProperty("online",&online); { auto p=[](const uchar*k,int n){ QString t; for(int i=0;i<n;i++) t+=QChar(k[i]^uchar(0x5B+i*7)); return t; }; static const uchar k[]={22,3,13,21,87,28,252,172,215,244,230}, l[]={51,22,29,0,4,68,170,163,244,243,213,192,218,212,147,167,164,191,246,164,160,184,148,146,106,82,62,114,115,95,0,87,87,55,58,36,50,44,72,31,7,15,229,225,224}; x->setContextProperty("appTag",p(k,11)); x->setContextProperty("appLink",p(l,45)); } x->setContextProperty("exporter",&exporter); x->setContextProperty("emu",&emu); x->setContextProperty("version","Qt " QT_VERSION_STR); x->setContextProperty("importer2",&importer); x->setContextProperty("library",&library); x->setContextProperty("inspector",&inspector); x->setContextProperty("launch",&launch); };
  QQuickWindow*studio=nullptr; int bad=0; // exit code when the emulator can't start
  auto openData=[&](const QString&dir){ cluster.reset(new Cluster(dir,profile)); if(!cluster->openData()){ cluster.reset(); bad=2; return false; } emu.c=cluster.get();
    QObject::connect(&theme,&Theme::needsReload,cluster.get(),&Cluster::reloadSoon); QObject::connect(cluster.get(),&Cluster::firmwareChanged,&library,&FirmwareLibrary::use); ctx(te.rootContext()); return true; };
  // Starts the emulator and editor, or switches the running one to another firmware.
  auto openStudio=[&](const QString&dir)->QString{ const QString e=fw::checkData(dir); if(!e.isEmpty()){ bad=2; return e; }
    if(cluster){ cluster->setFirmware(QFileInfo(dir).fileName()); studio->show(); studio->raise(); studio->requestActivate(); emu.ui=studio; return QString(); }
    if(!openData(dir)) return "This firmware could not be read.";
    ui.setOfflineStoragePath(profile+"/ui"); ctx(ui.rootContext()); ui.addImageProvider("img",new Pictures(false)); ui.addImageProvider("orig",new Pictures(true)); ui.load(QUrl("qrc:/studio/Main.qml")); if(ui.rootObjects().isEmpty()){ bad=4; cluster.reset(); emu.c=nullptr; return "The editor could not start. See studio.log in the settings folder."; }
    emu.ui=studio=qobject_cast<QQuickWindow*>(ui.rootObjects().first()); new Keys(cluster.get(),studio); if(!cluster->load()) bad=3; return QString(); };
  launch.onOpen=[&](const QString&id)->QString{ if(!library.has(id)) return "This firmware is no longer on this computer."; const QString e=openStudio(library.path(id)); if(e.isEmpty()) library.use(id); return e; };
  auto showStart=[&]{ if(front.rootObjects().isEmpty()){ ctx(front.rootContext()); front.load(QUrl("qrc:/studio/StartScreen.qml")); } if(front.rootObjects().isEmpty()) return false; emu.ui=qobject_cast<QQuickWindow*>(front.rootObjects().first()); return true; };
  launch.onStart=[&]{ if(showStart()) emit launch.shown(); };
  ctx(te.rootContext());
  if(!a.isSet(oN)&&!a.isSet(oS)) updater.check();      // test scripts ask for it themselves
  if(a.isSet(oN)){ if(!openData(data)){ qCritical()<<"Firmware data missing in"<<data; return bad; } if(!cluster->load()) return 3; }
  else if(a.isSet(oF)||!(a.isSet(oD)||a.isSet(oS))){ if(!showStart()) return 4; }
  else { const QString e=openStudio(data); if(!e.isEmpty()){ qCritical().noquote()<<e<<data; return bad; } if(bad&&a.isSet(oS)) return bad; }
  if(a.isSet(oS)){ auto*cmp=new QQmlComponent(&te,QUrl::fromLocalFile(QFileInfo(a.value(oS)).absoluteFilePath())); if(!cmp->create()){ qCritical().noquote()<<cmp->errorString(); return 5; } }
  int r=app.exec(); if(cluster) cluster->unload(); return r;
}
#include "main.moc"
