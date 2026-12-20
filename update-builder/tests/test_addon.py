"""Runs the real ARM add-on in a processor emulator, with the Qt and system calls it makes answered by this script."""
import os,struct,sys
from unicorn import *; from unicorn.arm64_const import *
from elftools.elf.elffile import ELFFile
H=os.path.dirname(os.path.abspath(__file__)); LIB=H+'/../parts/libjlytheme.so'; BAD=0
A,B,C='_Z21qRegisterResourceDataiPKhS0_S0_','_ZN11QQmlPrivate11qmlregisterENS_16RegistrationTypeEPv','_ZNK4QUrl4pathE6QFlagsINS_25ComponentFormattingOptionEE'
def run(rcc,layouts,units=None):
    BASE,HEAP,STACK,TRAP=0x10000000,0x20000000,0x70000000,0x60000000
    mu=Uc(UC_ARCH_ARM64,UC_MODE_ARM); e=ELFFile(open(LIB,'rb')); mu.mem_map(BASE,0x200000); mu.mem_map(HEAP,0x8000000); mu.mem_map(STACK,0x100000); mu.mem_map(TRAP,0x10000)
    mu.mem_write(TRAP,struct.pack('<I',0xd65f03c0)*0x4000); hp=[HEAP]
    def put(b): a=hp[0]; mu.mem_write(a,b); hp[0]=(a+len(b)+4095)&~4095; return a
    for s in e.iter_segments():
        if s['p_type']=='PT_LOAD': mu.mem_write(BASE+s['p_vaddr'],s.data())
    slots={}; 
    def slot(n): return slots.setdefault(n,TRAP+16*(len(slots)+1))
    ds=e.get_section_by_name('.dynsym'); exp={s.name:BASE+s['st_value'] for s in ds.iter_symbols() if s['st_shndx']!='SHN_UNDEF'}; inits=[]
    for sec in e.iter_sections():
        if sec['sh_type']!='SHT_RELA': continue
        for r in sec.iter_relocations():
            sy=ds.get_symbol(r['r_info_sym']); v=BASE+r['r_addend'] if not sy.name else exp.get(sy.name) or slot(sy.name); mu.mem_write(BASE+r['r_offset'],struct.pack('<Q',v))
    files={b'/etc/theme/theme.rcc':rcc,b'/etc/theme/layouts.txt':layouts,b'/etc/theme/units.bin':units}; fds={}; log=[]; urls={}
    R=lambda i:mu.reg_read(UC_ARM64_REG_X0+i); cs=lambda a:bytes(mu.mem_read(a,256)).split(b'\0')[0]
    def hook(m,addr,sz,_):
        n=next((k for k,v in slots.items() if v==addr),None)
        if n is None: return
        r=0
        if n=='unsetenv': log.append(('unsetenv',cs(R(0)).decode()))
        elif n=='open':
            f=cs(R(0)); r=(1<<64)-1
            if files.get(f) is not None: r=10+len(fds); fds[r]=files[f]
            else: r=0xffffffff
        elif n=='__fxstat': m.mem_write(R(2)+48,struct.pack('<q',len(fds[R(1)])))
        elif n=='mmap': r=put(fds[R(4)]) if R(4) in fds else put(b'\0'*R(1))
        elif n=='dlsym': r=slot('real:'+cs(R(1)).decode())
        elif n=='real:'+A: log.append(('resource',R(0)&0xffffffff,R(1),R(2),R(3))); r=1
        elif n=='real:'+B: t=R(0)&0xffffffff; log.append(('qml',t,struct.unpack('<Q',m.mem_read(R(1)+8,8))[0])); r=7
        elif n=='real:'+C:
            s=urls[R(0)].encode('utf-16-le'); q=put(struct.pack('<iiIIq',1,len(s)//2,0,0,24)+s); m.mem_write(m.reg_read(UC_ARM64_REG_X8),struct.pack('<Q',q))
        elif n=='launcherLookup': r=0xABC0
        m.reg_write(UC_ARM64_REG_X0,r)
    mu.hook_add(UC_HOOK_CODE,hook,begin=TRAP,end=TRAP+0xffff)
    def call(f,*a):
        mu.reg_write(UC_ARM64_REG_SP,STACK+0x80000); end=TRAP+0xfff0
        for i,x in enumerate(a): mu.reg_write(UC_ARM64_REG_X0+i,x)
        mu.reg_write(UC_ARM64_REG_X30,end); mu.emu_start(f,end,count=3_000_000); assert mu.reg_read(UC_ARM64_REG_PC)==end,'did not return'; return R(0)
    ia=e.get_section_by_name('.init_array')
    for k in range(ia['sh_size']//8): call(struct.unpack('<Q',mu.mem_read(BASE+ia['sh_addr']+8*k,8))[0])
    call(exp[A],3,0x111,0x222,0x333); call(exp[A],3,0x444,0x555,0x666)
    d=put(struct.pack('<QQ',0,slot('launcherLookup'))); call(exp[B],0,d); call(exp[B],6,d); fn=[x for x in log if x[0]=='qml'][-1][2]
    def look(u): a=put(b'\0'*8); urls[a]=u; return call(fn,a)
    look.read=lambda a,k:bytes(mu.mem_read(a,k)); return log,look,fn==slot('launcherLookup')
def ok(n,c):
    global BAD; print('PASS' if c else 'FAIL',n); BAD|=not c
rcc=open(sys.argv[1],'rb').read(); v,t,dd,nn=struct.unpack('>4I',rcc[4:20])
log,look,raw=run(rcc,b'/T507/common/OutsideTemp.qml\n/common/Debug.qml\n'); res=[x for x in log if x[0]=='resource']
ok('not passed on to other programs',('unsetenv','LD_PRELOAD') in log)
ok('theme registered first, once, then both of the program\'s own',len(res)==3 and res[0][1]==v and [x[2] for x in res[1:]]==[0x111,0x444])
b=res[0][2]-t; ok('theme table addresses correct',res[0][3]-nn==b and res[0][4]-dd==b)
ok('replaced layouts use the theme',not raw and look('/T507/common/OutsideTemp.qml')==0 and look('/common/Debug.qml')==0)
ok('other layouts stay original',all(look(u)==0xABC0 for u in('/T507/common/OutsideTemp.qm','/T507/common/Gear.qml','/bmw.qml','','/common/Debug.qmlx')))
for n,r,l in(('no theme file',None,None),('empty file',b'',None),('truncated file',rcc[:20],b'/bmw.qml\n'),('wrong file type',b'PNG!'+rcc[4:],b'/bmw.qml\n'),('damaged header',rcc[:8]+b'\xff'*12+rcc[20:],b'/bmw.qml\n')):
    log,look,raw=run(r,l); ok(f'{n}: original interface',[x[2] for x in log if x[0]=="resource"]==[0x111,0x444] and raw)
log,look,raw=run(rcc,None); ok('images only: all layouts stay original',raw and len([x for x in log if x[0]=="resource"])==3)
if len(sys.argv)>2:
    ub=open(sys.argv[2],'rb').read(); n=struct.unpack_from('<I',ub,8)[0]; names=[]
    for i in range(n):
        a,b,c,e=struct.unpack_from('<4I',ub,16+16*i); names.append((ub[a:a+b].decode(),ub[c:c+e]))
    log,look,raw=run(rcc,b'/common/Debug.qml\n',ub)
    def served(u,data): p=look(u); return p not in(0,0xABC0) and look.read(struct.unpack('<Q',look.read(p,8))[0],64)==data[:64]
    ok(f'all {n} added layouts are supplied',n>50 and all(served(u,x) for u,x in names[:6]+names[-6:]))
    ok('original and replaced layouts unaffected',look('/T507/bmw/ui1/TachoMeter.qml')==0xABC0 and look('/common/Debug.qml')==0)
    bad=bytearray(ub); bad[16+8]^=1
    for t,b in(('misaligned',bytes(bad)),('cut off',ub[:len(ub)//2]),('wrong type',b'X'+ub[1:])): log,look,raw=run(rcc,b'/common/Debug.qml\n',b); ok(f'{t} layout file is ignored',look(names[0][0])==0xABC0 and look('/common/Debug.qml')==0)
sys.exit(BAD)
