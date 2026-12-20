import json,sys
X=sys.argv[1]; out=open('mocks.h','w',encoding='utf8')
w=lambda s:out.write(s+'\n')
w('''#pragma once
// Generated from the firmware plugins' own interface tables. Every getter reads a simulated value.
#include <QtCore>
#include <QAbstractVideoSurface>
#include <QVideoFrame>
#include <QQuickItem>
#include "simstore.h"
''')
FL={'bool','int','uint','float','double','ushort','qlonglong','long','uchar','short'}
for f,cls in [('cn-libVehicleEvent','VehicleEvent'),('cn-libLinkEvent','LinkEvent'),('cn-libQuickDownload','QuickDownload'),('cn-libQmlQmqtt','QmlQmqtt')]:
    j=json.load(open(f'{X}/{f}.json'))
    c=j.get(cls)
    # merge additions from the newer build
    try:
        g=json.load(open(f'{X}/{f.replace("cn-","gw-")}.json'))[cls]
        have={(m['name'],tuple(m['args'])) for m in c['methods']}; c['methods']+=[m for m in g['methods'] if (m['name'],tuple(m['args'])) not in have]
        hp={p['name'] for p in c['props']}; c['props']+=[dict(p,notify=None) for p in g['props'] if p['name'] not in hp]
        for e,v in g['enums'].items():
            o=c['enums'].setdefault(e,[]); n={k for x in c['enums'].values() for k,_ in x}; o+=[x for x in v if x[0] not in n]
    except FileNotFoundError: pass
    base='QQuickItem' if cls in('VehicleEvent','LinkEvent') else 'QObject'
    if base=='QQuickItem':
        idx=c['methods']; c['props']=[p for p in c['props'] if p['name']!='enabled']
    w(f'class {cls} : public {base} {{\n Q_OBJECT\npublic:')
    for e,v in c['enums'].items():
        w(f' enum {e} {{ '+', '.join(f'{k}={x}' for k,x in v)+f' }}; Q_ENUM({e})')
    sigs=[m for m in c['methods'] if m['sig']]; 
    methods=c['methods']
    for p in c['props']:
        t=p['type']; n=p['name']; nt=p['notify']
        w(f' Q_PROPERTY({t} {n} MEMBER p_{n}'+(f' NOTIFY {methods[nt]["name"]}' if nt is not None and nt<len(sigs) and methods[nt]['sig'] else '')+')')
    for p in c['props']: w(f' {p["type"]} p_{p["name"]}{{}};')
    w(f' explicit {cls}({base}*p=nullptr):{base}(p){{ Sim::self().attach(this); }}')
    w('signals:'); seen=set()
    for m in sigs:
        k=(m['name'],tuple(m['args']))
        if k in seen or 'QNetworkAccessManager' in str(k) or '::' in str(k): continue
        seen.add(k); w(f' void {m["name"]}('+', '.join(f'{a} a{i}' for i,a in enumerate(m['args']))+');')
    w('public:')
    for m in methods:
        k=(m['name'],tuple(m['args']))
        if m['sig'] or k in seen: continue
        if any('*' in a or '::' in a or a.startswith('?') for a in m['args']+[m['ret']]) or (m['ret'] not in FL|{'void','QString','QUrl'}): continue
        if not all(a in FL|{'QString','QUrl'} for a in m['args']): continue
        seen.add(k); a=', '.join(f'{a} a{i}' for i,a in enumerate(m['args']))
        l='QVariantList{'+','.join(f'QVariant::fromValue(a{i})' for i in range(len(m['args'])))+'}'
        call=f'Sim::self().call("{cls}","{m["name"]}",{l})'
        w(f' Q_INVOKABLE {m["ret"]} {m["name"]}({a}) {{ '+(f'{call};' if m['ret']=='void' else f'return {call}.value<{m["ret"]}>();')+' }')
    w('};\n')
