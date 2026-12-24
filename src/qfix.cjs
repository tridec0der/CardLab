const sharp=require("sharp");
const fs=require("fs");
const dir="work/qraw/";
fs.mkdirSync("work/qbuild/scripts/CardLabArt",{recursive:true});
fs.mkdirSync(dir,{recursive:true});
async function render(i){
 let id=String(i).padStart(3,"0"), back=i===0;
 let w=768,h=1024;
 let a=await sharp("work/art/"+(back?"back.png":id+".jpg")).removeAlpha().resize(w,h,{fit:'fill',kernel:'lanczos3'}).ensureAlpha().raw().toBuffer();
 // Clamp corner UVs to the solid border strip without cropping card text.
 for(let right of [0,1]) for(let bottom of [0,1]){
  const off=(x,y)=>4*((bottom?h-1-y:y)*w+(right?w-1-x:x));

  // Extend each border along its local radius. Blend into straight sides.
  const src=Buffer.from(a);
  for(let x=0;x<54;x++)for(let y=0;y<54;y++){
   let dx=45-x,dy=45-y,r=Math.hypot(dx,dy);
   if(r<=33)continue;
   let f=Math.min(1,(r-33)/6, (54-Math.max(x,y))/10);
   let p=off(x,y),q=off(Math.round(45-dx*33/r),Math.round(45-dy*33/r));
   let lum=Math.min(...src.slice(q,q+3));
   let m=Math.max(0,Math.min(1,(r-37)/21));
   let k=lum>220?1-m*(1-217/lum):1;
   for(let c=0;c<3;c++)a[p+c]=Math.round(src[p+c]*(1-f)+src[q+c]*f*k);
  }
 }
 if(i)await sharp(a,{raw:{width:w,height:h,channels:4}}).resize(736,1024,{fit:'fill'}).jpeg({quality:99,chromaSubsampling:'4:4:4'}).toFile("work/qbuild/scripts/CardLabArt/"+id+".jpg");
 fs.writeFileSync(dir+id+".rgba",a);
}
(async()=>{for(let i of [145, 168, 182, 185, 191, 194, 195, 199, 201, 204, 206, 207, 211, 215, 217, 222, 237, 239, 241, 242, 246])await render(i)})();