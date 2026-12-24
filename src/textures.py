"""Encode prepared CardLab surfaces with VISE texture templates."""
from pathlib import Path
import functools, sys
import numpy as np
from PIL import Image
import ispc_texcomp as bc
import dgtex, ttpf

ttpf.PATTERNS_64K[4][4:8]=[1,-1,2,-2]
@functools.lru_cache(None)
def setup(w,fmt,mode):
 l=ttpf.Layout(w,w,w.bit_length()-2,fmt,ttpf.tile_for_mode(mode))
 a=np.arange(1,sum(z.across*z.down for z in l.levels)+1,dtype='uint32')
 b=l.element
 raw=l.tiled([x.repeat(b//4).tobytes() for x in np.split(a,np.cumsum([z.across*z.down for z in l.levels])[:-1])])
 seq=np.frombuffer(raw,'uint32')[::b//4]
 ix=seq.argsort()[-len(a):]
 assert np.array_equal(seq[ix],a)
 return l,ix

def make(tier,fmt,blue):
 l,ix=setup(1024,fmt,4 if fmt==71 else 0)
 b=l.element
 ref=bytearray(Path('work/mat%d.bin'%tier).read_bytes())
 ref[2::4]=bytes([blue])*(len(ref)//4)
 st=0;layers=[]
 for z in l.levels:
  w=z.across*4;end=st+4*w*w;src=bytes(ref[st:end])
  surf=bc.RGBASurface(src,w,w)
  block=bc.compress_blocks_bc1(surf)[:w*w//2] if b==8 else bc.compress_blocks_bc7(surf,bc.BC7EncSettings.from_profile('alpha_basic'))
  a=np.asarray(Image.frombytes('RGBA',(w,w),block,'bcn',(1 if b==8 else 7,)))
  delta=abs(a.astype('i2')-np.frombuffer(src,'uint8').reshape(w,w,4))
  assert delta[:,:,:3].mean()<8
  if b==16:assert delta[:,:,3].mean()<6
  layers.append(block);st=end
 data=np.zeros(l.size//b,'V%d'%b);data[ix]=np.frombuffer(b''.join(layers),data.dtype)
 return data.tobytes()
def finish(r):
 if 'Rainbow' in r or 'Hyper' in r or 'Secret' in r:return 4
 if 'Illustration' in r or 'Shin' in r:return 3
 if 'Ultra' in r or 'LEGEND' in r:return 2
 return 0 if r=='Rare Holo' else 1

def pack(template, output, data):
    info=dgtex.read_dgtex(Path(template))
    if len(data)!=len(info['data']):
        raise ValueError('Texture dimensions or format mismatch')
    info['data']=data
    output=Path(output)
    if output.exists():
        raise FileExistsError(output)
    dgtex.write_dgtex(output, **info)
    if dgtex.read_dgtex(output)['data']!=data:
        raise ValueError('Output failed verification')

def cover(raw, fmt):
    pixels=Path(raw).read_bytes()
    if len(pixels)!=512*1024*4 or fmt not in (77,98):
        raise ValueError('Expected a 512 x 1024 RGBA cover in BC3 or BC7')
    surf=bc.RGBASurface(pixels,512,1024)
    data=bc.compress_blocks_bc3(surf) if fmt==77 else bc.compress_blocks_bc7(surf,bc.BC7EncSettings.from_profile('slow'))
    return ttpf.Layout(512,1024,1,fmt,65536).tiled([data])

def atlas(front,back_path,W,fmt,mode):
 l,ix=setup(W,fmt,mode)
 b=l.element
 front=Path(front).read_bytes()
 back=Path(back_path).read_bytes();start=0;levels=[];refs=[]
 for a in l.levels:
  w=a.across*4;end=start+w*w*2
  buf=np.concatenate([np.frombuffer(x[start:end],'uint8').reshape(w,w//2,4) for x in (front,back)],axis=1)
  src=buf.tobytes();surf=bc.RGBASurface(src,w,w)
  block=bc.compress_blocks_bc1(surf)[:w*w//2] if b==8 else bc.compress_blocks_bc7(surf,bc.BC7EncSettings.from_profile('basic'))
  levels.append(block);refs.append(buf)
  start=end
 assert start==len(front)==len(back)

 data=np.zeros(l.size//b,'V%d'%b)
 data[ix]=np.frombuffer(b''.join(levels),data.dtype)
 return data.tobytes()

layout=ttpf.Layout(768,1024,1,98,65536)
seq=np.arange(768*1024//16,dtype='int32')
order=np.frombuffer(layout.tiled([np.repeat(seq,4).tobytes()]),dtype='int32')[::4].reshape(-1,16)[:,[(i>>1&1)+2*(i>>3&1)+4*(i&1)+8*(i>>2&1) for i in range(16)]].flatten()
assert np.array_equal(np.sort(order),seq)
def encode(i):
 raw=Path(f'work/qraw/{i:03}.rgba').read_bytes()
 assert len(raw)==768*1024*4
 b=bc.compress_blocks_bc7(bc.RGBASurface(raw,768,1024),bc.BC7EncSettings.from_profile('basic'))
 return np.frombuffer(b,dtype='V16')[order].tobytes()

layout=ttpf.Layout(768,1024,1,98,65536)
seq=np.arange(768*1024//16,dtype='int32')
order=np.frombuffer(layout.tiled([np.repeat(seq,4).tobytes()]),dtype='int32')[::4].reshape(-1,16)[:,[(i>>1&1)+2*(i>>3&1)+4*(i&1)+8*(i>>2&1) for i in range(16)]].flatten()
assert np.array_equal(np.sort(order),seq)
def encode(i):
 raw=Path(f'work/qraw/{i:03}.rgba').read_bytes()
 assert len(raw)==768*1024*4
 b=bc.compress_blocks_bc7(bc.RGBASurface(raw,768,1024),bc.BC7EncSettings.from_profile('basic'))
 return np.frombuffer(b,dtype='V16')[order].tobytes()
