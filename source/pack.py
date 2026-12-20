import sys,os,struct,shutil,glob,subprocess
X,v,out,rcc=sys.argv[1:5]; st='stage-'+v
shutil.rmtree(st,ignore_errors=True); shutil.copytree(f'{X}/{v}-res',st)
u=sorted(glob.glob(f'{X}/{v}-u/**/*.unit',recursive=True)); os.makedirs(out,exist_ok=True)
with open(out+'/layouts.bin','wb') as f:
    f.write(struct.pack('<I',len(u)))
    for p in u:
        n='/'+os.path.relpath(p,f'{X}/{v}-u').replace('\\','/')[:-5]; b=open(p,'rb').read(); e=n.encode()
        f.write(struct.pack('<I',len(e))+e+struct.pack('<I',len(b))+b)
        q=st+n; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').close()
with open(st+'.qrc','w',encoding='utf8') as f:
    f.write('<RCC><qresource prefix="/">')
    for r,_,fs in os.walk(st):
        for n in fs:
            p=os.path.join(r,n).replace('\\','/'); f.write(f'<file alias="{p[len(st)+1:]}">{p}</file>')
    f.write('</qresource></RCC>')
subprocess.check_call([rcc,'-binary','-no-compress',st+'.qrc','-o',out+'/images.rcc'])
