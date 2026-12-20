"""Makes the downloadable program: ClusterStudio-<version>-win64.zip and ClusterStudio-<version>-Setup.exe.
Contains only this project, Qt and Python. No cluster firmware, pictures, fonts or themes.
Run after source/build.bat:  python package/build_package.py --python <a regular Python 3.10+ folder> --out <folder>"""
import argparse, os, shutil, struct, subprocess, sys, zipfile
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); VERSION=open(ROOT+'/VERSION').read().strip()
SKIP_TOP=('data-','themes','settings')
def copy(src,dst,skip=lambda rel:False):
    for r,dirs,files in os.walk(src):
        rel=os.path.relpath(r,src).replace('\\','/'); rel='' if rel=='.' else rel+'/'
        dirs[:]=[d for d in dirs if d!='__pycache__' and not skip(rel+d)]
        for f in files:
            if skip(rel+f): continue
            os.makedirs(os.path.join(dst,rel),exist_ok=True); shutil.copy2(os.path.join(r,f),os.path.join(dst,rel,f))
def main():
    ap=argparse.ArgumentParser(); ap.add_argument('--python',required=True); ap.add_argument('--packages',default=ROOT+'/tools/venv/Lib/site-packages')
    ap.add_argument('--redist',help='folder with the Visual C++ runtime DLLs'); ap.add_argument('--out',required=True); a=ap.parse_args()
    stage=os.path.join(a.out,'ClusterStudio'); shutil.rmtree(stage,ignore_errors=True); os.makedirs(stage)
    copy(ROOT+'/emulator',stage+'/emulator',lambda p: p.startswith(SKIP_TOP) or p in('message-ids.json','vc_redist.x64.exe') or p.endswith(('.log','.ini','.old')) or '.exe.' in p or (p.endswith('.exe') and p not in('ClusterStudio.exe','rcc.exe')))
    if a.redist:
        for f in os.listdir(a.redist):
            if f.lower().endswith('.dll'): shutil.copy2(os.path.join(a.redist,f),stage+'/emulator/'+f)
    drop=('Lib/site-packages','Lib/test','Lib/idlelib','Lib/tkinter','Lib/ensurepip','Lib/venv','Lib/turtledemo','Lib/lib2to3','Lib/pydoc_data','tcl','Doc','include','libs','Scripts','Tools','share')
    copy(a.python,stage+'/python',lambda p: p in drop or p.endswith(('.pdb','.chm')) or p in('DLLs/_tkinter.pyd','DLLs/tcl86t.dll','DLLs/tk86t.dll'))
    for m in('capstone','elftools'): copy(os.path.join(a.packages,m),stage+'/python/Lib/site-packages/'+m,lambda p: p.endswith('.lib') or p=='include')
    copy(ROOT+'/importer',stage+'/importer')
    for f in('build_update.py','jlytheme.cpp','parts/libjlytheme.so'):
        os.makedirs(os.path.dirname(stage+'/update-builder/'+f),exist_ok=True); shutil.copy2(ROOT+'/update-builder/'+f,stage+'/update-builder/'+f)
    if not os.path.isfile(ROOT+'/package/launcher.exe'): sys.exit('build package/launcher.exe first (package/build_installer.bat)')
    shutil.copy2(ROOT+'/package/launcher.exe',stage+'/Cluster Studio.exe')
    for f in('README.md','NOTICES.md'): shutil.copy2(ROOT+'/'+f,stage+'/'+f)
    z=os.path.join(a.out,f'ClusterStudio-{VERSION}-win64.zip')
    with zipfile.ZipFile(z,'w',zipfile.ZIP_DEFLATED,compresslevel=9) as out:
        for r,_,files in os.walk(stage):
            for f in files: out.write(os.path.join(r,f),os.path.relpath(os.path.join(r,f),stage))
    stub=ROOT+'/package/installer.exe'
    if not os.path.isfile(stub): sys.exit('build package/installer.exe first (package/build_installer.bat)')
    setup=os.path.join(a.out,f'ClusterStudio-{VERSION}-Setup.exe'); payload=open(z,'rb').read()
    with open(setup,'wb') as out: out.write(open(stub,'rb').read()); out.write(payload); out.write(struct.pack('<Q',len(payload))+b'CSPACK01')
    for p in(z,setup): print(f'{p}  {os.path.getsize(p)/1e6:.0f} MB')
if __name__=='__main__': main()
