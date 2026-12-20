"""Publishes the version in VERSION: builds the download and creates the GitHub release vX.Y.Z from CHANGELOG.md.
  python package/release.py --python <Python folder> --redist <VC runtime folder> [--dry-run]
Before: raise VERSION, describe it in CHANGELOG.md, run source/build.bat and package/build_installer.bat, commit and push."""
import argparse, os, re, subprocess, sys
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def run(*a): return subprocess.run(a,cwd=ROOT,capture_output=True,text=True)
def main():
    ap=argparse.ArgumentParser(); ap.add_argument('--python',required=True); ap.add_argument('--redist',required=True); ap.add_argument('--dry-run',action='store_true'); a=ap.parse_args()
    v=open(ROOT+'/VERSION').read().strip()
    if not re.fullmatch(r'\d+\.\d+\.\d+',v): sys.exit('VERSION must look like 1.2.3')
    m=re.search(r'^## '+re.escape(v)+r'\n(.*?)(?=^## |\Z)',open(ROOT+'/CHANGELOG.md',encoding='utf8').read(),re.S|re.M)
    if not m: sys.exit('CHANGELOG.md has no section for '+v)
    if not a.dry_run:
        if run('git','status','--porcelain').stdout.strip(): sys.exit('commit your changes first')
        run('git','fetch','-q','origin','main')
        if run('git','rev-parse','HEAD').stdout!=run('git','rev-parse','origin/main').stdout: sys.exit('push to main first')
        if run('gh','release','view','v'+v).returncode==0: sys.exit('v%s is already published: raise VERSION'%v)
    if subprocess.run([sys.executable,ROOT+'/package/build_package.py','--python',a.python,'--redist',a.redist,'--out',ROOT+'/dist'],cwd=ROOT).returncode: sys.exit(1)
    files=[ROOT+'/dist/ClusterStudio-%s-%s'%(v,x) for x in('Setup.exe','win64.zip')]
    if a.dry_run: print('would publish v'+v+':\n'+m.group(1).strip()); return
    sys.exit(subprocess.run(['gh','release','create','v'+v,*files,'--target','main','--title','Cluster Studio '+v,'--notes',m.group(1).strip()],cwd=ROOT).returncode)
if __name__=='__main__': main()
