const fs=require("fs"),sharp=require("sharp");
const order=[5,4,3,2,1,18,19,17,16,15,14,13,12,6,10,9,8,7]
const uv=[null,[2,23,198,329],[2,25,198,322],[3,72,335,495],[3,72,326,498],[6,105,506,747],[20,42,526,875],[224,100,570,658],[410,104,1090,1317],[20,54,679,1130],[10,19,543,896],null,[15,48,531,892],[16,53,530,896],[17,53,529,896],[15,53,531,896],[16,53,530,896],[329,145,749,879],[2,22,198,340],[175,66,483,566]]
const clamp=(x,a=0,b=255)=>Math.min(b,Math.max(a,x))
const rgb=(width,height)=>({raw:{width,height,channels:3}})
const lum=(a,p)=>.25*a[p]+.65*a[p+1]+.1*a[p+2]
const corner={20:[431,68],21:[435,59],17:[469,62],16:[449,62],15:[449,62],14:[449,62],13:[449,62],12:[447,72],6:[448,67],10:[435,66],9:[438,67],8:[444,65],7:[442,65]}
function clean(a,w,h,strength){
 let b=Buffer.from(a),lut=Array.from({length:766},(_,i)=>Math.exp(-i*i/1650))
 for(let y=1;y<h-1;y++)for(let x=1;x<w-1;x++){
 let p=(w*y+x)*3,r=0,g=0,z=0,s=0
 for(let dy=-1;dy<=1;dy++)for(let dx=-1;dx<=1;dx++){
 let q=p+(dy*w+dx)*3,k=lut[Math.abs(a[q]-a[p])+Math.abs(a[q+1]-a[p+1])+Math.abs(a[q+2]-a[p+2])]*((dx?1:2)*(dy?1:2))
 r+=k*a[q];g+=k*a[q+1];z+=k*a[q+2];s+=k}
 let dl=lum(a,p)-(.25*r+.65*g+.1*z)/s
 for(let c=0;c<3;c++)b[p+c]=Math.round(clamp(a[p+c]+strength*([r,g,z][c]/s-a[p+c]+.32*dl)))
 }return b
}
function fillCorner(buf,w,h,n){
 if(!corner[n])return
 let [u,v]=corner[n];u=Math.floor(u*w/512);v=Math.ceil(v*h/1024)
 let a=Float32Array.from(buf)
 for(let y=0;y<v;y++)for(let x=u;x<w;x++){
 let p=(y*w+x)*3,t=(x-u+1)/(x-u+1+v-y)
 for(let c=0;c<3;c++)a[p+c]=(1-t)*a[(y*w+u-1)*3+c]+t*a[(v*w+x)*3+c]}
 for(let j=0;j<110;j++)for(let y=v-1;y>=0;y--)for(let x=u;x<w;x++){
 let p=(y*w+x)*3
 for(let c=0;c<3;c++,p++)a[p]+=.45*(a[p-3]+a[x<w-1?p+3:p]+a[y?p-w*3:p]+a[p+w*3]-4*a[p])}
 for(let y=0;y<v;y++)for(let p=(y*w+u)*3;p<(y+1)*w*3;p++)buf[p]=Math.round(clamp(a[p]))
}

const ids=[16,6,3,5,4,1,14,2]
const boxes=[
[282,133,741,133,282,840,741,840],
[309,193,766,184,332,904,771,899],
[314,190,764,198,309,888,762,892],
[305,145,747,147,319,853,766,854],
[281,139,717,143,281,820,714,820],
[319,227,760,229,320,824,760,823],
[26,105,1174,105,26,1952,1174,1952],
[320,202,778,209,305,816,776,823]]
async function build(j){
 const i=ids[j],src=require('./work/avn.json')[j], [l,t,r,u,L,T,R,U]=boxes[j]
 const {data:img,info}=await sharp(src).removeAlpha().toColourspace('srgb').raw().toBuffer({resolveWithObject:true})
 const width=Math.max(r-l,R-L),height=Math.max(T-t,U-u),input=Buffer.alloc(width*height*3)
 for(let y=0;y<height;y++)for(let x=0;x<width;x++){
 let k=x/(width-1),v=y/(height-1),X=(l+(r-l)*k)*(1-v)+(L+(R-L)*k)*v,Y=(t+(u-t)*k)*(1-v)+(T+(U-T)*k)*v
 let stride=info.width*3,p=Math.floor(Y)*stride+Math.floor(X)*3,dx=X%1,dy=Y%1
 for(let c=0;c<3;c++,p++)input[(y*width+x)*3+c]=Math.round((img[p]*(1-dx)+img[p+3]*dx)*(1-dy)+(img[p+stride]*(1-dx)+img[p+stride+3]*dx)*dy)
 }
 const soft=[.24,.23,.3,.23,.23,.34,.13,.24][j]
 let data=clean(input,width,height,j===1?.88:.5)
  if(j===0||j===6){
  const x0=j===0?386:945, y0=j===0?44:123
  for(let y=0;y<y0;y++)for(let x=x0;x<width;x++){
    const mix=clamp(Math.min(x-x0,y0-y)*1.0/(j===0?6:16),0,1)
    const a=(y*width+x)*3,b=(y*width+(j===0?x-101:width-1-x))*3
    for(let c=0;c<3;c++)data[a+c]=Math.round(data[b+c]*mix+data[a+c]*(1-mix))
  }
 }
 const w=768,h=1152,raw=rgb(w,h)
 let a=await sharp(data,rgb(width,height)).resize(w,h,{fit:'fill',kernel:'lanczos3'}).raw().toBuffer()
 if(soft>=.6)a=await sharp(a,raw).blur(.72).raw().toBuffer()
 const blur=s=>sharp(a,raw).blur(s).raw().toBuffer()
 const [fine,mid,wide]=await Promise.all([blur(.95),blur(.95+soft*1.75),blur(11)])
 const hist=new Uint32Array(256)
 for(let j=0;j<a.length;j+=3)hist[Math.round(lum(a,j))]++
 function pct(q){let s=0;for(let j=0;j<256;j++){s+=hist[j];if(s>=q*w*h)return j}}
 let lo=clamp(pct(.01)-4,0,18),hi=clamp(248-pct(.99),0,28)
 for(let p=0;p<a.length;p+=3){
 let y=lum(a,p),f=y-lum(fine,p),m=y-lum(mid,p),wideDiff=y-lum(wide,p)
 let edge=(f*.74+m*(.32+(soft>=.6?.57:.74)*soft))*clamp((Math.abs(m)-1)/5,0,1)
 let detail=27*Math.tanh(edge/27)+8*Math.tanh(wideDiff*(.012+.006*soft))
 let scale=y/255, tone=scale*hi*.64-(1-scale)*lo*.65+4*scale*(1-scale)*(4+14*(scale-.5))
 let sat=.072+.065*soft
 for(let c=0;c<3;c++){
 let z=a[p+c],delta=detail+tone+(z-y)*sat
 a[p+c]=Math.round(clamp(z+delta*clamp((delta>0?255-z:z)/27,0,1)))
 }}
 await sharp(a,raw).png().toFile('work/av/'+i+'.png')
 let tex=await sharp(a,raw).resize(512,1024,{fit:'fill',kernel:'lanczos3'}).ensureAlpha().raw().toBuffer()
 fs.writeFileSync('work/av/surface'+i+'.raw',tex)
}
;(async()=>{fs.mkdirSync('work/av',{recursive:true});for(let i=0;i<8;i++)await build(i)})()




