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
   if(r<=39)continue;
   let f=Math.min(1,(r-39)/4, (54-Math.max(x,y))/10);
   let p=off(x,y),q=off(Math.round(45-dx*39/r),Math.round(45-dy*39/r));
   for(let c=0;c<3;c++)a[p+c]=Math.round(src[p+c]*(1-f)+src[q+c]*f);
  }
 }
 if(i)await sharp(a,{raw:{width:w,height:h,channels:4}}).resize(736,1024,{fit:'fill'}).jpeg({quality:99,chromaSubsampling:'4:4:4'}).toFile("work/qbuild/scripts/CardLabArt/"+id+".jpg");
 fs.writeFileSync(dir+id+".rgba",a);
}
(async()=>{for(let i=0;i<=480;i+=5)await Promise.all(Array.from({length:Math.min(5,481-i)},(_,j)=>render(i+j)));})();
