"""Build the scripts and C++ data tables without changing a live install."""
from pathlib import Path
from zipfile import ZipFile
import argparse, hashlib, re, shutil

base=Path(__file__).resolve().parent
out=base/'out'
out.mkdir(exist_ok=True)
args=argparse.ArgumentParser(description=__doc__)
args.add_argument('--release',type=Path,help='Original 191.0 ZIP for display names and installer manifest')
args.add_argument('--sdk',type=Path,required=True,help='Path to VISE sdk/include/vise.h')
opts=args.parse_args()
if hashlib.sha256(opts.sdk.read_bytes()).hexdigest()!='d19f491571f5495ebacb2284e8947f0008629cfe001479e794f94f2c0b365d24':
    raise SystemExit('Use the pinned VISE header listed in BUILD.md')
shutil.copyfile(opts.sdk,out/'vise.h')
kind=ascii_kind='Creature'
if opts.release:
    with opts.release.open('rb') as f:
        if hashlib.file_digest(f,'sha256').hexdigest()!='604565b49b32cd2495b6f185165cf17623ca1ac1080b23ba76da6e573701c3a2':
            raise SystemExit('Expected the original CardLab 191.0 release archive')
    with ZipFile(opts.release) as z:
        script=z.read('Files/scripts/CardLab.luau').decode('utf8')
        kind=re.search(r'description="Water (\w+)\. Part of', script)[1]
        ascii_kind=re.search(r'request\(id,"(\w+) card"\)',script)[1]
        (out/'files.sha256').write_bytes(z.read('files.sha256'))
for name in ['CardLab.luau','cards.inc']:
    s=(base/(name+'.in')).read_text('utf8')
    s=s.replace('{{CARD_KIND_ASCII}}',ascii_kind).replace('{{CARD_KIND}}',kind)
    if name=='cards.inc':
        s=s.replace('\n','\r\n')
    if name=='cards.inc':
        s=s.replace('\n','\r\n')
    (out/name).write_bytes(s.encode('utf8'))
