const sharp=require("sharp"),fs=require("fs");
const widths=JSON.parse(fs.readFileSync("nativewidth.json"));
fs.mkdirSync('work/nativeuv',{recursive:true});
async function atlas(i,w){
 const raw=fs.readFileSync('work/qraw/'+String(i).padStart(3,'0')+'.rgba'),s=w/1024;
 return sharp(raw,{raw:{width:768,height:1024,channels:4}}).resize(488*s,936*s,{fit:'fill',kernel:'lanczos3'}).extend({left:16*s,top:16*s,right:8*s,bottom:72*s,extendWith:'copy'}).raw().toBuffer();
}
async function pack(i){
 const w=widths[i],data=await atlas(i.startsWith('back')?0:i,w),out=[data];
 for(let h=w/2;h>=4;h/=2)out.push(await sharp(data,{raw:{width:w/2,height:w,channels:4}}).resize(h/2,h,{fit:'fill',kernel:'lanczos3'}).raw().toBuffer());
 fs.writeFileSync('work/nativeuv/'+i+'.raw',Buffer.concat(out))
}
widths.back1=1024;widths.back2=2048;
const ids=Object.keys(widths);
(async()=>{for(let i=0;i<ids.length;i+=5)await Promise.all(ids.slice(i,i+5).map(pack))})();
