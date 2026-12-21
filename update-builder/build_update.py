"""Builds a seller-format JLY_Dash.zip from emulator/theme, plus a matching one that restores the original look."""
import argparse, os, re, struct, subprocess, sys, zlib, secrets, time
from xml.sax.saxutils import escape, quoteattr
HERE=os.path.dirname(os.path.abspath(__file__)); ROOT=os.path.dirname(HERE); PARTS=HERE+'/parts'
PASSWORD=b'jly@2025'
IMAGES=('.png','.jpg','.jpeg')

# --- encrypted zip, same classic format the cluster's unzip reads ---
T=[]
for i in range(256):
    c=i
    for _ in range(8): c=(c>>1)^0xEDB88320 if c&1 else c>>1
    T.append(c)
def encrypt(data, check):
    a,b,c=0x12345678,0x23456789,0x34567890
    def upd(x):
        nonlocal a,b,c
        a=(a>>8)^T[(a^x)&255]; b=((b+(a&255))*134775813+1)&0xffffffff; c=(c>>8)^T[(c^(b>>24))&255]
    for x in PASSWORD: upd(x)
    out=bytearray()
    for x in secrets.token_bytes(11)+bytes([check])+data:
        k=(c|2)&0xffff; out.append(x^(((k*(k^1))>>8)&255)); upd(x)
    return bytes(out)
def write_zip(path, files):
    dirs=sorted({'/'.join(n.split('/')[:i])+'/' for n in files for i in range(1,n.count('/')+1)})
    t=time.localtime(); dt=(t.tm_year-1980)<<9|t.tm_mon<<5|t.tm_mday; tm=t.tm_hour<<11|t.tm_min<<5|t.tm_sec//2
    cd=b''; count=0
    with open(path,'wb') as f:
        for n in dirs+sorted(files):
            isdir=n.endswith('/'); raw=b'' if isdir else files[n]; crc=zlib.crc32(raw)
            if isdir: method,flag,body=0,0,b''
            else:
                z=zlib.compressobj(9,zlib.DEFLATED,-15); method,flag,body=8,1,encrypt(z.compress(raw)+z.flush(),crc>>24)
            off=f.tell(); e=n.encode('ascii'); core=struct.pack('<HHHHHIIIHH',20,flag,method,tm,dt,crc,len(body),len(raw),len(e),0)
            f.write(b'PK\3\4'+core+e+body); count+=1
            cd+=b'PK\1\2'+struct.pack('<H',3<<8|20)+core+struct.pack('<HHHII',0,0,0,((0o40775 if isdir else 0o100775)<<16)|(16 if isdir else 0),off)+e
        o=f.tell(); f.write(cd+b'PK\5\6'+struct.pack('<HHHHIIH',0,0,count,count,len(cd),o,0))

def png_size(b): return struct.unpack('>II',b[16:24]) if b[:8]==b'\x89PNG\r\n\x1a\n' and len(b)>33 else None
def read(p):
    with open(p,'rb') as f: return f.read()
def fail(m): sys.exit('STOPPED: '+m)

# the startup files the theme add-on is known to work with, whatever the software was imported as
KNOWN={'4f8dc5fe95ce4374d89e3983ed2912e4':'Sep 2025 (r38174)','d89a5ba5c86714a5d6d2566a6f57c7bb':'Dec 2025 (r39901)'}
# The one line of the cluster's startup file that is replaced, and what goes in its place.
LAUNCH=b'\tFRAMEBUFFER=/dev/$FB Launcher $VENDOR-$SERIAL $UUID $LANG $SPLASH $REGION $NOLOGO $CUSTOM $MD5 > /tmp/Launcher.log  2>&1 &'
WITH_THEME=b'\t# Custom theme: start Launcher with the theme add-on. If it crashes, start the original interface instead.\n\t# Exit codes 0, 137 and 143 mean it was closed or stopped on purpose (as the updater does), so leave those alone.\n\tif [ -f /etc/theme/libjlytheme.so ]; then\n\t\t(\n\t\tFRAMEBUFFER=/dev/$FB LD_PRELOAD=/etc/theme/libjlytheme.so Launcher $VENDOR-$SERIAL $UUID $LANG $SPLASH $REGION $NOLOGO $CUSTOM $MD5 > /tmp/Launcher.log  2>&1\n\t\tCODE=$?\n\t\tif [ $CODE -ne 0 ] && [ $CODE -ne 137 ] && [ $CODE -ne 143 ]; then\n\t\t\techo "themed Launcher stopped with code $CODE, starting the original" > /tmp/theme.log\n\t\t\tFRAMEBUFFER=/dev/$FB Launcher $VENDOR-$SERIAL $UUID $LANG $SPLASH $REGION $NOLOGO $CUSTOM $MD5 > /tmp/Launcher.log  2>&1\n\t\tfi\n\t\t) &\n\telse\n\t\tFRAMEBUFFER=/dev/$FB Launcher $VENDOR-$SERIAL $UUID $LANG $SPLASH $REGION $NOLOGO $CUSTOM $MD5 > /tmp/Launcher.log  2>&1 &\n\tfi'
def startup(data,region):
    """The cluster's own startup file, the same file loading the theme add-on, and the region file to send."""
    if not os.path.isfile(data+'/etc/qtenv.sh') or not os.path.isfile(data+'/etc/model') or not os.path.isdir(data+'/etc/images/alarm'):
        fail('the opened software is incomplete (startup file, region file or pictures missing). Import a full update for it.')
    stock=read(data+'/etc/qtenv.sh'); kind=KNOWN.get(__import__('hashlib').md5(stock).hexdigest())
    if not kind or stock.count(LAUNCH+b'\n')!=1:
        fail('the startup file of the opened software is not one the theme add-on knows. Updates can be made for '+' and '.join(KNOWN.values())+'.')
    model=read(data+'/etc/model')
    # Sep 2025 is sold as a worldwide and a Chinese build, which differ in this one number
    if kind.startswith('Sep'): model=re.sub(rb'(?m)^REGION=\d+',b'REGION=%d'%region,model)
    return stock,stock.replace(LAUNCH+b'\n',WITH_THEME+b'\n'),model

def left_out(n,path,data):
    """The same rule as the preview: what only adds the 6WB style stays out when the software already has it."""
    if n.startswith('T507/bmw/6wb/') and n.endswith('.unit'): return True
    if n not in('common/Global.qml','common/Translation.qml'): return False
    lf=lambda p:read(p).replace(b'\r\n',b'\n') if os.path.isfile(p) else b''
    text=lf(path); mark=b'\n    // added by Cluster Studio for the 6WB style\n'
    own=lf(data+'/etc/'+n)
    if mark not in text or not (b'isBmwComfort:' in own or b'property var mNE:' in own): return False
    base=text[:text.index(mark)]; end=text[text.index(mark):]; rest=base+end[end.rindex(b'}'):]
    squash=lambda t:b''.join(t.split())
    others=os.path.dirname(data)
    for d in os.listdir(others):
        other=lf(others+'/'+d+'/etc/'+n)
        if other and squash(rest).startswith(squash(other)[:-1]): return True
    fail(n+' was edited on top of older software; sending it would replace newer code. Reset it in this theme first.')

def main():
    ap=argparse.ArgumentParser(); ap.add_argument('--theme',required=True); ap.add_argument('--out',default=HERE+'/out')
    ap.add_argument('--region',type=int,choices=(0,1),default=0,help='0: worldwide, 1: Chinese. A wrong choice is refused by the cluster.')
    ap.add_argument('--history',default=HERE+'/changed-files.txt')
    ap.add_argument('--data',default=ROOT+'/emulator/data-cn',help='the imported software the cluster runs: Sep 2025 (r38174) or Dec 2025 (r39901)'); a=ap.parse_args()
    for k in('theme','out','history','data'): setattr(a,k,os.path.abspath(getattr(a,k)))
    theme={}
    for r,_,fs in os.walk(a.theme):
        for n in fs:
            p=os.path.join(r,n); theme[os.path.relpath(p,a.theme).replace('\\','/')]=p
    if not theme: fail('the theme folder is empty: '+a.theme)
    orig_img=a.data+'/etc/images/'; orig_font=a.data+'/fonts/'
    stock_start,themed_start,model=startup(a.data,a.region)
    with open(a.data+'/layouts.bin','rb') as f: native6=b'/T507/bmw/6wb/Dashboard.qml' in f.read()
    built,direct,layouts,warn,units={}, {}, [], [], {}
    config={}
    if 'theme.json' in theme:
        import json; config=json.loads(read(theme.pop('theme.json')))
    for n,p in sorted(theme.items()):
        low=n.lower()
        if native6 and left_out(n,p,a.data): continue
        if not re.fullmatch(r'[A-Za-z0-9_./ -]+' if n.startswith('T507/') else r'[A-Za-z0-9_./-]+',n) or '..' in n: fail(f'file name has spaces or special characters: {n}')
        if low.endswith(IMAGES):
            d=read(p); size=png_size(d)
            if low.endswith('.png') and not size: fail(f'not a valid PNG: {n}')
            o=ROOT+'/originals/'+n; osize=png_size(read(o)) if os.path.isfile(o) else None
            if '/images/mode/' in n: o=ROOT+'/originals/'+re.sub(r'/images/mode/\d+/','/images/',n)
            if '/vehicles/custom/' in n or '/6wb/' in n or '/images/studio/' in n: pass
            elif not os.path.isfile(o): warn.append(f'no original with this name, so it may never be shown: {n}')
            elif size and osize and size!=osize: warn.append(f'size {size[0]}x{size[1]} differs from the original {osize[0]}x{osize[1]}: {n}')
        if n.endswith('.unit') and n.startswith('T507/'):
            d=read(p)
            if d[:8]!=b'qv4cdata' or struct.unpack_from('<I',d,12)[0]!=0x050e02: fail(f'damaged layout file: {n}')
            units['/'+n[:-5]]=d
        elif n.startswith('etc/images/') and low.endswith(IMAGES): direct['etc/'+n[4:]]=read(p)
        elif n.startswith('fonts/') and n.count('/')==1 and low.endswith(('.ttf','.otf')):
            if not os.path.isfile(orig_font+n[6:]): fail(f'fonts must replace an existing font: {n}')
            direct['usr/share/'+n]=read(p)
        elif n.startswith(('T507/','common/')) and low.endswith(IMAGES+('.qml','.js')) or n in('bmw.qml','functions.js'):
            built[n]=p
            if low.endswith(('.qml','.js')): layouts.append('/'+n)
        else: fail(f'this file cannot go in a theme: {n}')
    # pictures that come with the cluster's software and are used in a new place are sent along, in case yours lacks them
    used=[]
    for c in config.get('cars',[]):
        used+=[x['pic'] for x in c.get('colors',[]) if x.get('pic','').startswith('etc/images/vehicles/bmw/')]
        s=c.get('doors',{}).get('set')
        if s:
            if s not in('sedans','coupes','convertibles','suvs'): fail('unknown door set')
            used+=['etc/images/vehicles/bmw/door/'+s+'/'+f for f in os.listdir(orig_img+'vehicles/bmw/door/'+s)]
    for n in used:
        if '..' in n or not os.path.isfile(orig_img+n[11:]): fail('missing picture: '+n)
        direct.setdefault(n,read(orig_img+n[11:]))
    soft=KNOWN.get(__import__('hashlib').md5(read(a.data+'/etc/qtenv.sh')).hexdigest(),'the opened software')
    region=model.split(b'REGION=')[1].split()[0].decode()
    real=[l for l in layouts if l!='/common/Debug.qml']
    if real: warn.append(f'{len(real)} layout file(s) replaced. They replace the cluster\'s own screen files and were made for {soft}; the cluster must run exactly that build.')
    os.makedirs(a.out+'/install',exist_ok=True); os.makedirs(a.out+'/restore',exist_ok=True)
    qrc=a.out+'/theme.qrc'; rccf=a.out+'/theme.rcc'
    # a small marker keeps the resource valid even if the theme only has icons or fonts
    open(a.out+'/marker.txt','w').write('custom theme\n'); open(a.out+'/empty','w').close()
    with open(qrc,'w',encoding='utf8') as f:
        f.write('<RCC><qresource prefix="/">'+f'<file alias="jlytheme.txt">{escape(a.out)}/marker.txt</file>')
        for n,p in built.items(): f.write(f'<file alias={quoteattr(n)}>{escape(os.path.abspath(p))}</file>')
        for n in units: f.write(f'<file alias={quoteattr(n[1:])}>{escape(a.out)}/empty</file>')
        f.write('</qresource></RCC>')
    subprocess.run([ROOT+'/emulator/rcc.exe','-binary','-no-compress',qrc,'-o',rccf],check=True)

    def original(n):
        p=orig_img+n[11:] if n.startswith('etc/images/') else orig_font+n[16:]
        return read(p) if os.path.isfile(p) else None
    past=set(read(a.history).decode().split()) if os.path.isfile(a.history) else set()
    past|=set(direct)
    with open(a.history,'w',newline='\n') as f: f.write('\n'.join(sorted(past))+'\n')
    def package(files, undo):
        files=dict(files); delete=['/etc/theme']
        for n in sorted(undo):
            o=original(n)
            if o is None: delete.append('/'+n)
            else: files[n]=o
        files['etc/model']=model; files['delete.txt']=('\n'.join(delete)+'\n').encode()
        return {'JLY_Dash/'+k:v for k,v in files.items()}
    themed={**direct,'etc/theme/libjlytheme.so':read(PARTS+'/libjlytheme.so'),'etc/theme/theme.rcc':read(rccf),'etc/qtenv.sh':themed_start}
    if layouts: themed['etc/theme/layouts.txt']=('\n'.join(layouts)+'\n').encode()
    if units:
        table,names,data=b'',b'',b''; base=16+16*len(units); total=sum(len(n) for n in units); start=(base+total+63)&~63
        for n,d in units.items():
            data+=b'\0'*(-len(data)%64); table+=struct.pack('<4I',base+len(names),len(n),start+len(data),len(d)); names+=n.encode('ascii'); data+=d
        blob=b'JLYUNIT1'+struct.pack('<II',len(units),0)+table+names; themed['etc/theme/units.bin']=blob+b'\0'*(start-len(blob))+data
    write_zip(a.out+'/install/JLY_Dash.zip',package(themed,past-set(direct)))
    write_zip(a.out+'/restore/JLY_Dash.zip',package({'etc/qtenv.sh':stock_start},past))
    for p in(qrc,rccf,a.out+'/marker.txt',a.out+'/empty'): os.remove(p)
    for w in warn: print('NOTE:',w)
    print(f'{len(built)-len(layouts)} built-in images, {len(real)+len(units)} layouts, {len(direct)} icons, car pictures and fonts, region {region}')
    for k in('install','restore'): p=f'{a.out}/{k}/JLY_Dash.zip'; print(f'{p}  {os.path.getsize(p)/1024:.0f} KB')
if __name__=='__main__': main()
