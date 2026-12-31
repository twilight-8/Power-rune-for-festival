const fs=require('fs'),read=f=>fs.readFileSync('tools/'+f+'.csv','utf8').trim().split('\n').slice(1).map(l=>l.split(','));
const pts=read("buff-pcb-442"),old=read("buff-christmas-262-pcb");
const pi=Math.PI,cream='#fff6df',ice='#63bbff',clamp=x=>Math.max(0,Math.min(1,x)),pcb=pts.map(v=>[+v[6],-v[7]]);
let gold='#ff9610',red='#ff2020',wh='#ffd730',amber='#ff7900',pink='#ff7971',lemon='#ffb607',dim='#996b38',tau=Math.PI*2;
function shape(b,x,y,i){
let X=Math.abs(x),r=Math.hypot(x,y),e=(a,b,w,h)=>((x-a)/w)**2+((y-b)/h)**2<1;
if(!b)return {'0x02360D':'#22e779','0x580107':'#ff1c2b','0x580A0F':'#ff4950'}[old[i][10]];
if(b==1){
let a=Math.abs((Math.atan2(y,x)+tau*1.35)%(tau/5)-tau/10);
if(r*(Math.cos(a)+2.53*Math.sin(a))<158)return r>100?lemon:Math.sin(5*Math.atan2(x,-y))>0?gold:'#ffdb58'
}
if(b==2){
if(y<-106&&X<10)return red;
if(X<54&&(Math.abs(y+91)<13||Math.abs(y-69)<11))return gold;
if(y>80&&X<12+(y-80)*.34)return y<100?red:gold;
let v=((y+11)/73)**2;
if((x/102)**2+v<1)return Math.abs(X-56*Math.sqrt(1-v))<10?'#ff9120':X>75?'#ef1324':'#ff3531'
}
if(b==3){
let best=9.8,ink;
for(let [cx,cy,R,N,off] of [[0,-17,130,13,.21]]){
let dx=x-cx,dy=y-cy;
if(Math.hypot(dx,dy)<35)return wh;
for(let n=0;n<N;n++){
let a=n*tau/N+off,L=R*(n%2?.83:1);
for(let t=.24;t<1.04;t+=.075){
let d=Math.hypot(dx-L*t*Math.cos(a),dy-L*(t*Math.sin(a)+.65*t*t-.31*t));
if(d<best){best=d;ink=t<.49?lemon:[red,amber,gold,'#ff520b'][n%4]}
}
}
}return ink
}
if(b==4){if(e(50,-58,15,15))return amber;
if((e(52,-68,36,45)&&x<62&&y<-49&& !e(48,-94,23,24)) || (y<-65&&y>-118&&Math.abs(x-78-(y+65)*.47)<(y+118)*.22+6))return amber;
if(e(84,-39,12,12))return;
if(e(108,-11,13,12))return pink;
if(e(77,-33,39,43)||e(93,-17,28,24))return '#ffc58e';
if(e(32,-6,13,38)||e(-8,-29,48,11))return red;
if(e(-22,9,73,44)||e(-48,-16,33,30)||e(-8,-16,33,32)||e(-101,-13,16,17))return wh;
for(let a of [-61,16])if(Math.abs(x-a)<15&&y>18&&y<88)return y>67?gold:wh;
}
}
function emblem(b,x,y,i){let gold='#ffb52d',red='#ff3035',wh='#fff6df',amber='#ff8117',pink='#ff7971',lemon='#ffe989',dim='#996b38',tau=Math.PI*2;
function shape(b,x,y,i){
let X=Math.abs(x),r=Math.hypot(x,y),e=(a,b,w,h)=>((x-a)/w)**2+((y-b)/h)**2<1;
if(!b)return {'0x02360D':'#22e779','0x580107':'#ff1c2b','0x580A0F':'#ff4950'}[old[i][10]];
if(b==1){
let a=Math.abs((Math.atan2(y,x)+tau*1.35)%(tau/5)-tau/10);
if(r*(Math.cos(a)+2.53*Math.sin(a))<158)return r>100?lemon:Math.sin(5*Math.atan2(x,-y))>0?gold:'#ffdb58'
}
if(b==2){
if(y<-106&&X<10)return red;
if(X<54&&(Math.abs(y+91)<13||Math.abs(y-69)<11))return gold;
if(y>80&&X<12+(y-80)*.34)return y<100?red:gold;
let v=((y+11)/73)**2;
if((x/102)**2+v<1)return Math.abs(X-56*Math.sqrt(1-v))<10?'#ff9120':X>75?'#ef1324':'#ff3531'
}
if(b==3){
let best=9.8,ink;
for(let [cx,cy,R,N,off] of [[0,-17,130,13,.21]]){
let dx=x-cx,dy=y-cy;
if(Math.hypot(dx,dy)<35)return wh;
for(let n=0;n<N;n++){
let a=n*tau/N+off,L=R*(n%2?.83:1);
for(let t=.24;t<1.04;t+=.075){
let d=Math.hypot(dx-L*t*Math.cos(a),dy-L*(t*Math.sin(a)+.65*t*t-.31*t));
if(d<best){best=d;ink=t<.49?lemon:[red,amber,gold,'#ff7241'][n%4]}
}
}
}return ink
}
if(b==4){if(e(50,-58,15,15))return amber;
if((e(52,-68,36,45)&&x<62&&y<-49&& !e(48,-94,23,24)) || (y<-65&&y>-118&&Math.abs(x-78-(y+65)*.47)<(y+118)*.22+6))return amber;
if(e(84,-39,12,12))return;
if(e(108,-11,13,12))return pink;
if(e(77,-33,39,43)||e(93,-17,28,24))return '#ffc58e';
if(e(32,-6,13,38)||e(-8,-29,48,11))return red;
if(e(-22,9,73,44)||e(-48,-16,33,30)||e(-8,-16,33,32)||e(-101,-13,16,17))return wh;
for(let a of [-61,16])if(Math.abs(x-a)<15&&y>18&&y<88)return y>67?gold:wh;
}
}
return shape(b,x,y,i)}
let smooth=x=>(x=Math.max(0,Math.min(1,x)),x*x*(3-2*x));
let sets=[13,10,15,11,12].map((N,b)=>pts.map((v,i)=>{
 let x=+v[6],y=-v[7],r=Math.hypot(x,y),d=Math.hypot(x,y+17)/157,col
 if(i>=262)col=r<171&&Math.abs(x)>69?dim:null
 else if(!b)col=shape(3,x,y,i)
 else{
 let best=9.6;
 for(let n=0;n<N;n++){
 let a=n*tau/N+.21+b*.28,L=129*(n%2?[1,.75,.84,.95,.7][b]:1)
 for(let t=.22;t<1.04;t+=.06){
 let angle=a+[0,.37,0,-.45,.1][b]*t
 let gap=Math.hypot(x-L*t*Math.cos(angle),y+17-L*(t*Math.sin(angle)+[0,.44,.9,.26,.58][b]*t*(t-.52)))
 if(gap<best){best=gap;col=t<.46?lemon:[[''],[red,amber,red,gold],[gold,amber,lemon],[amber,red,'#ff5612'],[red,gold,amber,gold]][b][n%([0,4,3,3,4][b])]}
 }}
 if(d<.22)col=wh
 }
 return {x,y,col,d,outer:i>=262}
}))

let panel,idx,buf;
const levels=[0,.07,.13,.19,.25,.31,.37,.44,.51,.58,.65,.72,.79,.86,.93,1];
const palette=["#000000","#ffac32","#ffd730","#fff6df","#63bbff","#ffc242","#ff8a19","#ffdf65","#ff2020","#ff5612","#22e779","#ffc58e","#ff7971","#ff7900","#ffb607","#ff9610","#ffffff"];
function dot(x,y,size,col,v){
 let l=Math.round(15*clamp(v*light));
 if(!l)return;
 let j=palette.indexOf(col);if(j<0&&palette.length>16){let best=Infinity;palette.forEach((a,i)=>{let dist=[1,3,5].reduce((s,k)=>s+(parseInt(a.slice(k,k+2),16)-parseInt(col.slice(k,k+2),16))**2,0);if(i&&dist<best){best=dist;j=i}})}
 if(j<0){j=palette.length;palette.push(col)}
 let key=(j-1)*16+l;
 if(key>255)throw Error('palette '+palette)
 if(!(idx>=0&&idx<882))throw Error('index '+idx)
 buf[panel][idx]=key;
}
const font={'0':[62,81,73,69,62],'1':[0,66,127,64,0],'2':[66,97,81,73,70],'3':[33,65,73,77,51],'4':[24,20,18,127,16],'5':[39,69,69,69,57],'6':[60,74,73,73,48],'7':[1,113,9,5,3],H:[127,8,8,8,127],A:[126,9,9,9,126],P:[127,9,9,9,6],Y:[3,4,120,4,3],N:[127,2,4,8,127],E:[127,73,73,73,65],W:[127,32,24,32,127],R:[127,9,25,41,70]};
function pixel(word,x,y){return !!((font[word[Math.floor(x/6)]]?.[x%6]||0)&(1<<y))}
let light=1;const frame=t=>{
 let u=t-19.6,p=t<16?0:t<19.6?(t-16)/1.2:t<26?3+u/1.2+u*u/15.36:11,
 n=Math.floor(p),f=p-n,k=Math.round(p),h=f<.5?f:f-1,j=clamp((Math.abs(h)-.09)/.41),lift=j*(2-j),active=k%5,
 rate=clamp(u/6.4),intro=t<16,end=t>=26,final=t>=31,rest=t>=36,fire=t>=10&&t<13,cd=t>=5&&t<10,
 word=t<5?'2026':end?'HAPPY NEW YEAR 2027   ':'2027',phase=t<5?'告别 2026':cd?'跨年倒计时':fire?'烟花绽放':intro?'你好 2027':rest?'熄灯间隔':final?'五叶迎新':end?'五羊齐跳':t<19.6?'顶部接跳':'加速奔跑';
 light=rest?0:1;
 if(end){h=0;lift=final?0:Math.sin((t-26)*pi)**2*.83;j=lift}
 let zoom=[],run=h*(362+610*h*h),lean=-.23*Math.tanh(8*h)*lift,squash=end?.1*(1-lift):.16*Math.exp(-((h-.035)**2)/.0028),stride=14*Math.sin(4*pi*h)*(1-lift);
 for(let b=0;b<5;b++){panel=(b+4)%5;
 let a=b*2*pi/5-(t-16)*pi/3,on=end||(!intro&&b===active),
 next=b===(n+1)%5,prev=b===n%5;
 let age=t-10-.16*b, chase=cd?t%1:fire?age/.23:((t*1.15-b*.2+2)%1.45)/.75,
 peak=fire?Math.exp(-(((age-.7)/.32)**2)):cd?(t%1)**5:final?.44:on?(.35+.65*Math.exp(-((h/.14)**2))*(end?1-lift:1)):0,
 gain=t>=16&&!end?.66+(on?.34*(1-smooth((Math.abs(h)-.25)/.25)):0):1;

 let reveal=t>=13&&t<16,order=(b+4)%5,dt=t-13-.405*order,arrive=smooth((dt-.23)/.13);
 if(reveal){chase=dt/.26;gain=.23+.77*arrive;peak=arrive*.68}
 for(let d of [-1,1])for(let i=0;i<60;i++){
 idx=762+(d<0?i:119-i);let z=i/59,pulse=Math.exp(-(((z-chase)/.21)**2));dot(d*(41+Math.min(z,.5)*168+Math.max(0,z-.5)*72),-91-z*391,4.6,pulse>.52?wh:"#ffac32",gain*(.36+.54*pulse+.09*peak))}
 for(let i=0;i<40;i++){
 let z=i/39,glow=Math.exp(-(((z-(prev?2*f:2*f-1))/.18)**2));
 for(let m=0;m<8;m++){
 idx=442+i*8+m;let v=Math.max(0,1-Math.abs(m-3.5)/4);
 if(reveal){
 let lead=dt/.26-z;
 if(lead>=-.09)dot((m-3.5)*9,-114-9*i,4.45,lead<.18?wh:gold,v*(.21+.79*Math.exp(-((lead/.25)**2))))
 }else if(intro||end){
 let ix=end?(i+word.length*6-Math.floor((t-26)*26)% (word.length*6))%(word.length*6):i-8;
 if(cd){if(z<=t%1&&m>=2&&m<=5)dot((m-3.5)*9,-114-9*i,4,gold,.8)}
 else if(fire){let q0=(t-10-.16*b)/.23-z;dot((m-3.5)*9,-114-9*i,4.4,q0<.15?wh:amber,Math.exp(-((q0/(q0<0?.085:.29))**2))*v)}
 else if(pixel(word,ix,m))dot((m-3.5)*9,-114-9*i,4.1,end?gold:cream,1)
 }else if(prev||next)dot((m-3.5)*9,-114-9*i,3.8,glow>.25?cream:gold,v*(.09+glow));
 else if(m===3||m===4)dot((m-3.5)*9,-114-9*i,3,ice,.13)
 }}
 for(let i=0;i<pcb.length;i++){
 idx=i;let [x,y]=pcb[i],r=Math.hypot(x,y);
 if(i>=262){
 let angle=Math.atan2(x,-y),swirl=(angle*2-t*4.5+b*1.25),beam=(.5+.5*Math.cos(swirl))**5,
 rim=clamp((r-161)/38),twinkle=(.5+.5*Math.sin(i*27.4+t*5.3))**9,
 hot=beam+.35*peak+.2*twinkle,inner=r<164;
 let lum=(inner?.64:.33+.13*rim)+.34*beam+.18*twinkle+.22*peak;
 let tone=hot>.7?'#ffdf65':inner?'#ffc242':rim>.54?'#ff8a19':'#ffac26';
 dot(x,y,inner?5.9:5.35,tone,lum*gain);continue
 }
 if(reveal){
 if(arrive>0){
 if(order===4){
 let squash=.16*Math.exp(-(((t-16)/.065)**2));
 let body=emblem(4,x,(y-11-70*squash)/(1-squash),i);
 if(body)dot(x,y,6.6,body,arrive)
 }else{
 let X=x*Math.cos(a)-y*Math.sin(a),Y=x*Math.sin(a)+y*Math.cos(a);
 let dist=999
 function line(x1,y1,x2,y2){
 let dx=x2-x1,dy=y2-y1,q=clamp(((X-x1)*dx+(Y-y1)*dy)/(dx*dx+dy*dy))
 dist=Math.min(dist,Math.hypot(X-x1-q*dx,Y-y1-q*dy))
 }
 if(order===1){
 dist=Math.abs(Math.hypot(X,Math.max(0,Math.abs(Y)-36))-61)
 }else if(order===3){line(-64,-94,65,-94);line(65,-94,-29,97)}
 else{line(-60,-94,60,-94);line(60,-94,60,-2);line(-60,0,60,0);line(-60,0,-60,94);line(-60,94,60,94)}
 let v=clamp((26-dist)/10)
 if(v)dot(x,y,7.4,dist<10?'#ffdf62':'#ffb225',arrive*v)
 }
 }
 continue
 }
 if(fire){
 let {d,col,outer}=sets[b][i],q0=t-10-.16*b;
 if(col)dot(x,y,outer?6:7,col,outer?.55:smooth((q0-.23-.39*d**1.4)/.065)*(1-smooth((q0-.98-.65*d)/.19)))
 continue
 }

  let col=ice,v=.052;
 if(final){
 let ink=panel===3?shape(3,x,y,i):emblem(panel,x,y,i);
 if(ink){col=ink;v=1}
 if(b===Math.floor(t-30)%5)zoom.push([x,y,col,v])
 }else if(intro){
 let X=x*Math.cos(a)-y*Math.sin(a),Y=x*Math.sin(a)+y*Math.cos(a),ang=Math.atan2(Y,X);
 if(cd){
 let xx=Math.floor(X/31+2.5),yy=Math.floor(Y/31+3.5);
 if(yy>=0&&yy<7&&pixel(String(10-Math.floor(t)),xx,yy)){col=cream;v=1}
 if(r>129){col=gold;v=(ang+2.5*pi)%(2*pi)<2*pi*(1-t%1)?1:.06}
 }else{
 let wave=r-((t<5?t:t-13)*158%189-10);
 if(r<73+32*Math.cos(5*(ang+pi/2))){col=t<5?ice:gold;v=.62+.33*Math.sin(t*4+r*.05)}
 if(Math.abs(wave)<14){col=t<5?'#ffffff':cream;v=1}
 
 }
 if(b===0)zoom.push([x,y,col,v])
 }else if(on){

 let dx=x-run,dy=y+64*lift-11-70*squash; 
 let sx=dx*Math.cos(lean)+dy*Math.sin(lean),sy=(dy*Math.cos(lean)-dx*Math.sin(lean))/(1-squash);
 if(sy>25)sx+=Math.sign(sx+21)*(stride-23*lift)*clamp((sy-25)/48);
 let body=emblem(4,sx,sy,i);
 if(body){col=body;v=1}
 else if(h>=0&&h<.25){col=gold;v+=.8*Math.exp(-(((r-50-410*h)/13)**2))}
 if(!body&&r>115&&j>.45){col=gold;v+=j*.62*Math.max(0,Math.sin(5*i+t*18))}
 if(b===active)zoom.push([x,y,col,v])
 }else{
 let ang=Math.atan2(y,x);
 if((i+b*9)%17===0){v=.15+.38*(.5+.5*Math.sin(i+t*3));col=cream}
 if(r>128)v=.25;
 if(r<62+18*Math.cos(5*ang+pi/2)&&r>15){v=.27;col=gold}
 if(next&&f<.5&&r>93){v+=f*1.5;col=gold}
 }
 dot(x,y,6.6,col,v)
 }
 }
}

let files=Array.from({length:5},()=>Buffer.alloc(900*882));
for(let f=0;f<900;f++){
 buf=files.map(x=>x.subarray(f*882,(f+1)*882));frame(f/25);
}
const rgb=Array.from({length:256},(_,n)=>{
 let hex=palette[1+(n>>4)]||'#000000';
 return [1,3,5].map(i=>Math.round(parseInt(hex.slice(i,i+2),16)*levels[n%16]*32/255))
});
function contrast(rgb,id,f,i,panel){
 const [r,g,b]=rgb;
 const t=f/25, hue=id>>4,level=id&15;
 if(t<5||!id)return rgb;
 let gain=1,exponent=1;
 if(i>=762){gain=.37;exponent=1.26}
 else if(i>=442){gain=t>=16&&t<26?(level<=2?0:.56):.68;exponent=1.12}
 else if(i>=262){gain=t>=16&&t<26?.26:.34;exponent=1.19}
 else if(t<10){
   if(hue===2)return rgb; // countdown remains V1 white
   gain=hue===3?0:.37;
 }else if(t<13||(t>=31&&panel===3)){
   gain=hue===7?1:hue===8?.88:.60;
   exponent=hue===7?2:1.35;
 }else if(t<16){return rgb}
 else if(t<31){
   if(level<15||hue===14||hue===3){gain=level===1?0:.18}
   else if(hue===2)gain=.88;
   else exponent=1.75;
 }else if(hue===3){gain=0}
 else if(hue===2){gain=.88}
 else exponent=1.72;
 const peak=Math.max(...rgb);
 return peak?rgb.map(v=>Math.round(peak*gain*Math.pow(v/peak,exponent))):rgb;
}

// Opening per-frame, then per-second palette banks preserve the preview's integer PWM values.
const xy=pcb.map(([x,y])=>[x,y-665]);
for(let i=0;i<40;i++)for(let m=0;m<8;m++)xy.push([(m-3.5)*9,-114-9*i]);
for(let i=0;i<120;i++){
 const z=Math.min(i,119-i)/59;
 xy.push([(i<60?-1:1)*(41+Math.min(z,.5)*168+Math.max(0,z-.5)*72),-91-z*391]);
}
const banks=Array.from({length:156},()=>new Map([[0,0]]));
for(let f=0;f<900;f++){
 const t=f/25,u=t-19.6,p=t<19.6?(t-16)/1.2:3+u/1.2+u*u/15.36,bank=banks[f<125?f:120+Math.floor(t)];
 for(let b=0;b<5;b++){
  const panel=(b+4)%5,data=files[panel],idle=f>=400&&f<650&&b!==Math.round(p)%5;
  for(let i=0;i<882;i++){
   const offset=f*882+i,id=data[offset];
   let c;
   if(f<125){
    const q=clamp((4.92-3.32*Math.min(1,Math.hypot(...xy[i])/875)-t)/1.04);
    c=rgb[id].map(v=>Math.round(v*q*q*(3-2*q)));
   }else if(idle&&i<442)c=i<262?[0,0,0]:[2,1,0];
   else c=contrast(rgb[id],id,f,i,panel);
   const key=c[0]*65536+c[1]*256+c[2];
   if(!bank.has(key))bank.set(key,bank.size);
   if(bank.size>256)throw Error('palette overflow '+f);
   data[offset]=bank.get(key);
  }
 }
}
files.forEach((x,j)=>fs.writeFileSync('assets/P'+(j+1)+'.bin',x));
const flat=[],offsets=[];
for(const bank of banks){
 offsets.push(flat.length);
 for(const x of bank.keys())flat.push('{'+[x>>16,(x>>8)&255,x&255]+'}');
}
if(flat.length>65535)throw Error("palette offset");
fs.writeFileSync('assets/colors.h','static const uint16_t offsets[]={'+offsets.join(',')+'};\nstatic const uint8_t rgb[][3]={'+flat.join(',')+'};\n');
