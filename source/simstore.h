#pragma once
#include <QtCore>
// Holds the simulated car state. Keys are getter names, or "getter:arg" for getters that take an index.
class Sim : public QObject {
 Q_OBJECT
public:
 static Sim& self(){ static Sim s; return s; }
 QVariantHash v; QHash<QString,QObject*> objs; bool trace=false;
 void attach(QObject*o){ objs[o->metaObject()->className()]=o; pending<<o; }
 QVariant call(const char*cls,const char*n,const QVariantList&a){
   QString k=QString::fromLatin1(n);
   if(!a.isEmpty()){ auto it=v.constFind(k+':'+a[0].toString()); if(it!=v.constEnd()) return *it; }
   auto it=v.constFind(k); if(it!=v.constEnd()) return *it;
   if(trace && !k.startsWith("get")) qInfo().noquote()<<"[call]"<<cls<<n<<a;
   return QVariant(0);
 }
 Q_INVOKABLE void set(const QString&k,const QVariant&x){ v[k]=x; }
 Q_INVOKABLE QVariant get(const QString&k){ return v.value(k); }
 // the base-class constructor runs before the most derived className is known, so look the object up lazily
 QObject* obj(const QString&c){ for(auto&o:pending) if(o && o->inherits(c.toLatin1())) return o; return nullptr; }
 Q_INVOKABLE bool fire(const QString&sig,const QString&cls="VehicleEvent"){ auto o=obj(cls); return o && QMetaObject::invokeMethod(o,sig.toLatin1()); }
 Q_INVOKABLE bool fire2(const QString&sig,int a,int b){ auto o=obj("VehicleEvent"); return o && QMetaObject::invokeMethod(o,sig.toLatin1(),Q_ARG(int,a),Q_ARG(int,b)); }
 QList<QPointer<QObject>> pending;
};
