#pragma once
// The maker's listing of the newest BMW cluster software. Only asked for by the start screen; nothing about the user is sent.
// The newest file is a partial update, so the first time the maker's full one is fetched too and the import takes from it
// what the newest leaves out. The full file's checksum is fixed here.
#include <QtNetwork>
class Online : public QObject { Q_OBJECT
  Q_PROPERTY(QString state READ state NOTIFY changed) Q_PROPERTY(QString text READ text NOTIFY changed) Q_PROPERTY(double progress READ progress NOTIFY changed)
public:
  Online(const QString&folder,const QString&app):m_folder(folder),m_home(app){}
  // the full update, when it has been fetched: passed to every import
  QString base()const{ const QString p=m_folder+"/"+fullName(); return QFile::exists(p)?p:QString(); }
  static QString fullName(){ return "JLY_Dash-BMW-T507-GW-20251021.161726-adbon-r38578.zip"; }
  QString state()const{ return m_state; } QString text()const{ return m_text; } double progress()const{ return m_progress; }
  Q_INVOKABLE void check(){ if(m_state=="checking"||m_state=="downloading") return; set("checking","Looking for the latest version…");
    QNetworkReply*r=get(QUrl("http://api.sntron.cn/download/t5q/JLY_Dash/bmw/GW/bmw.json"));
    connect(r,&QNetworkReply::finished,this,[this,r]{ r->deleteLater();
      const auto o=r->error()?QJsonObject():QJsonDocument::fromJson(r->read(65536)).object();
      m_url=QUrl(o["url"].toString()); m_md5=o["md5sum"].toString().toLower().toLatin1();
      // only a BMW zip from the same server is accepted
      if(o["model"].toString()!="BMW"||m_url.scheme()!="http"||m_url.host()!="api.sntron.cn"||!m_url.fileName().endsWith(".zip")||m_md5.size()!=32) return set("error","The latest version could not be checked. You can still choose a file yourself.");
      const auto build=QRegularExpression("-(r\\d+)\\.zip$").match(m_url.fileName()).captured(1);
      const auto day=QDate::fromString(o["date"].toString().left(8),"yyyyMMdd");
      set("ok",QStringList{build,day.isValid()?QLocale::c().toString(day,"d MMM yyyy"):QString(),o["size"].toString()}.filter(QRegularExpression(".")).join("  ·  ")); }); }
  Q_INVOKABLE void download(){ if(m_state!="ok"&&m_state!="failed") return;
    QDir().mkpath(m_folder); const QString label=m_text;
    if(!haveFull()) return fetch(QUrl("http://api.sntron.cn/download/t5q/"+fullName()),"01f6d2112f0e618f07a547f9d5fdeb78",label,"Step 1 of 2: the full update (93 MB, once)",[this,label]{ latest(label,"Step 2 of 2: the latest version"); });
    latest(label,"Downloading"); }
signals: void changed(); void ready(const QUrl&file); void problem(const QString&text);
private:
  // already loaded firmware that has all the pictures will do just as well
  bool haveFull()const{ if(!base().isEmpty()) return true; for(auto&d:QDir(m_home).entryList({"data-*"},QDir::Dirs)) if(QDir(m_home+"/"+d+"/etc/images/alarm").exists()) return true; return false; }
  void latest(const QString&label,const QString&what){ const QString to=m_folder+"/"+m_url.fileName();
    fetch(m_url,m_md5,label,what,[this,to,label]{ set("ok",label); emit ready(QUrl::fromLocalFile(to)); }); }
  void fetch(const QUrl&url,const QByteArray&sum,const QString&label,const QString&what,std::function<void()> then){
    const QString to=m_folder+"/"+url.fileName(); if(md5(to)==sum) return then();          // already here
    auto*out=new QFile(to+".part"); if(!out->open(QIODevice::WriteOnly)){ delete out; return fail("The download could not be saved.",label); }
    QNetworkReply*r=get(url); out->setParent(r); m_progress=0; set("downloading",what);
    connect(r,&QNetworkReply::readyRead,this,[r,out]{ out->write(r->readAll()); if(out->size()>300*1024*1024) r->abort(); });
    connect(r,&QNetworkReply::downloadProgress,this,[this](qint64 a,qint64 b){ m_progress=b>0?double(a)/b:0; emit changed(); });
    connect(r,&QNetworkReply::finished,this,[this,r,out,to,label,sum,then]{ r->deleteLater(); out->write(r->readAll()); out->close(); const QString part=out->fileName();
      if(r->error()||md5(part)!=sum){ QFile::remove(part); return fail(r->error()?"The download stopped. Try again.":"The downloaded file is damaged. Try again.",label); }
      QFile::remove(to); if(!QFile::rename(part,to)) return fail("The download could not be saved.",label);
      then(); }); }
  void set(const QString&s,const QString&t){ m_state=s; m_text=t; emit changed(); }
  void fail(const QString&why,const QString&label){ set("failed",label); emit problem(why); }
  QNetworkReply* get(const QUrl&u){ QNetworkRequest q(u); q.setHeader(QNetworkRequest::UserAgentHeader,"ClusterStudio"); return m_net.get(q); }
  static QByteArray md5(const QString&p){ QFile f(p); if(!f.open(QIODevice::ReadOnly)) return QByteArray(); QCryptographicHash h(QCryptographicHash::Md5); h.addData(&f); return h.result().toHex(); }
  QNetworkAccessManager m_net; QString m_folder,m_home,m_state,m_text; QUrl m_url; QByteArray m_md5; double m_progress=0;
};
