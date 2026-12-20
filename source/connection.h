#pragma once
#include <QtCore>
// What a firmware folder's own etc/ files say about logging in to its Linux system. Reads only.
// A value that isn't written there stays empty: no defaults are filled in.
namespace fw {
inline QStringList configLines(const QString&file){ QStringList out; QFile f(file); if(!f.open(QIODevice::ReadOnly)) return out;
  for(auto&l:QString::fromUtf8(f.read(1<<18)).split('\n')){ const QString t=l.trimmed(); if(!t.isEmpty()&&!t.startsWith('#')) out<<t; } return out; }
inline QVariantMap connection(const QString&dir){
  const QString etc=dir+"/etc"; QStringList users,hosts,addresses,sources,notes;
  auto from=[&](const QString&file){ const QString s="etc"+file.mid(etc.size()); if(!sources.contains(s)) sources<<s; };
  // accounts that have a shell to log in to
  static const QRegularExpression account("^([a-z_][a-z0-9_-]{0,31}):[^:]*:\\d+:\\d+:[^:]*:[^:]*:\\S*/(?:ba|a|da|z)?sh$");
  for(auto&l:configLines(etc+"/passwd")){ auto m=account.match(l); if(m.hasMatch()){ users<<m.captured(1); from(etc+"/passwd"); } }
  static const QRegularExpression name("^[A-Za-z0-9](?:[A-Za-z0-9.-]{0,62})$");
  const QStringList h=configLines(etc+"/hostname"); if(!h.isEmpty()&&name.match(h[0]).hasMatch()){ hosts<<h[0]; from(etc+"/hostname"); }
  QStringList scripts; for(auto&n:QDir(etc).entryList({"*.sh","rcS","inittab","inetd.conf"},QDir::Files)) scripts<<etc+"/"+n;
  for(auto&n:QDir(etc+"/init.d").entryList(QDir::Files)) scripts<<etc+"/init.d/"+n;
  const QString ip="((?:(?:25[0-5]|2[0-4]\\d|1?\\d?\\d)\\.){3}(?:25[0-5]|2[0-4]\\d|1?\\d?\\d))(?![\\d.])";
  const QRegularExpression ifconfig("^(?:\\S*/)?ifconfig\\s+(?!lo\\b)([A-Za-z0-9]+)\\s+"+ip), fixed("^address\\s+"+ip);
  auto address=[&](const QString&a,const QString&file){ if(a.startsWith("127.")||a=="0.0.0.0") return; if(!addresses.contains(a)) addresses<<a; from(file); };
  for(auto&l:configLines(etc+"/network/interfaces")){ auto m=fixed.match(l); if(m.hasMatch()) address(m.captured(1),etc+"/network/interfaces"); }
  // a service counts when a startup file really runs it (commented lines are already gone)
  static const QRegularExpression run("^(?:[^:\\s]*:[^:]*:[^:]*:)?(?:\\.\\s+|exec\\s+|nohup\\s+)?(?:\\S*/)?(sshd|dropbear|telnetd)(?=\\s|$)"),
    flag("\\s-p\\s*(\\d{1,5})(?!\\S)"), adbPort("\\b(?:service|persist)\\.adb\\.tcp\\.port[ =]+(\\d{1,5})\\b"), adbStart("(\\S*adb\\S*\\.sh)\\b");
  QMap<QString,QString> found; // type -> port, "" if not written
  for(auto&file:scripts) for(auto&l:configLines(file)){
    auto m=ifconfig.match(l); if(m.hasMatch()){ address(m.captured(2),file); notes<<m.captured(2)+" is the address the cluster gives its own "+(m.captured(1).startsWith("wlan")?"Wi-Fi":m.captured(1))+" interface."; }
    auto r=run.match(l); if(r.hasMatch()){ const QString type=r.captured(1)=="telnetd"?"Telnet":"SSH"; auto p=flag.match(l); if(!found.contains(type)||p.hasMatch()) found[type]=p.hasMatch()?p.captured(1):found.value(type); from(file); }
    auto a=adbPort.match(l); if(a.hasMatch()){ found["ADB"]=a.captured(1); from(file); }
    auto s=adbStart.match(l); if(s.hasMatch()&&!QFile::exists(etc+"/"+QFileInfo(s.captured(1)).fileName())) notes<<"etc"+file.mid(etc.size())+" runs "+QFileInfo(s.captured(1)).fileName()+", which is not in this firmware.";
  }
  const QString type=found.contains("SSH")?"SSH":found.contains("Telnet")?"Telnet":found.contains("ADB")?"ADB":""; QString port=found.value(type);
  if(type=="SSH") for(auto&l:configLines(etc+"/ssh/sshd_config")){ static const QRegularExpression re("^Port\\s+(\\d{1,5})$",QRegularExpression::CaseInsensitiveOption); auto m=re.match(l); if(m.hasMatch()){ port=m.captured(1); from(etc+"/ssh/sshd_config"); break; } }
  if(port.toInt()<1||port.toInt()>65535) port.clear();
  // the command is only offered when nothing in it would be a guess
  QString command; if(addresses.size()==1&&!port.isEmpty()){
    if(type=="SSH"&&users.size()==1) command="ssh -p "+port+" "+users[0]+"@"+addresses[0];
    else if(type=="Telnet") command="telnet "+addresses[0]+" "+port;
    else if(type=="ADB") command="adb connect "+addresses[0]+":"+port; }
  notes.removeDuplicates();
  return {{"username",users.join(", ")},{"hostname",hosts.join(", ")},{"address",addresses.join(", ")},{"port",port},{"type",type},
          {"command",command},{"sources",sources.join(", ")},{"notes",notes.join("\n")}};
}
}
