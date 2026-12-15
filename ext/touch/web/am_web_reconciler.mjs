import {AM,AmInvalid,cl,isKindId,utf8Len,cssTransform} from "./am_web_codec.mjs";
import {EMPTY_LEDGER,ledgerRetain} from "./am_web_gestures.mjs";
import {fontCss,renderPlan} from "./am_web_measure.mjs";
export const AM_WEB_MAX_SENTINEL_PX=4194304;
const bad=(m)=>{throw new AmInvalid(""+m);},OA=Object.assign,ST=(e,s)=>OA(e.style,s),M=Math,abs="absolute";
export class AbortBreaker{
constructor(now){this.now=now;this.h=[];}
hit(){const t=this.now();return(this.h=this.h.filter((x)=>t-x<1e4).concat(t)).length>=3;}
}
export const emptyShadow=()=>({nodes:new Map(),root:0,stack:[]});
const cloneShadow=(sh)=>({...sh,stack:sh.stack.slice(),nodes:new Map([...sh.nodes].map(([k,n])=>[k,{...n,children:n.children.slice(),p:{...n.p},s:{...n.s},b:{...n.b}}]))});
export function prepare(patch,committed,ledger=EMPTY_LEDGER){
const sh=patch.reset?emptyShadow():cloneShadow(committed),N=sh.nodes,td=new Set(),cr=new Set(),st=new Set(),sc=[];
const get=(i)=>N.get(i)||bad(i),role=(i)=>i===sh.root||sh.stack.some((e)=>e.root===i);
for(const o of patch.ops){
const n=o.id?N.get(o.id):null,op=o.op;
if(op>7&&!n)bad(op);
switch(op){
case 1:if(n||(!patch.reset&&committed.nodes.has(o.id)))bad(1);N.set(o.id,{id:o.id,kind:o.kind,parent:0,children:[],p:{},s:{},b:{},f:null,lw:null});cr.add(o.id);break;
case 2:if(o.id&&(get(o.id).parent||role(o.id)))bad(2);sh.root=o.id;st.add(0);continue;
case 3:for(const e of o.entries)if(get(e.root).parent||e.root===sh.root)bad(3);sh.stack=o.entries;st.add(0);continue;
case 4:case 6:case 7:{
const p=get(o.parent),c=get(o.child),i=p.children.indexOf(o.child);
if(op===7){
if(c.parent||role(o.child))bad(7);
for(let a=p,d=0;a;a=N.get(a.parent),d++)if(a.id===o.child||d>256)bad(7);
}else{
if(c.parent!==o.parent||i<0)bad(op);
p.children.splice(i,1);c.parent=0;
}
if(op!==4){if(o.index>p.children.length)bad(op);p.children.splice(o.index,0,o.child);c.parent=o.parent;}
st.add(o.parent);continue;
}
case 5:if(!n||n.children.length||n.parent||role(o.id))bad(5);N.delete(o.id);td.delete(o.id);cr.delete(o.id);continue;
case 8:n.p[o.prop]=o.val;break;
case 9:if(o.prop>=108&&(n.kind!==12||(o.prop===108?!isKindId(o.str)||(n.s[108]??o.str)!==o.str:utf8Len(o.str)>8192||o.str.includes("\0"))))bad(9);n.s[o.prop]=o.str;break;
case 10:if(o.prop===108||(n.kind===6&&(o.prop===100||o.prop===13)))bad(10);delete n[o.prop>=100?"s":"p"][o.prop];break;
case 11:if(o.ev===18&&n.kind!==12)bad(11);if(o.handler)n.b[o.ev]=o.handler;else delete n.b[o.ev];break;
case 12:n.f=[o.x,o.y,o.w,o.h];break;
case 13:if(n.kind!==9||(n.lw&&n.lw.list!==o.list)||[...N.values()].some((m)=>m!==n&&m.lw?.list===o.list))bad(13);n.lw=o;break;
case 14:case 15:if(op===15?!patch.reset||n.kind!==8:n.kind!==8&&n.kind!==9)bad(op);sc.push(o);
}
td.add(o.id);
}
const seen=new Set(),walk=(id,d,lz)=>{
const m=N.get(id);if(!m||seen.has(id)||d>256||(m.kind===12&&(m.children.length||lz)))bad(0);
seen.add(id);m.children.forEach((c)=>walk(c,d+1,lz||m.kind===9));
};
[sh.root,...sh.stack.map((e)=>e.root)].forEach((r)=>r&&walk(r,1));
if(seen.size!==N.size)bad(0);
for(const m of N.values())if(m.kind===12&&!m.s[108])bad(108);
return{patch,sh,td,cr,st,sc,nextLedger:patch.reset?EMPTY_LEDGER:ledgerRetain(ledger,(id,k)=>!!N.get(id)?.b[k])};
}
export const sentinelPx=(q)=>M.min(q/16,AM_WEB_MAX_SENTINEL_PX);
export const fwdScroll=(l,m,p)=>(p<=0||m<=0||l<=0?0:l>=m?p:cl((l/m)*p,0,p));
export const invScroll=(p,m,mp,e)=>(mp<=0||m<=0||p<=0?0:p>=mp-e?m:cl(M.round((p/mp)*m),0,m));
export function sheetGeometry(vp,d){const large=M.max(0,vp.hQ4-vp.safeTopQ4-AM.AM_SHEET_TOP_MARGIN_Q4)/16;return{large,height:d?M.round(large/2):large};}
export class ModalHistory{
constructor(h,id,count,navPop){OA(this,{h,id,count,navPop,seq:0,active:0,cleanup:false});}
st(amModal,amBase,markerSeq){return{amModal,amBase,hostId:this.id,markerSeq};}
mark(fn){this.h[fn](this.st(true,false,this.active=++this.seq),"");}
base(s){this.h.replaceState({...s,...this.st(false,true,0)},"");}
push(){const s=this.h.state;if(!(s?.amBase&&s.hostId===this.id))this.base(s);this.mark("pushState");}
back(){this.cleanup=true;this.h.back();}
resume(){
const s=this.h.state;this.cleanup=false;
if(this.count())s?.amModal===true?this.mark("replaceState"):this.push();
else{this.active=0;if(s?.amModal===true)this.base(s);}
}
changed(prev,next){
if(this.cleanup)return;
if(!prev&&next&&!this.active)this.push();
else if(prev&&!next&&this.active){this.active=0;this.back();}
}
pop(ev){
const s=ev.state,n=this.count(),st=s?.amModal===true;
if(this.cleanup){this.cleanup=false;if(st)n?this.mark("replaceState"):this.back();else if(n)this.push();else this.active=0;}
else if(!n){if(st)this.back();}
else if(this.active&&!(st&&s.hostId===this.id&&s.markerSeq===this.active)){this.active=0;this.navPop(()=>this.settle());}
}
settle(){if(!this.cleanup&&!this.active&&this.count())this.h.state?.amModal===true?this.mark("replaceState"):this.push();}
dispose(){this.cleanup=true;this.active=0;const s=this.h.state;if(s?.hostId===this.id&&s.amModal===true)this.base(s);}
}
export function springEasing(c){
const z=c===2?.86:.62,w=2*M.PI,d=w*M.sqrt(1-z*z),p=[];
for(let i=0;i<15;i++){const t=i/15;p.push(+(1-M.exp(-z*w*t)*(M.cos(d*t)+(z*w/d)*M.sin(d*t))).toFixed(4));}
return`linear(${p.join(", ")}, 1)`;
}
const EASE="cubic-bezier(0.42, 0, 0.58, 1)";
const color=(v)=>`rgba(${v>>>24}, ${(v>>>16)&255}, ${(v>>>8)&255}, ${(v&255)/255})`;
const visual=(p)=>({transform:cssTransform(p[24]|0,p[25]|0,p[26]|0,p[23]??256),opacity:""+(p[8]??255)/255,backgroundColor:p[1]?color(p[1]):"",color:color(p[2]??255)});
const TX=["","fade","slide","sheet","alert"],txOf=(e,sh)=>{const m=sh.nodes.get(e.root)?.p[21];return TX[m>0&&m<3?m:m===0?0:e.pres+1]||"";};
const lKey=(e)=>`${e.screen}:${e.root}:${e.pres}`,px=(v)=>v/16+"px",TAGS={5:"button",6:"input",7:"img",10:"input"},SCR={overflowY:"auto",WebkitOverflowScrolling:"touch",touchAction:"pan-y",overscrollBehaviorY:"contain"},IT="text email text search password  done next search send".split(" ");
const syncKids=(b,k)=>{if(!b.insertBefore)return b.replaceChildren(...k);const s=new Set(k);for(const c of[...b.children])if(!s.has(c))c.remove();for(let i=0;i<k.length;i++)if(b.children[i]!==k[i])b.insertBefore(k[i],b.children[i]||null);};
export class Reconciler{
constructor(o){
OA(this,o,{els:new Map(),committed:emptyShadow(),vp:{wQ4:0,hQ4:0,safeTopQ4:0},layers:[],gen:0});
this.assetUrl||=(id)=>"./assets/"+id;
if(this.win?.getComputedStyle?.(o.mount)?.position==="static")o.mount.style.position="relative";
if(o.mount.style)o.mount.style.webkitTapHighlightColor="transparent";
(this.main=this.div(o.mount,{position:abs,inset:"0"})).className="am-m";
}
div(p,s){const d=this.doc.createElement("div");ST(d,s);p.appendChild(d);return d;}
red(){return!!this.win?.matchMedia?.("(prefers-reduced-motion: reduce)")?.matches;}
publish({patch,sh,td,cr,st,sc}){
const prev=this.committed,count=prev.stack.length,old=patch.reset?emptyShadow():prev,E=this.els,N=sh.nodes;
if(!patch.reset&&st.has(0)&&count>sh.stack.length)this.ghostPop(sh);
if(patch.reset)this.teardown();
for(const[id,r]of E)if(!N.has(id))this.drop(id,r);
for(const id of cr)this.create(N.get(id));
for(const p of st)if(N.has(p)){const kids=N.get(p).children;syncKids(E.get(p).box,kids.map((c)=>E.get(c).el));if(this.gestures)for(const c of kids)if(!cr.has(c)&&old.nodes.get(c)?.parent!==p)this.syncG(c,N);}
const fQ=[];
for(const id of td)if(N.has(id))this.apply(N.get(id),old.nodes.get(id),cr.has(id),fQ);
for(const o of sc){const r=E.get(o.id);if(r?.list&&(o.op===15||o.jump>r.list.jump)){r.list.jump=o.jump;this.setScroll(r,o.target,o.op===14);}}
if(st.has(0)||patch.reset)this.present(sh,patch.reset);
else this.layers.forEach((l,i)=>this.sizeL(l,sh.stack[i],sh));
for(const[el,fc]of fQ)fc?el.focus?.():el.blur?.();
this.committed=sh;this.cb.modalChanged(count,sh.stack.length);
}
syncG(id,N){const n=N.get(id),el=this.els.get(id)?.el;if(!n||!el)return;if(el.amG)this.gestures.sync(el,id,n.b);for(const c of n.children)this.syncG(c,N);}
ghostPop(sh){
const top=this.layers.at(-1),tx=top?.dataset?.amTx;
if(!top||!tx||!top.cloneNode||this.red()||sh.stack.some((e)=>lKey(e)===top.amK))return;
const g=top.cloneNode(true),rm=(x)=>{x.removeAttribute?.("role");x.removeAttribute?.("data-am-id");for(const c of x.children||[])rm(c);};
rm(g);g.inert=true;g.style.zIndex="1090";g.className="am-l am-out";this.mount.appendChild(g);
const done=()=>g.remove();g.addEventListener?.("animationend",done,{once:true});setTimeout(done,380);
}
create(n){
const k=n.kind,el=this.doc.createElement(TAGS[k]||"div"),r={el,box:el};
ST(el,{position:abs,boxSizing:"border-box",margin:"0",padding:"0"});
if(k===10)el.type="checkbox";
if(k===5)el.type="button";
if(k===7){el.draggable=false;el.alt="";el.decoding="async";}
if(k===8||k===9){
ST(el,SCR);el.dataset.amScr="1";
r.box=this.div(el,{position:"relative",width:"100%"});
if(k===9){el.setAttribute("role","list");(r.track=r.box).style.overflow="hidden";r.box=r.win=this.div(r.track,{position:abs,left:"0",top:"0",width:"100%"});}
r.list={gen:0,seq:0,jump:0,exp:null,touch:0,act:0};
const ps={passive:true};
el.addEventListener("scroll",()=>this.onScroll(n.id,r),ps);
el.addEventListener("touchstart",(e)=>{r.list.exp=null;r.list.touch=e?.touches?e.touches.length:1;r.list.act=this.cb.now()+650;},ps);
for(const t of["touchend","touchcancel"])el.addEventListener(t,(e)=>{r.list.touch=e?.touches?e.touches.length:0;r.list.act=this.cb.now()+650;},ps);
for(const t of"pointerdown wheel keydown".split(" "))el.addEventListener(t,()=>{r.list.exp=null;},ps);
}
el.dataset.amId=n.id;this.els.set(n.id,r);
}
apply(n,prev,fresh,fQ){
const r=this.els.get(n.id),p=n.p,str=n.s,k=n.kind,text=str[100]??"",v=visual(p),el=this.mount.amHook?.(n,r)||r.el,fz=p[3]??224,fw=p[4]??400;
if(n.f)ST(el,{left:px(n.f[0]),top:px(n.f[1]),width:px(n.f[2]),height:px(n.f[3])});
ST(el,{...v,font:fontCss(fz,fw),borderRadius:px(p[5]|0),border:p[6]?`${px(p[6])} solid ${color(p[7]|0)}`:"",zIndex:""+(p[9]|0),textAlign:["left","center","right"][p[15]|0],transformOrigin:"50% 50%",transform:!p[23]&&!p[24]&&!p[25]&&!p[26]?"":v.transform});
if(k!==8&&k!==9&&k!==4)el.style.overflow=p[12]?"hidden":"visible";
if(TAGS[k])el.disabled=p[11]===0;
if(k===10)el.checked=p[10]===1;
for(const[a,i]of[["aria-label",103],["role",104],["data-testid",105]])if(k!==9||i!==104)str[i]===undefined?el.removeAttribute(a):el.setAttribute(a,str[i]);
if(k===4&&n.f)renderPlan(el,this.measurer.planFor(n.id,text,fz,fw,p[14]|0,n.f[2]));
if(k===5)el.textContent=text;
if(k===6){
const it=p[30]|0,fc=p[32]|0,tp=IT[it]||"text";
if(el.type!==tp){el.amIme=0;el.type=tp;}
el.inputMode=it===2?"numeric":"";el.enterKeyHint=IT[5+(p[31]|0)]||"";el.placeholder=str[101]??"";
if(!el.amIme&&(this.doc.activeElement!==el||(p[13]|0)&1))el.value=text;
if((prev?.p[32]|0)!==fc)fQ?fQ.push([el,fc]):(fc?el.focus?.():el.blur?.());
}
if(k===7){
if(/^[\w.-]+(\/[\w.-]+)*$/.test(str[102]||"")&&!str[102].includes("..")){const u=this.assetUrl(str[102]);if(el.amSrc!==u)el.src=el.amSrc=u;}
el.style.objectFit=["contain","cover","fill"][p[18]|0]||"contain";
}
if(k===8)r.box.style.height=px(p[17]|0);
if(k===9&&n.lw)this.listWindow(n.lw,r,fresh);
if(k===12)this.native(n,prev,fresh,r);
if(this.gestures&&(Object.keys(n.b).length||el.amG))this.gestures.sync(el,n.id,n.b);
if(!fresh&&prev)this.animate(r,p,visual(prev.p),v,prev.parent!==n.parent);
}
animate(r,p,a,b,mv){
const d=p[27]|0,c=p[28]|0,el=r.el,tC=a.transform!==b.transform;
if(d&&!mv&&(!el.animate||(!tC&&a.opacity===b.opacity&&a.backgroundColor===b.backgroundColor&&a.color===b.color)))return;
const cs=(r.anim?.playState==="running"||r.anim2?.playState==="running")&&this.win.getComputedStyle?.(el);
const[t,o,bg,fg]=["transform","opacity","backgroundColor","color"].map((k)=>(cs&&cs[k])||a[k]);
r.anim?.cancel();r.anim2?.cancel();r.anim=r.anim2=null;
if(!d||mv)return;
const red=this.red();
if(tC&&!red)r.anim=el.animate([{transform:t},{transform:b.transform}],{duration:d,easing:c>1?springEasing(c):c?EASE:"linear"});
r.anim2=el.animate([{opacity:o,backgroundColor:bg,color:fg},{opacity:b.opacity,backgroundColor:b.backgroundColor,color:b.color}],{duration:red?M.min(150,d):d,easing:c?EASE:"linear"});
}
native(n,prev,fresh,r){
const cfg=n.s[109]??"",w=n.f?n.f[2]/16:0,h=n.f?n.f[3]/16:0;
if(fresh||!r.nat){
const nat=(r.nat={mount:++this.gen,bind:++this.gen,scope:new AbortController()}),f=this.registry?.view(n.s[108]),m=nat.mount;
if(f)try{
const i=nat.inst=f.create(n.s[108],{signal:nat.scope.signal,emitEvent:(c,a1,a2,s,ev)=>this.cb.native(n.id,nat,m,c,a1,a2,s,ev)});
r.el.appendChild(i.el);i.updateConfig(cfg);i.setFrame(w,h);
}catch{this.kill(r,true);}
return;
}
const nat=r.nat,cfgC=(prev?.s[109]??"")!==cfg,i=nat.inst;
if((prev?.b[18]|0)!==(n.b[18]|0))nat.bind=++this.gen;
if(i)try{if(cfgC)i.updateConfig(cfg);if(cfgC||String(prev?.f)!==String(n.f))i.setFrame(w,h);}catch{this.kill(r,true);}
}
kill(r,destroy){const nat=r.nat,i=nat.inst;nat.mount=nat.bind=-1;nat.inst=null;nat.scope.abort();if(destroy)try{i?.destroy();}catch{}r.el.replaceChildren();}
drop(id,r){this.gestures?.drop(id,r.el);if(r.nat)this.kill(r,!!r.nat.inst);r.el.remove();this.measurer?.unpin(id);this.els.delete(id);}
teardown(){
for(const[id,r]of[...this.els])this.drop(id,r);
for(const l of[...(this.mount.children||[])])if(l!==this.main)l.remove();
this.layers=[];this.main.replaceChildren();this.main.className="am-m";this.committed=emptyShadow();
}
sizeL(l,e,sh){
const n=sh.nodes.get(e.root),s=e.pres===2,kb=this.vp.kb|0;
l.style.bottom=kb?kb+"px":"0";
if(s)l.style.height=sheetGeometry(this.vp,n.p[29]|0).height+"px";
if(l.firstChild)l.firstChild.style.height=s&&n?.f?px(n.f[1]+n.f[3]):"100%";
}
present(sh,reset){
const m=this.els.get(sh.root)?.el,prev=new Map(this.layers.map((l)=>[l.amK,l])),red=this.red();
if(m?this.main.firstChild!==m:this.main.firstChild)this.main.replaceChildren(...(m?[m]:[]));
const next=sh.stack.map((e,i)=>{
const k=lKey(e),tx=txOf(e,sh);
let l=prev.get(k);
if(l)prev.delete(k);
else{
l=this.div(this.mount,{position:abs,left:"0",right:"0",...SCR,...(e.pres===2?{}:{top:"0"})});
l.amK=k;l.setAttribute("role","dialog");
l.addEventListener("keydown",(ev)=>ev.key==="Escape"&&this.cb.navPop(()=>{}));
this.div(l,{position:"relative",width:"100%"}).appendChild(this.els.get(e.root).el);
const a=!reset&&tx&&!red;
l.className=a?"am-l am-in":"am-l";
if(a)l.addEventListener?.("animationend",()=>{if(l.className==="am-l am-in")l.className="am-l";},{once:true});
}
l.style.zIndex=""+(1000+i);l.setAttribute("aria-label",e.title);
if(tx)l.dataset.amTx=tx;else delete l.dataset.amTx;
this.sizeL(l,e,sh);return l;
});
for(const l of prev.values())l.remove();
const t=next.at(-1)?.dataset?.amTx||"";
this.main.className=next.length&&t?"am-m am-u-"+t:"am-m";
next.forEach((l,i)=>{if(l.className!=="am-l am-in")l.className=i<next.length-1&&t?"am-l am-u-"+t:"am-l";});
this.layers=next;
}
metrics(r){
const c=r.lw?.contentH||0,el=r.el;
return{scaled:c/16>AM_WEB_MAX_SENTINEL_PX,maxPhys:M.max(0,el.scrollHeight-el.clientHeight),maxLog:M.max(0,c-el.clientHeight*16),eps:M.max(1,1/(this.win.devicePixelRatio||1))};
}
toLog(r,phys){const m=this.metrics(r);return m.scaled?invScroll(phys,m.maxLog,m.maxPhys,m.eps):M.round(phys*16);}
setScroll(r,log,force){
const L=r.list,m=this.metrics(r);
if(!force&&(L.touch||this.cb.now()<L.act))return this.place(r);
if(force){L.touch=0;L.act=0;}
r.el.scrollTop=m.scaled?fwdScroll(log,m.maxLog,m.maxPhys):cl(log,0,r.lw?m.maxLog:Infinity)/16;
L.exp={gen:L.gen,top:r.el.scrollTop,until:this.cb.now()+100};
this.place(r);
}
place(r){if(r.lw){const m=this.metrics(r),top=r.el.scrollTop,y=m.scaled?top-(this.toLog(r,top)-r.lw.origin)/16:r.lw.origin/16;if(r.winY!==y){r.winY=y;r.win.style.transform=`translate3d(0, ${y}px, 0)`;}}}
listWindow(lw,r,fresh){
if(r.list.gen!==lw.scrollGen)r.list.seq=0;
r.lw=lw;r.list.gen=lw.scrollGen;r.track.style.height=sentinelPx(lw.contentH)+"px";
if(fresh){r.list.jump=lw.jump;this.setScroll(r,lw.restore,0);}else this.place(r);
}
onScroll(id,r){
const L=r.list,top=r.el.scrollTop,t=this.cb.now(),e=L.exp;
this.place(r);L.exp=null;
if(e&&M.abs(top-e.top)<=1&&t<=e.until&&L.gen===e.gen)return;
L.act=t+650;
const log=this.toLog(r,top);
L.seq++;
this.cb.emitContinuous({kind:6,target:id,handler:this.cb.bound(id,6),arg0:log,arg1:r.el.clientHeight*16,arg2:0,arg3:this.cb.epoch(),arg4:r.lw?L.gen:0,aux:L.seq});
}
}
