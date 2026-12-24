const fs=require('fs')
fs.mkdirSync('work',{recursive:true})
for(let tier=0;tier<5;tier++){
 const out=[]
 for(let w=1024;w>=4;w/=2){
  const b=Buffer.alloc(w*w*4)
  for(let y=0;y<w;y++)for(let x=0;x<w;x++){
   const u=((x+.5)*1024/w%512-16)/488,v=((y+.5)*1024/w-16)/936
   const rim=Math.min(u,1-u,v*1.6,(1-v)*1.6)
   const side=x<w/2, a=side?[.35,.54,.71,.82,.92][tier]:.22
   const foil=side&&tier===0?(v>.11&&v<.49&&u>.08&&u<.92?1:.2):1
   const phase=6.283185*(u*3+v*4+.22*Math.sin(7*v+u*2))
   const line=.5+.5*Math.cos(phase)
   const highlight=Math.pow(line,4)
   const wave=.5+.5*Math.sin((u-v)*40+Math.sin(10*u))
   const trim=rim<.022&&rim>.008?1:0
   const f=Math.min(1,a*foil*(.27+.55*highlight+.18*wave)+trim*.45)
   const i=(y*w+x)*4
   b[i]=Math.round(4+f*114)
   b[i+1]=Math.round(69-f*50)
   b[i+2]=128
   b[i+3]=Math.round(f*82)
  }
  out.push(b)
 }
 fs.writeFileSync('work/mat'+tier+'.bin',Buffer.concat(out))
}
