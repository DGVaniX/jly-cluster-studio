#pragma once
#include "engine.h"
#include "firmware.h"
// The user's theme: a folder holding only the files that differ from the firmware.
// Paths are relative, e.g. "T507/images/bmw/ui1/mask.png" or "etc/images/alarm/9.png".
class Theme : public QObject { Q_OBJECT
  Q_PROPERTY(QString name READ name NOTIFY listChanged) Q_PROPERTY(QStringList names READ names NOTIFY listChanged)
  Q_PROPERTY(int revision READ revision NOTIFY changed) Q_PROPERTY(int changedCount READ changedCount NOTIFY changed)
  Q_PROPERTY(int mode READ mode WRITE setMode NOTIFY modeChanged)
  Q_PROPERTY(QString undoLabel READ undoLabel NOTIFY changed) Q_PROPERTY(QString redoLabel READ redoLabel NOTIFY changed)
  Q_PROPERTY(bool overlay READ overlay NOTIFY changed)
  Q_PROPERTY(bool showingOriginal READ showingOriginal WRITE showOriginal NOTIFY changed)
  struct Step { QString label; QMap<QString,QByteArray> before; };
  QList<Step> m_redo; QString m_shown; QList<QPair<QString,QImage>> m_sheet; // m_shown: the theme folder while the original look is shown
  QString m_root; QSettings* m_set; int m_rev=0; QList<Step> m_undo; QFileSystemWatcher* m_watch=nullptr; QTimer m_ext; int m_mode=0; QHash<int,QSet<QString>> m_used; QString m_seen;
public:
  Theme(const QString&root,const QString&fixed,QSettings*s):m_root(root),m_set(s){
    m_ext.setSingleShot(true); m_ext.setInterval(400); connect(&m_ext,&QTimer::timeout,this,[this]{ if(seen()!=m_seen) bump(); else watch(); });
    if(!fixed.isEmpty()){ g_theme=fixed; } else { QDir().mkpath(m_root); if(names().isEmpty()) QDir(m_root).mkdir("My theme"); QString n=s->value("theme").toString(); g_theme=m_root+"/"+(names().contains(n)?n:names().first()); }
    tidyCars(); writeHelper(); watch(); }
  QString name()const{ return QFileInfo(m_shown.isEmpty()?g_theme:m_shown).fileName(); }
  // ---- before and after: an empty folder stands in for the theme, so nothing of it is touched
  bool showingOriginal()const{ return !m_shown.isEmpty(); }
  void showOriginal(bool on){ if(on==showingOriginal()) return; if(on){ const QString d=QDir::tempPath()+"/clusterstudio-original-"+QString::number(QCoreApplication::applicationPid()); QDir(d).removeRecursively(); QDir().mkpath(d); m_shown=g_theme; g_theme=d; } else { unwatch(); QDir(g_theme).removeRecursively(); g_theme=m_shown; m_shown.clear(); } bump(); }
  // ---- one file to share or back up
  static QString tool(const QStringList&a){ const QString py=fw::python(),t=fw::root()+"/importer/theme_tools.py"; if(py.isEmpty()||!QFile::exists(t)) return "The theme tool is missing from this copy of the app."; QProcess p; p.setProcessChannelMode(QProcess::MergedChannels); p.start(py,QStringList{"-I",t}+a); if(!p.waitForFinished(60000)) return "That took too long."; const QString out=QString::fromLocal8Bit(p.readAll()).trimmed(); return p.exitCode()||p.exitStatus()!=QProcess::NormalExit?(out.isEmpty()?QString("That did not work."):out.section('\n',-1)):QString(); }
  Q_INVOKABLE QString exportTheme(const QUrl&to){ return tool({"export",g_theme,to.toLocalFile()}); }
  Q_INVOKABLE QString importTheme(const QUrl&from){ QString base=QFileInfo(from.toLocalFile()).completeBaseName().replace(QRegularExpression("[^\\w .()-]"),"").trimmed().left(36); if(base.isEmpty()||!validName(base)&&!names().contains(base,Qt::CaseInsensitive)) base="Imported theme"; QString n=base; for(int k=2;names().contains(n,Qt::CaseInsensitive);k++) n=base+" "+QString::number(k); const QString e=tool({"import",from.toLocalFile(),m_root+"/"+n}); if(e.isEmpty()) select(n); return e; }
  // ---- fonts: a file in the theme's fonts folder stands in for the firmware's file of the same name
  static QString fontDir(){ return QFileInfo(g_etc).path()+"/fonts"; }
  Q_INVOKABLE QVariantList fonts()const{ QVariantList l; for(auto&n:QDir(fontDir()).entryList(QDir::Files,QDir::Name)) l<<QVariantMap{{"name",n},{"changed",has("fonts/"+n)}}; return l; }
  Q_INVOKABLE QString replaceFont(const QString&n,const QUrl&file){ if(!QDir(fontDir()).entryList(QDir::Files).contains(n)) return "That font is not part of this firmware."; const QString tmp=QDir::tempPath()+"/clusterstudio-font.bin"; const QString e=tool({"font",file.toLocalFile(),fontDir()+"/"+n,tmp}); if(!e.isEmpty()) return e; QFile f(tmp); if(!f.open(QIODevice::ReadOnly)) return "That font could not be read."; const QByteArray b=f.readAll(); f.close(); QFile::remove(tmp); step("Replace font "+n,{"fonts/"+n}); if(!write("fonts/"+n,b)) return "The font could not be saved."; done(); return QString(); }
  Q_INVOKABLE void resetFont(const QString&n){ if(!has("fonts/"+n)) return; step("Reset font "+n,{"fonts/"+n}); QFile::remove(g_theme+"/fonts/"+n); done(); }
  // ---- what in this theme may not suit the firmware that is open. Returns [{file, text}].
  Q_INVOKABLE QVariantList check()const{ QVariantList out; auto say=[&](const QString&f,const QString&t){ out<<QVariantMap{{"file",f},{"text",t}}; };
    const bool sixBuiltIn=!g_pack.list("T507/images/bmw/6wb/",{".png"}).isEmpty(); int sixFiles=0; QStringList l=files(); l.sort();
    for(auto&f:l){ if(f=="theme.json"||f=="common/Debug.qml"||f=="T507/bmw/studio/Style.qml"||f.startsWith("T507/images/studio/")||f.startsWith("etc/images/vehicles/custom/")) continue;
      if(f.contains("/bmw/6wb/")){ sixFiles++; continue; }
      if(f.startsWith("fonts/")){ if(!QFile::exists(fontDir()+"/"+f.mid(6))) say(f,"This firmware has no font of that name, so it is not used."); continue; }
      if(f.endsWith(".png")||f.endsWith(".jpg")||f.endsWith(".jpeg")){ const QByteArray o=original(f); if(o.isEmpty()){ say(f,"This picture is not in this firmware, so it is not used."); continue; } const QSize a=QImage::fromData(o).size(),b=QImage::fromData(current(f)).size(); if(a!=b) say(f,QString("Size is %1 x %2, this firmware expects %3 x %4.").arg(b.width()).arg(b.height()).arg(a.width()).arg(a.height())); continue; }
      if(f.endsWith(".qml")||f.endsWith(".js")){ QFile q(g_etc+"/"+f); const QByteArray own=q.open(QIODevice::ReadOnly)?q.readAll().replace("\r\n","\n"):QByteArray(); const QByteArray mine=current(f).replace("\r\n","\n");
        bool automatic=false; for(auto&k:sixAdditions()) if(k.first==f&&mine.contains(k.second)){ QByteArray base=mine; base.replace(k.second,""); QDir all(QFileInfo(QFileInfo(g_etc).path()).path()); for(auto&n:all.entryList({"data-*"},QDir::Dirs)){ QFile x(all.filePath(n)+"/etc/"+f); if(x.open(QIODevice::ReadOnly)&&x.readAll().replace("\r\n","\n")==base) automatic=true; } }
        if(!automatic&&own!=mine) say(f,own.isEmpty()&&g_pack.at.constFind(f)==g_pack.at.constEnd()?"This firmware has no file of that name.":"Replaces this firmware's file with your copy. If it was made from another version it can cause errors."); } }
    if(sixFiles&&sixBuiltIn) say("6WB style","This firmware has 6WB built in. The theme's copy is shown instead of it.");
    return out; }
  // ---- one picture of every style in every drive mode
  Q_INVOKABLE void sheetClear(){ m_sheet.clear(); }
  Q_INVOKABLE void sheetAdd(const QString&label,const QImage&i){ m_sheet<<qMakePair(label,i); }
  Q_INVOKABLE bool sheetSave(const QUrl&to){ if(m_sheet.isEmpty()) return false; const int w=480,h=180,t=24,cols=3; QImage o(cols*w,((m_sheet.size()+cols-1)/cols)*(h+t),QImage::Format_RGB32); o.fill(QColor("#0d0f13")); QPainter p(&o); p.setPen(QColor("#eceef2")); QFont f("Segoe UI"); f.setPixelSize(14); p.setFont(f);
    for(int k=0;k<m_sheet.size();k++){ const int x=k%cols*w,y=k/cols*(h+t); p.drawText(x+8,y+17,m_sheet[k].first); p.fillRect(x,y+t,w-2,h,Qt::black); p.drawImage(QRect(x,y+t,w-2,h),m_sheet[k].second); } p.end(); return o.save(to.toLocalFile(),"PNG"); }
  // ---- hue, saturation and brightness of a whole set
  Q_INVOKABLE int adjust(const QStringList&prefixes,double hue,double sat,double val){ if(hue==0&&sat==1&&val==1) return 0; QStringList l; for(auto&p:paths(prefixes)) if(!hidden(p)) l<<p; const int md=m_mode;
    std::vector<std::future<QByteArray>> jobs; for(auto&p:l) jobs.push_back(std::async(std::launch::async,[p,md,hue,sat,val]{ QImage i=QImage::fromData(view(p,md)).convertToFormat(QImage::Format_ARGB32); if(i.isNull()) return QByteArray(); bool any=false;
      for(int y=0;y<i.height();y++){ auto r=(QRgb*)i.scanLine(y); for(int x=0;x<i.width();x++){ const int a=qAlpha(r[x]); if(!a) continue; float h,s,v; hsv(r[x],h,s,v); const QRgb n=rgb(h+float(hue),qMin(1.f,s*float(sat)),qMin(1.f,v*float(val)),a); if(n!=r[x]){ r[x]=n; any=true; } } } return any?png(i):QByteArray(); }));
    QMap<QString,QByteArray> res; for(int i=0;i<l.size();i++){ auto b=jobs[size_t(i)].get(); if(!b.isEmpty()) res[dest(l[i])]=b; }
    if(res.isEmpty()) return 0; step("Adjust colours",res.keys()); for(auto i=res.begin();i!=res.end();++i) write(i.key(),i.value()); done(); return res.size(); }
  QString redoLabel()const{ return m_redo.isEmpty()?QString():m_redo.last().label; }
  Q_INVOKABLE void redo(){ if(m_redo.isEmpty()) return; auto s=m_redo.takeLast(); m_undo<<snapshot(s); apply(s); }
  QStringList names()const{ return QDir(m_root).entryList(QDir::Dirs|QDir::NoDotAndDotDot,QDir::Name|QDir::IgnoreCase); }
  int revision()const{ return m_rev; }
  QStringList files()const{ QStringList l; QDirIterator i(g_theme,QDir::Files,QDirIterator::Subdirectories); while(i.hasNext()) l<<QDir(g_theme).relativeFilePath(i.next()); return l; }
  int changedCount()const{ auto l=files(); for(auto k:{"common/Debug.qml","T507/bmw/studio/Style.qml","T507/images/studio/menu.png"}) l.removeAll(k); if(hasSix()){ QStringList k; for(auto&f:l) if(!f.contains("/bmw/6wb/")&&f!="common/Global.qml"&&f!="common/Translation.qml") k<<f; l=k; } if(config().trimmed().size()<3) l.removeAll("theme.json"); return l.size(); }
  QString undoLabel()const{ return m_undo.isEmpty()?QString():m_undo.last().label; }
  static bool safe(const QString&p){ return !p.contains("..")&&(p.startsWith("T507/")||p.startsWith("etc/images/")); }
  static bool layout(const QString&p){ return !p.contains("..")&&p.endsWith(".qml")&&(p.startsWith("T507/")||p.startsWith("common/")); }
  static bool has(const QString&p){ return QFileInfo(g_theme+"/"+p).isFile(); }
  static QString plain(const QString&p){ static const QRegularExpression re("/images/mode/\\d+/"); QString q=p; return q.replace(re,"/images/"); }
  static QString inMode(const QString&p,int m){ return m?QString(p).replace("/images/",QString("/images/mode/%1/").arg(m)):p; }
  static QByteArray original(const QString&q){ const QString p=plain(q); if(!p.startsWith("etc/")) return g_pack.read(p); QFile f(g_etc+p.mid(3)); return f.open(QIODevice::ReadOnly)?f.readAll():QByteArray(); }
  static QByteArray view(const QString&p,int m){ return m&&has(inMode(p,m))?current(inMode(p,m)):current(p); }
  static QByteArray current(const QString&p){ QFile f(g_theme+"/"+p); return f.open(QIODevice::ReadOnly)?f.readAll():original(p); }

  // ---- headlights on: mode 100 holds pictures used only then, and one overlay picture can add new things
  static constexpr int Lights=100;
  static QString overlayFile(){ return "T507/images/studio/headlights.png"; }
  bool overlay()const{ return has(overlayFile()); }
  Q_INVOKABLE QString setOverlay(const QUrl&file){ const QImage in=open(file); if(in.isNull()) return "That file isn't a picture I can open."; step("Headlights overlay",{overlayFile()}); return store(overlayFile(),fit(in,QSize(1920,720)))?QString():QString("The picture could not be saved."); }
  Q_INVOKABLE void removeOverlay(){ if(!overlay()) return; step("Remove headlights overlay",{overlayFile()}); QFile::remove(g_theme+"/"+overlayFile()); done(); }
  // ---- drive modes. 0 edits a picture for every mode; otherwise pictures shared between modes get their own copy.
  int mode()const{ return m_mode; } void setMode(int m){ if(m==m_mode) return; m_mode=m; emit modeChanged(); }
  static QString bare(const QString&p){ int i=p.lastIndexOf('.'); return i>p.lastIndexOf('/')?p.left(i):p; }
  Q_INVOKABLE void setUsed(int m,const QString&json){ QSet<QString> k; for(auto v:QJsonDocument::fromJson(json.toUtf8()).array()) k<<v.toString(); m_used[m]=k; emit modeChanged(); }
  Q_INVOKABLE bool knowsModes()const{ return m_used.size()>=3; } Q_INVOKABLE void forgetModes(){ m_used.clear(); }
  bool usedIn(const QString&p,int m)const{ return m_used.value(m).contains(bare(p)); }
  bool known(const QString&p)const{ for(auto&u:m_used) if(u.contains(bare(p))) return true; return false; }
  // A picture that this style only shows in other modes
  bool hidden(const QString&p)const{ return m_mode&&m_mode!=Lights&&knowsModes()&&known(p)&&!usedIn(p,m_mode); }
  Q_INVOKABLE bool shared(const QString&p)const{ if(!known(p)) return true; for(auto i=m_used.begin();i!=m_used.end();++i) if(i.key()!=m_mode&&i->contains(bare(p))) return true; return false; }
  QString dest(const QString&p)const{ return m_mode&&(m_mode==Lights||shared(p)||has(inMode(p,m_mode)))?inMode(p,m_mode):p; }
  // ---- positions, cars and colours, kept in theme.json
  Q_INVOKABLE QString config()const{ QFile f(g_theme+"/theme.json"); QByteArray b=f.open(QIODevice::ReadOnly)?f.readAll():QByteArray(); return QJsonDocument::fromJson(b).isObject()?QString::fromUtf8(b):QString("{}"); }
  // The see-through window of phone mirroring. The cluster draws it from these numbers, so no reload is needed.
  // The Studio draws the window live. The car gets ordinary pictures of it, made just before an update is built.
  static QImage windowed(QImage base,const QJsonObject&e){
    base=base.convertToFormat(QImage::Format_ARGB32);
    const double cx=e["x"].toDouble(),cy=e["y"].toDouble(),hw=qMax(1.0,e["w"].toDouble()/2),hh=qMax(1.0,e["h"].toDouble()/2),fade=qMax(1.0,e["fade"].toDouble()),op=qBound(0.0,e["opacity"].toDouble()/100,1.0);
    const bool oval=e["shape"].toInt()==1; const double r=qBound(0.0,e["round"].toDouble()/100,1.0)*qMin(hw,hh);
    for(int y=0;y<base.height();y++){ QRgb*line=reinterpret_cast<QRgb*>(base.scanLine(y));
      for(int x=0;x<base.width();x++){ const double px=x+0.5-cx,py=y+0.5-cy; double d;   // the same sum as the Studio's live drawing
        if(oval){ const double k0=std::hypot(px/hw,py/hh),k1=std::hypot(px/(hw*hw),py/(hh*hh)); d=k1>0?k0*(k0-1)/k1:-qMin(hw,hh); }
        else { const double qx=std::fabs(px)-hw+r,qy=std::fabs(py)-hh+r; d=std::hypot(qMax(qx,0.0),qMax(qy,0.0))+qMin(qMax(qx,qy),0.0)-r; }
        double t=qBound(0.0,0.5-d/(2*fade),1.0); if(t<=0) continue; t=t*t*(3-2*t);
        line[x]=qRgba(qRed(line[x]),qGreen(line[x]),qBlue(line[x]),qRound(qAlpha(line[x])*(1-t*op))); } }
    return base; }
  Q_INVOKABLE bool writeMirrorPictures(){
    writeHelper();      // the newest cluster code goes into the update, whenever the theme was last saved
    write("common/Debug.qml",helperText(helperConfig()).toUtf8());      // also for an unchanged theme: the "Car model" switch is in it
    const auto cfg=QJsonDocument::fromJson(config().toUtf8()).object(); const bool six=cfg["sixReal"].toBool();
    const auto saved=cfg["mirror"].toObject(); bool ok=true;
    auto put=[&](const QString&name,const QImage&i){ QByteArray b; QBuffer buf(&b); buf.open(QIODevice::WriteOnly); ok=i.save(&buf,"PNG")&&write("T507/images/studio/cp/"+name+".png",b)&&ok; };
    for(auto&place:{QString("centre"),QString("dial")}) for(auto&mode:{QString("eco"),QString("comfort"),QString("sport")}){
      if(place=="dial"&&!six) continue;      // the rev counter opening is cut from the 6WB pictures
      if(!six&&place=="centre") continue;     // the 6WB ones; other styles have their own below
      QJsonObject e = place=="dial" ? QJsonObject{{"shape",1},{"x",1417},{"y",360},{"w",516},{"h",516},{"round",100},{"fade",34},{"opacity",100}}
                                    : QJsonObject{{"shape",0},{"x",960},{"y",300},{"w",540},{"h",408},{"round",44},{"fade",48},{"opacity",100}};
      const auto own=saved[place].toObject()[mode].toObject(); for(auto i=own.begin();i!=own.end();++i) e[i.key()]=i.value();
      if(place=="centre"){ QImage black(1920,720,QImage::Format_ARGB32); black.fill(Qt::black); put(mode,windowed(black,e)); continue; }
      const QString bg="T507/images/bmw/6wb/"+mode+"/bg/";
      const QImage day=QImage::fromData(current(bg+"bg.png")); if(day.isNull()) return false; put("dial-"+mode,windowed(day,e));
      const QImage white=QImage::fromData(current(bg+"bg-w.png")); if(!white.isNull()) put("dial-"+mode+"-w",windowed(white,e)); }
    // a custom window in a style other than the 6WB ones: one wall picture for each drive mode
    const auto styles=saved["styles"].toObject();
    for(auto k=styles.begin();k!=styles.end();++k){ if(!k.value().toObject()["on"].toBool()) continue;
      for(auto&mode:{QString("eco"),QString("comfort"),QString("sport")}){
        QJsonObject e{{"shape",0},{"x",960},{"y",360},{"w",1280},{"h",720},{"round",0},{"fade",24},{"opacity",100}};
        const auto own=k.value().toObject()["centre"].toObject()[mode].toObject(); for(auto i=own.begin();i!=own.end();++i) e[i.key()]=i.value();
        QImage black(1920,720,QImage::Format_ARGB32); black.fill(Qt::black); put("s"+k.key()+"-"+mode,windowed(black,e)); } }
    watch(); return ok; }
  Q_INVOKABLE bool saveMirror(const QString&json,const QString&label){
    const auto d=QJsonDocument::fromJson(json.toUtf8()); if(!d.isObject()) return false;
    auto cfg=QJsonDocument::fromJson(config().toUtf8()).object(); if(cfg["mirror"].toObject()==d.object()) return true;
    cfg["mirror"]=d.object(); step(label,{"theme.json"}); bool ok=write("theme.json",QJsonDocument(cfg).toJson(QJsonDocument::Indented)); quiet(); return ok; }
  Q_INVOKABLE bool saveConfig(const QString&json,const QString&label,bool reload){ auto d=QJsonDocument::fromJson(json.toUtf8()); if(!d.isObject()) return false; step(label,{"theme.json"}); bool ok=write("theme.json",d.toJson(QJsonDocument::Indented)); if(reload) bump(); else quiet(); return ok; }
  // The small file that applies all of this inside the cluster. Written only when the theme needs it.
  static QString helperText(const QString&json){ QFile f(":/studio/helper.qml"); if(!f.open(QIODevice::ReadOnly)) return QString(); QString t=QString::fromUtf8(f.readAll()); int a=t.indexOf("/*CONFIG*/"),b=t.indexOf("/*END*/"); return t.left(a)+json+t.mid(b+7); }
  Q_INVOKABLE QString helperConfig()const{ auto o=QJsonDocument::fromJson(config().toUtf8()).object(); QJsonObject modes; QRegularExpression re("^(T507|etc)/images/mode/(\\d+)/(.+)$"); for(auto&f:files()){ auto m=re.match(f); if(!m.hasMatch()) continue; auto l=modes[m.captured(2)].toArray(); l.append(bare(m.captured(1)+"/images/"+m.captured(3))); modes[m.captured(2)]=l; } if(!modes.isEmpty()) o["modes"]=modes; if(has(overlayFile())) o["overlay"]=true; return QString::fromUtf8(QJsonDocument(o).toJson(QJsonDocument::Compact)); }
  void writeHelper(){ QString c=helperConfig(),f="common/Debug.qml"; if(c=="{}"){ QFile::remove(g_theme+"/"+f); return; } write(f,helperText(c).toUtf8()); bool st=!QJsonDocument::fromJson(config().toUtf8()).object()["styles"].toArray().isEmpty();
    for(auto&k:{QPair<QString,QString>{":/studio/style.qml","T507/bmw/studio/Style.qml"},{":/studio/menu.png","T507/images/studio/menu.png"}}){ if(!st){ QFile::remove(g_theme+"/"+k.second); continue; } QFile q(k.first); if(q.open(QIODevice::ReadOnly)) write(k.second,q.readAll()); } }
  // A full-screen picture behind an added style, cropped to fill the screen
  Q_INVOKABLE QVariantMap addBackground(const QString&id,const QUrl&file){ if(!goodId(id)) return {{"error","Internal name problem."}}; QImage i=open(file); if(i.isNull()) return {{"error","That file isn't a picture I can open."}}; i=i.scaled(1920,720,Qt::KeepAspectRatioByExpanding,Qt::SmoothTransformation); i=i.copy((i.width()-1920)/2,(i.height()-720)/2,1920,720); QString p="T507/images/studio/"+newName(id)+".png"; return write(p,png(i.convertToFormat(QImage::Format_RGB32)))?QVariantMap{{"path",p}}:QVariantMap{{"error","The picture could not be saved."}}; }
  // ---- the 6WB look from newer software, as a second version of style 8
  static QString sixSource(){ QDir d(QFileInfo(QFileInfo(g_etc).path()).path()); for(auto&n:d.entryList({"data-*"},QDir::Dirs)){ QFile f(d.filePath(n)+"/layouts.bin"); if(f.open(QIODevice::ReadOnly)&&f.readAll().contains("/T507/bmw/6wb/Dashboard.qml")) return d.filePath(n); } return QString(); }
  Q_INVOKABLE bool canAddSix()const{ return g_pack.list("T507/images/bmw/6wb/",{".png"}).isEmpty()&&!hasSix()&&!sixSource().isEmpty(); }
  Q_INVOKABLE bool hasSix()const{ return has("T507/bmw/6wb/Dashboard.qml.unit"); }
  Q_INVOKABLE QString addSix(){ QString src=sixSource(); if(src.isEmpty()) return "This needs a newer cluster software that has the 6WB style. Import one first."; QMap<QString,QByteArray> out; Pack p; if(!p.open(src+"/images.rcc")) return "The newer software could not be read."; for(auto&f:p.list("T507/images/bmw/6wb/",{".png"})) out[f]=p.read(f);
    for(int i=1;i<=3;i++){ QString f=QString("T507/images/common/gear/%1.png").arg(i); if(original(f).isEmpty()&&!p.read(f).isEmpty()) out[f]=p.read(f); }
    QFile f(src+"/layouts.bin"); f.open(QIODevice::ReadOnly); QDataStream s(&f); s.setByteOrder(QDataStream::LittleEndian); quint32 n; s>>n; for(quint32 i=0;i<n;i++){ quint32 a,b; s>>a; QByteArray path(int(a),0); s.readRawData(path.data(),int(a)); s>>b; if(path.startsWith("/T507/bmw/6wb/")){ QByteArray u(int(b),0); s.readRawData(u.data(),int(b)); out[QString::fromUtf8(path.mid(1))+".unit"]=u; } else s.skipRawData(int(b)); if(s.status()!=QDataStream::Ok) return "The newer software could not be read."; }
    QFile t(src+"/etc/images/style/bmw/6wb/comfort.jpeg"); if(t.open(QIODevice::ReadOnly)) out["etc/images/style/bmw/6wb/comfort.jpeg"]=t.readAll();
    // values the 6WB screens expect from the cluster's shared files
    for(auto&k:sixAdditions()){
      QByteArray c; if(has(k.first)) c=current(k.first); else { QFile q(g_etc+"/"+k.first); if(q.open(QIODevice::ReadOnly)) c=q.readAll(); } if(c.contains("isBmwComfort:")||c.contains("property var mNE:")) continue; int e=c.lastIndexOf('}'); if(e<100) return "The cluster's shared files could not be read."; out[k.first]=c.left(e)+k.second+c.mid(e); }
    QJsonObject o=QJsonDocument::fromJson(config().toUtf8()).object(); o["sixWB"]=true; out["theme.json"]=QJsonDocument(o).toJson(); step("Add 6WB style",out.keys()); for(auto i=out.begin();i!=out.end();++i) if(!write(i.key(),i.value())) return "The files could not be saved."; bump(); return QString(); }
  Q_INVOKABLE void removeSix(){ QStringList l; for(auto&f:files()) if(f.contains("/bmw/6wb/")||f=="common/Global.qml"||f=="common/Translation.qml") l<<f; QJsonObject o=QJsonDocument::fromJson(config().toUtf8()).object(); o.remove("sixWB"); step("Remove 6WB style",l+QStringList{"theme.json"}); for(auto&f:l) QFile::remove(g_theme+"/"+f); write("theme.json",QJsonDocument(o).toJson()); bump(); }
  // ---- car pictures
  static QRect content(const QImage&i){ int l=i.width(),r=-1,t=i.height(),b=-1; for(int y=0;y<i.height();y++){ auto p=(const QRgb*)i.constScanLine(y); for(int x=0;x<i.width();x++) if(qAlpha(p[x])>12){ l=qMin(l,x); r=qMax(r,x); t=qMin(t,y); b=qMax(b,y); } } return r<0?QRect():QRect(QPoint(l,t),QPoint(r,b)); }
  static QImage open(const QUrl&u){ QImageReader r(u.toLocalFile()); r.setAutoTransform(true); QImage i=r.read(); if(i.width()>4096||i.height()>4096) i=i.scaled(4096,4096,Qt::KeepAspectRatio,Qt::SmoothTransformation); return i.convertToFormat(QImage::Format_ARGB32); }
  Q_INVOKABLE bool solid(const QUrl&u)const{ QImage i=open(u); if(i.isNull()) return false; int w=i.width()-1,h=i.height()-1; return qAlpha(i.pixel(0,0))>250&&qAlpha(i.pixel(w,0))>250&&qAlpha(i.pixel(0,h))>250&&qAlpha(i.pixel(w,h))>250; }
  // Makes the plain area connected to the edges transparent.
  static QImage cutOut(QImage i){ int w=i.width(),h=i.height(); QVector<QPoint> st; QImage seen(w,h,QImage::Format_Grayscale8); seen.fill(0); auto near_=[](QRgb a,QRgb b,int t){ return abs(qRed(a)-qRed(b))+abs(qGreen(a)-qGreen(b))+abs(qBlue(a)-qBlue(b))<=t; };
    QRgb c[4]={i.pixel(0,0),i.pixel(w-1,0),i.pixel(0,h-1),i.pixel(w-1,h-1)}; auto bg=[&](QRgb p){ for(auto k:c) if(near_(p,k,42)) return true; return qAlpha(p)<12; };
    auto add=[&](int x,int y){ if(x<0||y<0||x>=w||y>=h||seen.scanLine(y)[x]) return; if(!bg(i.pixel(x,y))) return; seen.scanLine(y)[x]=1; st<<QPoint(x,y); }; for(int x=0;x<w;x++){ add(x,0); add(x,h-1); } for(int y=0;y<h;y++){ add(0,y); add(w-1,y); }
    while(!st.isEmpty()){ QPoint p=st.takeLast(); add(p.x()+1,p.y()); add(p.x()-1,p.y()); add(p.x(),p.y()+1); add(p.x(),p.y()-1); }
    for(int y=0;y<h;y++){ auto l=(QRgb*)i.scanLine(y); for(int x=0;x<w;x++){ if(seen.scanLine(y)[x]){ l[x]=0; continue; } int n=0; for(auto d:{QPoint(1,0),QPoint(-1,0),QPoint(0,1),QPoint(0,-1)}){ int a=x+d.x(),b=y+d.y(); if(a>=0&&b>=0&&a<w&&b<h&&seen.scanLine(b)[a]) n++; } if(n) l[x]=qRgba(qRed(l[x]),qGreen(l[x]),qBlue(l[x]),qAlpha(l[x])*(4-n)/5); } } return i; }
  static QString carDir(const QString&id){ return "etc/images/vehicles/custom/"+id+"/"; }
  static bool goodId(const QString&id){ return QRegularExpression("^[a-z0-9]{1,20}$").match(id).hasMatch(); }
  Q_INVOKABLE QString newName(const QString&prefix)const{ return prefix+QString::number(QDateTime::currentMSecsSinceEpoch()%100000000000,36); }
  // Same canvas and visible size as the picture it stands in for, in proportion, with the wheels on the same line.
  static QImage like(const QImage&car,const QString&refPath){ QImage ref=QImage::fromData(original(refPath)).convertToFormat(QImage::Format_ARGB32); QRect box=ref.isNull()?QRect():content(ref); if(box.width()<40||box.height()<20){ ref=QImage(600,200,QImage::Format_ARGB32); box=QRect(20,10,560,180); }
    QImage k=car.copy(content(car)).scaled(box.size(),Qt::KeepAspectRatio,Qt::SmoothTransformation), o(ref.size(),QImage::Format_ARGB32_Premultiplied); o.fill(Qt::transparent); QPainter p(&o); p.drawImage(box.x()+(box.width()-k.width())/2,box.y()+box.height()-k.height(),k); p.end(); return o.convertToFormat(QImage::Format_ARGB32); }
  Q_INVOKABLE QVariantMap fitCarPicture(const QString&id,const QString&path,const QString&ref){ QImage i=QImage::fromData(current(path)).convertToFormat(QImage::Format_ARGB32); if(!goodId(id)||i.isNull()||content(i).isEmpty()) return {{"error","That picture can't be resized."}}; QString p=carDir(id)+newName("c")+".png"; return write(p,png(like(i,ref)))?QVariantMap{{"path",p}}:QVariantMap{{"error","The picture could not be saved."}}; }
  // Adds a picture of a car, sized like the cluster's own. Returns {path} or {error}.
  Q_INVOKABLE QVariantMap addCarPicture(const QString&id,const QUrl&file,bool cut,const QString&ref){ if(!goodId(id)) return {{"error","Internal name problem."}}; QImage i=open(file); if(i.isNull()) return {{"error","That file isn't a picture I can open."}}; if(cut) i=cutOut(i); QRect r=content(i); if(r.width()<8||r.height()<8) return {{"error","There is nothing visible in that picture."}};
    i=like(i,ref); QString p=carDir(id)+newName("c")+".png"; return write(p,png(i))?QVariantMap{{"path",p}}:QVariantMap{{"error","The picture could not be saved."}}; }
  // Door pictures share one canvas, so an opened door lands exactly where it belongs on the closed car.
  Q_INVOKABLE QVariantMap addDoorBase(const QString&id,const QUrl&file,bool cut){ if(!goodId(id)) return {{"error","Internal name problem."}}; QImage i=open(file); if(i.isNull()) return {{"error","That file isn't a picture I can open."}}; int sw=i.width(),sh=i.height(); if(cut) i=cutOut(i); QRect r=content(i); if(r.isEmpty()) return {{"error","There is nothing visible in that picture."}};
    double k=r.width()>r.height()?qMin(495.0/r.width(),239.0/r.height()):qMin(342.0/r.height(),300.0/r.width()); // as big as the cluster's own diagrams
    QImage o=i.scaled(qMax(1,qRound(sw*k)),qMax(1,qRound(sh*k)),Qt::IgnoreAspectRatio,Qt::SmoothTransformation); if(o.width()>1200||o.height()>1200) return {{"error","The car is too small inside that picture. Crop the empty space and try again."}}; QString p=carDir(id)+newName("d")+".png"; return write(p,png(o))?QVariantMap{{"path",p}}:QVariantMap{{"error","The picture could not be saved."}}; }
  Q_INVOKABLE QVariantMap addDoorPart(const QString&id,const QString&base,const QUrl&file,bool cut){ if(!goodId(id)) return {{"error","Internal name problem."}}; QImage b=QImage::fromData(current(base)).convertToFormat(QImage::Format_ARGB32),i=open(file); if(b.isNull()) return {{"error","Add the picture with all doors closed first."}}; if(i.isNull()) return {{"error","That file isn't a picture I can open."}};
    double ra=double(i.width())/i.height(),rb=double(b.width())/b.height(); if(fabs(ra/rb-1)>.02) return {{"error","This picture has a different shape than the closed-door picture. Both must have the same canvas size."}}; if(cut) i=cutOut(i); i=i.scaled(b.size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation).convertToFormat(QImage::Format_ARGB32);
    // A picture of the whole car with a door open: keep only what differs, so several open doors can be shown together.
    qint64 body=0,same=0; for(int y=0;y<b.height();y++){ auto p=(const QRgb*)b.constScanLine(y),q=(const QRgb*)i.constScanLine(y); for(int x=0;x<b.width();x++) if(qAlpha(p[x])>128){ body++; if(qAlpha(q[x])>128) same++; } } bool whole=body&&same>body*.6;
    if(whole){ QImage k(b.size(),QImage::Format_Grayscale8); k.fill(0); for(int y=0;y<b.height();y++){ auto p=(const QRgb*)b.constScanLine(y),q=(const QRgb*)i.constScanLine(y); for(int x=0;x<b.width();x++){ int d=abs(qRed(p[x])*qAlpha(p[x])-qRed(q[x])*qAlpha(q[x]))/255+abs(qGreen(p[x])*qAlpha(p[x])-qGreen(q[x])*qAlpha(q[x]))/255+abs(qBlue(p[x])*qAlpha(p[x])-qBlue(q[x])*qAlpha(q[x]))/255+abs(qAlpha(p[x])-qAlpha(q[x])); if(d>48) for(int v=-2;v<=2;v++) for(int u=-2;u<=2;u++){ int X=x+u,Y=y+v; if(X>=0&&Y>=0&&X<b.width()&&Y<b.height()) k.scanLine(Y)[X]=1; } } }
      for(int y=0;y<b.height();y++){ auto q=(QRgb*)i.scanLine(y); for(int x=0;x<b.width();x++) if(!k.constScanLine(y)[x]) q[x]=0; } }
    if(content(i).isEmpty()) return {{"error","This picture looks the same as the one with closed doors."}}; QString p=carDir(id)+newName("d")+".png"; return write(p,png(i))?QVariantMap{{"path",p},{"whole",whole}}:QVariantMap{{"error","The picture could not be saved."}}; }
  // One picture for every car and colour that comes with the firmware, used or not.
  Q_INVOKABLE QVariantList builtinCars()const{ QVariantList out; QSet<QString> seen; for(auto&p:paths({"etc/images/vehicles/bmw/anim"})){ QString d=QFileInfo(p).path(); QStringList k=d.mid(d.indexOf("/anim/")+6).split('/'); bool frames=QRegularExpression("^\\d+$").match(QFileInfo(p).completeBaseName()).hasMatch(); if(frames&&seen.contains(d)) continue; seen<<d; QString l=frames?k.mid(qMax(0,k.size()-2)).join(" "):QFileInfo(p).completeBaseName().replace(QRegularExpression("[-_]")," "); l.replace("the",""); out<<QVariantMap{{"path",p},{"name",l.simplified()}}; } return out; }
  // Deletes pictures that no car uses any more. Called when a theme is opened, so Undo keeps working while you edit.
  void tidyCars(){ QString c=config(); for(auto&f:files()) if(f.startsWith("etc/images/vehicles/custom/")&&!c.contains(f)) QFile::remove(g_theme+"/"+f); }

  Q_INVOKABLE bool validName(const QString&n)const{ return QRegularExpression("^\\w[\\w .()-]{0,39}$").match(n).hasMatch()&&!n.endsWith('.')&&!n.endsWith(' ')&&!names().contains(n,Qt::CaseInsensitive); }
  Q_INVOKABLE void select(const QString&n){ if(!names().contains(n)||n==name()) return; g_theme=m_root+"/"+n; m_set->setValue("theme",n); m_undo.clear(); m_redo.clear(); tidyCars(); watch(); emit listChanged(); bump(); }
  Q_INVOKABLE bool create(const QString&n,bool copy){ if(!validName(n)) return false; QString to=m_root+"/"+n; if(!QDir().mkpath(to)) return false;
    if(copy) for(auto&f:files()){ QDir().mkpath(QFileInfo(to+"/"+f).path()); QFile::copy(g_theme+"/"+f,to+"/"+f); } select(n); return true; }
  Q_INVOKABLE bool rename(const QString&n){ if(!validName(n)) return false; unwatch(); bool ok=QDir(m_root).rename(name(),n); if(ok){ g_theme=m_root+"/"+n; m_set->setValue("theme",n); } watch(); emit listChanged(); return ok; }
  Q_INVOKABLE bool remove(){ if(names().size()<2) return false; QString old=g_theme; unwatch(); for(auto&n:names()) if(m_root+"/"+n!=old){ select(n); break; } bool ok=QDir(old).removeRecursively(); emit listChanged(); return ok; }
  Q_INVOKABLE void openFolder(){ QDesktopServices::openUrl(QUrl::fromLocalFile(g_theme)); }

  Q_INVOKABLE QVariantList images(const QStringList&prefixes,bool onlyChanged=false){ QVariantList out;
    for(auto&p:paths(prefixes)){ if(hidden(p)) continue; bool c=has(dest(p)); if(onlyChanged&&!c) continue; out<<QVariantMap{{"path",p},{"name",QFileInfo(p).completeBaseName()},{"changed",c}}; } return out; }
  // Layout files that have readable source in this firmware.
  Q_INVOKABLE QVariantList layouts(const QString&prefix){ QVariantList out; for(auto&p:g_pack.list(prefix+"/",{".qml"})){ if(!g_pack.at[p].second) continue; out<<QVariantMap{{"path",p},{"name",p.mid(prefix.size()+1)},{"changed",has(p)}}; }
    std::sort(out.begin(),out.end(),[](const QVariant&a,const QVariant&b){ return a.toMap()["name"].toString().compare(b.toMap()["name"].toString(),Qt::CaseInsensitive)<0; }); return out; }
  Q_INVOKABLE QVariantMap info(const QString&p){ if(!safe(p)) return {}; auto o=QImage::fromData(original(p)); auto n=QImage::fromData(view(p,m_mode)); return {{"path",p},{"shared",m_mode&&shared(p)},{"changed",has(dest(p))},{"width",o.width()},{"height",o.height()},{"curWidth",n.width()},{"curHeight",n.height()}}; }
  // Returns an empty text on success, otherwise what went wrong. The picture is fitted to the original's size.
  Q_INVOKABLE QString replace(const QString&p,const QUrl&file){ if(!safe(p)) return "This image can't be replaced."; QImageReader r(file.toLocalFile()); r.setAutoTransform(true); QImage in=r.read(); if(in.isNull()) return "That file isn't a picture I can open.";
    QSize s=QImage::fromData(original(p)).size(); if(s.isEmpty()) return "The original image is missing."; step("Replace "+QFileInfo(p).fileName(),{dest(p)});
    return store(dest(p),fit(in,s))?QString():QString("The image could not be saved."); }
  Q_INVOKABLE void edit(const QString&p){ if(!safe(p)&&!layout(p)) return; QString d=layout(p)?p:dest(p); if(!has(d)){ step("Edit "+QFileInfo(p).fileName(),{d}); write(d,current(p)); done(); } QDesktopServices::openUrl(QUrl::fromLocalFile(g_theme+"/"+d)); }
  Q_INVOKABLE bool exportImage(const QString&p,const QUrl&to){ QFile f(to.toLocalFile()); return f.open(QIODevice::WriteOnly)&&f.write(view(p,m_mode))>0; }
  Q_INVOKABLE void reset(const QStringList&l){ QStringList k; QString six; for(auto&q:l){ if(q.startsWith("T507/images/bmw/6wb/")&&hasSix()&&g_pack.read(plain(q)).isEmpty()&&!has(inMode(q,m_mode?m_mode:-1))){ six="x"; continue; } QString p=layout(q)?q:dest(q); if((safe(p)||layout(p))&&has(p)) k<<p; } if(k.isEmpty()) return; step(k.size()==1?"Reset "+QFileInfo(k[0]).fileName():QString("Reset %1 images").arg(k.size()),k); for(auto&p:k) QFile::remove(g_theme+"/"+p); done(); }
  Q_INVOKABLE void resetAll(const QStringList&prefixes){ QStringList l; for(auto&p:paths(prefixes)) if(!hidden(p)) l<<p; reset(l); }
  Q_INVOKABLE void undo(){ if(m_undo.isEmpty()) return; auto s=m_undo.takeLast(); m_redo<<snapshot(s); apply(s); }

  // The main colours in a set of images, strongest first.
  Q_INVOKABLE QVariantList palette(const QStringList&prefixes){ double w[72]={},rs[72]={},gs[72]={},bs[72]={},tot=0;
    for(auto&p:paths(prefixes)){ if(hidden(p)) continue; QImage i=QImage::fromData(view(p,m_mode)).convertToFormat(QImage::Format_ARGB32); int st=qMax(1,qMax(i.width(),i.height())/120);
      for(int y=0;y<i.height();y+=st){ auto l=(const QRgb*)i.constScanLine(y); for(int x=0;x<i.width();x+=st){ QRgb c=l[x]; if(qAlpha(c)<40) continue; float h,s,v; hsv(c,h,s,v); if(s<.3f||v<.25f) continue; double k=s*v*qAlpha(c)/255.*st*st; int b=int(h/5)%72; w[b]+=k; rs[b]+=k*qRed(c); gs[b]+=k*qGreen(c); bs[b]+=k*qBlue(c); tot+=k; } } }
    QVariantList out; while(out.size()<6&&tot>0){ int m=int(std::max_element(w,w+72)-w); if(w[m]<=0) break; double sw=0,r=0,g=0,b=0; for(int d=-2;d<=2;d++){ int j=(m+d+72)%72; sw+=w[j]; r+=rs[j]; g+=gs[j]; b+=bs[j]; w[j]=0; } if(sw<tot*.03) break; bool near_=false; for(auto&o:out){ double dh=fabs(fmod(o.toMap()["hue"].toDouble()-(m*5+2.5)+540,360)-180); if(dh<14) near_=true; } if(near_) continue;
      QColor c(qMin(255,int(r/sw)),qMin(255,int(g/sw)),qMin(255,int(b/sw))); float mx=qMax(1,qMax(c.red(),qMax(c.green(),c.blue())))/255.f; out<<QVariantMap{{"hue",m*5+2.5},{"color",QColor(qMin(255,int(c.red()/mx)),qMin(255,int(c.green()/mx)),qMin(255,int(c.blue()/mx)))},{"share",sw/tot}}; }
    return out; }
  // Changes one colour (and its shades) to another in every image of the set. Returns the number of images changed.
  Q_INVOKABLE int recolour(const QStringList&prefixes,double fromHue,const QColor&to){ QStringList l; for(auto&p:paths(prefixes)) if(!hidden(p)) l<<p; const int md=m_mode; float th=to.hsvHueF()<0?0:to.hsvHueF()*360, ts=to.hsvSaturationF(), tv=to.valueF();
    std::vector<std::future<QByteArray>> jobs; for(auto&p:l) jobs.push_back(std::async(std::launch::async,[p,md,fromHue,th,ts,tv]{ return shift(view(p,md),float(fromHue),th,ts,tv); }));
    QMap<QString,QByteArray> res; for(int i=0;i<l.size();i++){ auto b=jobs[size_t(i)].get(); if(!b.isEmpty()) res[dest(l[i])]=b; }
    if(res.isEmpty()) return 0; step("Colour change",res.keys()); for(auto i=res.begin();i!=res.end();++i) write(i.key(),i.value()); done(); return res.size(); }
signals: void changed(); void needsReload(); void listChanged(); void modeChanged();
private:
  static void hsv(QRgb c,float&h,float&s,float&v){ float r=qRed(c)/255.f,g=qGreen(c)/255.f,b=qBlue(c)/255.f,M=qMax(r,qMax(g,b)),m=qMin(r,qMin(g,b)),d=M-m; v=M; s=M>0?d/M:0; if(d<=0){ h=0; return; } h=M==r?(g-b)/d:M==g?2+(b-r)/d:4+(r-g)/d; h*=60; if(h<0) h+=360; }
  static QRgb rgb(float h,float s,float v,int a){ h=fmodf(h+720,360)/60; int i=int(h); float f=h-i,p=v*(1-s),q=v*(1-s*f),t=v*(1-s*(1-f)),r,g,b; switch(i){case 0:r=v;g=t;b=p;break;case 1:r=q;g=v;b=p;break;case 2:r=p;g=v;b=t;break;case 3:r=p;g=q;b=v;break;case 4:r=t;g=p;b=v;break;default:r=v;g=p;b=q;} return qRgba(qRound(r*255),qRound(g*255),qRound(b*255),a); }
  static QByteArray shift(const QByteArray&in,float from,float th,float ts,float tv){ QImage i=QImage::fromData(in).convertToFormat(QImage::Format_ARGB32); qint64 hit=0;
    // An image that mainly uses this colour changes with all its shades. One that mainly uses a similar colour (red beside orange) is left alone.
    double w[72]={}; for(int y=0;y<i.height();y+=3){ auto l=(const QRgb*)i.constScanLine(y); for(int x=0;x<i.width();x+=3){ float h,s,v; hsv(l[x],h,s,v); if(s>.3f&&v>.2f) w[int(h/5)%72]+=s*v*qAlpha(l[x]); } }
    int m=int(std::max_element(w,w+72)-w); float off=w[m]>0?fabsf(fmodf(m*5+2.5f-from+540,360)-180):180, tol=off<=11?32:14; if(off>11&&off<35) return QByteArray();
    for(int y=0;y<i.height();y++){ auto l=(QRgb*)i.scanLine(y); for(int x=0;x<i.width();x++){ int a=qAlpha(l[x]); if(!a) continue; float h,s,v; hsv(l[x],h,s,v); if(s<.08f) continue; float d=fmodf(h-from+540,360)-180; if(fabsf(d)>tol) continue; l[x]=rgb(th+d*.5f,qMin(1.f,s*ts),v*tv,a); if(a>20&&s>.25f&&v>.15f) hit++; } }
    if(hit<12) return QByteArray(); return png(i); }
  static QByteArray png(const QImage&i){ QByteArray b; QBuffer f(&b); f.open(QIODevice::WriteOnly); i.save(&f,"PNG"); return b; }
  static QImage fit(const QImage&in,QSize s){ if(in.size()==s) return in.convertToFormat(QImage::Format_ARGB32); QImage o(s,QImage::Format_ARGB32_Premultiplied); o.fill(Qt::transparent); QPainter p(&o); QImage k=in.scaled(s,Qt::KeepAspectRatio,Qt::SmoothTransformation); p.drawImage((s.width()-k.width())/2,(s.height()-k.height())/2,k); p.end(); return o.convertToFormat(QImage::Format_ARGB32); }
  QStringList paths(const QStringList&prefixes)const{ QStringList out; for(auto&pre:prefixes){ if(pre=="T507/images/bmw/6wb"&&hasSix()){ for(auto&f:files()) if(f.startsWith(pre+"/")) out<<f; continue; } if(!safe(pre+"/")) continue; if(!pre.startsWith("etc/")){ out+=g_pack.list(pre+"/",{".png",".jpg",".jpeg"}); continue; } QString base=QFileInfo(g_etc).path(); QDirIterator i(base+"/"+pre,{"*.png","*.jpg","*.jpeg"},QDir::Files,QDirIterator::Subdirectories); while(i.hasNext()) out<<i.next().mid(base.size()+1); }
    QCollator c; c.setNumericMode(true); std::sort(out.begin(),out.end(),[&](const QString&a,const QString&b){ return c.compare(a,b)<0; }); return out; }
  static QByteArray file(const QString&p){ QFile f(g_theme+"/"+p); if(!f.open(QIODevice::ReadOnly)) return QByteArray(); QByteArray b=f.readAll(); return b.isNull()?QByteArray(""):b; } // null: the theme has no such file
  Step snapshot(const Step&of)const{ Step s{of.label,{}}; for(auto&p:of.before.keys()) s.before[p]=file(p); return s; }
  void apply(const Step&s){ for(auto i=s.before.begin();i!=s.before.end();++i) if(i.value().isNull()) QFile::remove(g_theme+"/"+i.key()); else write(i.key(),i.value()); done(); }
  void step(const QString&label,const QStringList&l){ Step s{label,{}}; for(auto&p:l) s.before[p]=file(p); m_undo<<s; m_redo.clear(); if(m_undo.size()>30) m_undo.removeFirst(); }
  bool write(const QString&p,const QByteArray&b){ QString f=g_theme+"/"+p; { QFile had(f); if(had.open(QIODevice::ReadOnly)&&had.size()==b.size()&&had.readAll()==b) return true; } QDir().mkpath(QFileInfo(f).path()); QSaveFile o(f); return o.open(QIODevice::WriteOnly)&&o.write(b)==b.size()&&o.commit(); }
  bool store(const QString&p,const QImage&i){ bool ok; if(p.endsWith(".png")) ok=write(p,png(i)); else { QByteArray b; QBuffer f(&b); f.open(QIODevice::WriteOnly); i.convertToFormat(QImage::Format_RGB32).save(&f,"JPG",95); ok=write(p,b); } done(); return ok; }
  void done(){ bump(); }
  void bump(){ m_rev++; writeHelper(); watch(); emit changed(); emit needsReload(); }
  void quiet(){ writeHelper(); watch(); emit changed(); }
  void unwatch(){ delete m_watch; m_watch=nullptr; }
  // Notices edits made in another program, such as Photoshop or Paint.
  // What a person could have changed. The app's own helper files are left out: another open copy rewrites them.
  QString seen()const{ QStringList l; QDirIterator i(g_theme,QDir::Files,QDirIterator::Subdirectories); while(i.hasNext()){ i.next(); const QString r=QDir(g_theme).relativeFilePath(i.filePath()); if(r=="common/Debug.qml"||r=="T507/bmw/studio/Style.qml"||r=="T507/images/studio/menu.png") continue; l<<r+"|"+QString::number(i.fileInfo().size())+"|"+QString::number(i.fileInfo().lastModified().toMSecsSinceEpoch()); } l.sort(); return l.join("\n"); }
  void watch(){ m_seen=seen(); unwatch(); if(!QFileInfo(g_theme).isDir()) return; m_watch=new QFileSystemWatcher(this); QStringList l{g_theme}; QDirIterator i(g_theme,QDir::AllEntries|QDir::NoDotAndDotDot,QDirIterator::Subdirectories); while(i.hasNext()) l<<i.next(); m_watch->addPaths(l);
    connect(m_watch,&QFileSystemWatcher::fileChanged,this,[this]{ m_ext.start(); }); connect(m_watch,&QFileSystemWatcher::directoryChanged,this,[this]{ m_ext.start(); }); }
};
// image://img/<path>?<revision> shows the theme's version, image://orig/<path> the firmware's own.
struct Pictures : QQuickImageProvider { bool orig; Pictures(bool o):QQuickImageProvider(QQuickImageProvider::Image),orig(o){}
  QImage requestImage(const QString&id,QSize*size,const QSize&req) override { QString p=id.section('?',0,0); int m=id.section("m=",1).toInt(); QImage i=QImage::fromData(orig?Theme::original(p):Theme::view(p,m)); if(i.isNull()){ i=QImage(1,1,QImage::Format_ARGB32); i.fill(0); } if(size)*size=i.size(); if(req.isValid()&&!i.isNull()&&(i.width()>req.width()||i.height()>req.height())) i=i.scaled(req,Qt::KeepAspectRatio,Qt::SmoothTransformation); return i; } };
