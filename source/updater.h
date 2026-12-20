#pragma once
// New versions come from this project's GitHub releases. Nothing about the user is sent, and nothing is
// downloaded or installed unless they press the button. Windows' own curl does the HTTPS.
#include <QtCore>
#include <QtGui>
#define REPO "DGVaniX/jly-cluster-studio"
class Updater : public QObject { Q_OBJECT
  Q_PROPERTY(QString version READ version CONSTANT) Q_PROPERTY(QString latest READ latest NOTIFY changed)
  Q_PROPERTY(QString state READ state NOTIFY changed) Q_PROPERTY(double progress READ progress NOTIFY changed)
  Q_PROPERTY(QString problem READ problem NOTIFY changed) Q_PROPERTY(bool installable READ installable NOTIFY changed)
public:
  Updater(const QString&folder,const QString&root):m_folder(folder),m_root(root){
    m_tick.setInterval(250); connect(&m_tick,&QTimer::timeout,this,[this]{ m_progress=m_size>0?qMin(1.0,double(QFileInfo(m_file+".part").size())/m_size):0; emit changed(); }); }
  ~Updater(){ for(auto*p:findChildren<QProcess*>()){ p->disconnect(this); p->kill(); p->waitForFinished(1000); } }
  QString version()const{ return APP_VERSION; } QString latest()const{ return m_latest; } QString state()const{ return m_state; }
  double progress()const{ return m_progress; } QString problem()const{ return m_problem; }
  // a copy built from the source is updated with git, never overwritten by a download
  bool installable()const{ return !m_url.isEmpty()&&!QFile::exists(m_root+"/source/host.pro"); }
  Q_INVOKABLE void check(){ if(m_state=="checking"||m_state=="downloading"||m_state=="ready") return; set("checking");
    run({"--max-time","20","-H","Accept: application/vnd.github+json","https://api.github.com/repos/" REPO "/releases/latest"},[this](bool ok,const QByteArray&out){
      const auto o=QJsonDocument::fromJson(out).object(); const QString tag=o["tag_name"].toString();
      if(!ok||!tag.startsWith('v')) return set("failed","Could not check for updates.");
      if(QVersionNumber::compare(QVersionNumber::fromString(tag.mid(1)),QVersionNumber::fromString(version()))<=0) return set("current");
      m_latest=tag.mid(1); m_url.clear();
      for(auto a:o["assets"].toArray()){ const auto f=a.toObject(); const QString name=f["name"].toString(),url=f["browser_download_url"].toString(),digest=f["digest"].toString();
        if(name=="ClusterStudio-"+m_latest+"-Setup.exe"&&url.startsWith("https://github.com/" REPO "/releases/download/")&&digest.startsWith("sha256:")){
          m_url=url; m_sum=digest.mid(7).toLatin1(); m_size=f["size"].toDouble(); m_file=m_folder+"/"+name; } }
      set("available"); }); }
  Q_INVOKABLE void download(){ if(m_state!="available"||!installable()) return;
    QDir().mkpath(m_folder); if(sha(m_file)==m_sum) return set("ready");
    m_progress=0; set("downloading"); m_tick.start();
    run({"--max-time","900","-o",m_file+".part",m_url},[this](bool ok,const QByteArray&){ m_tick.stop();
      if(!ok||sha(m_file+".part")!=m_sum){ QFile::remove(m_file+".part"); return set("available",ok?"The download was damaged. Try again.":"The download stopped. Try again."); }
      QFile::remove(m_file); if(!QFile::rename(m_file+".part",m_file)) return set("available","The download could not be saved.");
      set("ready"); }); }
  // Starts the new version's setup for the folder this copy runs from, then closes so its files can be replaced.
  Q_INVOKABLE void install(){ if(m_state!="ready"||sha(m_file)!=m_sum) return;
    if(!QProcess::startDetached(m_file,{"/D="+QDir::toNativeSeparators(m_root)})) return set("ready","The setup could not be started.");
    QCoreApplication::quit(); }
  Q_INVOKABLE void notes(){ QDesktopServices::openUrl(QUrl("https://github.com/" REPO "/releases/latest")); }
signals: void changed();
private:
  void set(const QString&s,const QString&why=QString()){ m_state=s; m_problem=why; emit changed(); }
  void run(const QStringList&args,std::function<void(bool,const QByteArray&)> then){
    auto*p=new QProcess(this);
    connect(p,QOverload<int,QProcess::ExitStatus>::of(&QProcess::finished),this,[p,then](int c,QProcess::ExitStatus s){ p->deleteLater(); then(c==0&&s==QProcess::NormalExit,p->readAllStandardOutput()); });
    connect(p,&QProcess::errorOccurred,this,[p,then](QProcess::ProcessError e){ if(e==QProcess::FailedToStart){ p->deleteLater(); then(false,QByteArray()); } });
    p->start(qEnvironmentVariable("SystemRoot","C:/Windows")+"/System32/curl.exe",QStringList{"-sSfL","--proto","=https","--proto-redir","=https","-A","ClusterStudio"}+args); }
  static QByteArray sha(const QString&p){ QFile f(p); if(!f.open(QIODevice::ReadOnly)) return QByteArray(); QCryptographicHash h(QCryptographicHash::Sha256); h.addData(&f); return h.result().toHex(); }
  QString m_folder,m_root,m_state,m_latest,m_url,m_file,m_problem; QByteArray m_sum; double m_size=0,m_progress=0; QTimer m_tick;
};
