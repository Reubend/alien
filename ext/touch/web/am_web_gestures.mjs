import {packVel,capUtf8,cl,nf} from "./am_web_codec.mjs";
const TAP=2,LONG=3,TEXT=4,TOGGLE=5,PINCH=15,PAN=16,DTAP=17;
const OA=Object.assign,FZ=Object.freeze,G=globalThis,M=Math;
export const touchActionFor=(pinch,pan)=>(pan?"none":"pan-y");
export class ActivationPermit{#l=1;tryConsume(){return!!(this.#l&&!(this.#l=0));}revoke(){this.#l=0;}}
export const issuePermit=(ev,nav=G.navigator)=>(ev?.isTrusted===true&&/^(click|pointerup|touchend|keydown)$/.test(ev.type)&&ev.eventPhase!==0&&nav?.userActivation?.isActive!==false?new ActivationPermit():null);
export const EMPTY_LEDGER=FZ([]);
const frz=(l,n)=>(n.length===l.length?l:n.length?FZ(n):EMPTY_LEDGER);
export const ledgerRetain=(l,keep)=>frz(l,l.filter((e)=>keep(e[0],e[1])));
export const ledgerRemove=(l,id,k)=>ledgerRetain(l,(i,j)=>i!==id||j!==k);
export const ledgerAdd=(l,id,k)=>(l.some((e)=>e[0]===id&&e[1]===k)?l:FZ([...l,FZ([id,k])]));
export const buildCancelBatch=(l,b,ep)=>l.filter(([id,k])=>(k===PINCH||k===PAN)&&b(id,k)).map(([id,k])=>({kind:k,target:id,handler:b(id,k),arg0:k===PINCH?256:0,arg1:0,arg2:0,arg3:ep,arg4:3,aux:0}));
export class Coalescer{
constructor(sink,raf=G.requestAnimationFrame||((f)=>setTimeout(f,16))){OA(this,{q:[],sink,raf});}
push(r){
r.c=r.kind===6||r.arg4===1;
const i=r.c?this.q.findIndex((x)=>x.c&&x.target===r.target&&x.kind===r.kind):-1;
if(i<0)this.q.push(r);else this.q[i]=r;
if(!this.armed){this.armed=1;this.raf.call(G,()=>this.flush());}
}
flush(){const q=this.q;this.q=[];this.armed=0;if(q.length)this.sink(q);}
clear(){this.q=[];}
}
const dist=(a,b)=>M.hypot(a.x-b.x,a.y-b.y),mid=(a,b)=>({x:(a.x+b.x)/2,y:(a.y+b.y)/2}),pt=(e)=>({x:nf(e.clientX),y:nf(e.clientY)});
const isNat=(x,s)=>{for(;x&&x!==s;x=x.parentNode){if(/^(INPUT|TEXTAREA|SELECT)$/.test(x.tagName)||(!x.amG&&/^(BUTTON|A)$/.test(x.tagName)))return 1;if(x.amG)return 0;}return 1;};
const inScr=(x)=>{for(;x;x=x.parentNode)if(x.dataset?.amScr)return 1;return 0;};
export class GestureController{
constructor(host,{now=()=>performance.now(),timers}={}){
OA(this,{h:host,now,t:timers||G,taps:new Map(),sess:new Map(),els:new Set()});
this.gc=(e)=>{if(this.sw(e)){e.stopPropagation?.();e.preventDefault?.();}};
this.gp=(e)=>{if(e.pointerType!=="touch"||isNat(e.target,host.mount))this.g=0;};
host.mount?.addEventListener?.("click",this.gc,true);
host.mount?.addEventListener?.("pointerdown",this.gp,true);
}
sw(e){const g=this.g,p=pt(e);if((e.detail===0&&!p.x&&!p.y)||!g||this.now()>g.u||dist(g,p)>48)return 0;if(--g.n<=0)this.g=0;return 1;}
sync(el,id,b){
el.style.touchAction=inScr(el)?"pan-y":touchActionFor(b[PINCH],b[PAN]);el.style.cursor=b[TAP]||b[DTAP]?"pointer":"";
const on=(t,f,ps)=>el.addEventListener(t,f,{passive:ps});
if(b[PINCH]&&!el.amP){el.amP=1;on("touchmove",(e)=>this.touch(e,id),false);on("wheel",(e)=>this.wheel(e,id),false);}
if(el.amG)return;
el.amG=new Map();
for(const p of "click,pointerdown:down,pointermove:move,pointerup:up,pointercancel:cancel,lostpointercapture:cancel,touchstart:touch,touchend:touch,touchcancel:touch,change,input".split(",")){const[t,f=t]=p.split(":");on(t,(e)=>this[f](e,id,el),true);}
for(const s of[0,1])on("composition"+(s?"start":"end"),(e)=>{if(!(el.amIme=s))this.input(e,id,el);},true);
}
rec(kind,id,a){return{kind,target:id,handler:this.h.bound(id,kind),arg0:0,arg1:0,arg2:0,arg3:this.h.epoch(),arg4:0,aux:0,...a};}
click(e,id){
if(e.__amTapHandled)return;
const h=this.h,p=pt(e),prev=this.taps.get(id);
if(e.type==="click"&&(this.sw(e)||(e.target&&isNat(e.target,h.mount))))return;
const tapH=h.bound(id,TAP),dtH=h.bound(id,DTAP);
if(!tapH&&!dtH)return;
e.__amTapHandled=1;if(e.type==="click")e.stopPropagation?.();
if(!dtH)return h.emitDirect(this.rec(TAP,id),e);
if(prev)this.clr(prev.timer);
this.taps.delete(id);
if(prev&&this.now()-prev.at<=300&&dist(prev,p)<=24){const[x,y]=h.local(id,p.x,p.y);return h.emitDirect(this.rec(DTAP,id,{arg0:x,arg2:y}),e);}
const ep=h.epoch();
this.taps.set(id,{...p,at:this.now(),timer:this.t.setTimeout(()=>{this.taps.delete(id);tapH&&h.epoch()===ep&&h.bound(id,TAP)===tapH&&h.emitDirect(this.rec(TAP,id),null);},300)});
}
change(e,id,el){el.type==="checkbox"&&this.h.bound(id,TOGGLE)&&this.h.emitDirect(this.rec(TOGGLE,id,{arg1:+el.checked}),e);}
input(e,id,el){
if(el.amIme||e?.isComposing)return;
el.amRev=(((el.amRev&~1)+2)>>>0)||2;
if(this.h.bound(id,TEXT))this.h.emitDirect(this.rec(TEXT,id,{arg1:el.amRev,str:capUtf8(el.value||"")}),e);
}
begin(id,kind,pts){
if(this.sess.has(id))this.end(id,2);
const h=this.h,s={kind,T:h.transform(id),inv:h.parentInv(id),p0:pts[0],last:{...pts[0],at:this.now()},v:[0,0],d:[0,0]};
this.sess.set(id,s);h.gesture(id,kind,true);
if(kind===PAN)return this.emit(id,s,{});
s.d0=M.max(1,dist(...pts));const m=mid(...pts),[x,y]=h.local(id,m.x,m.y,s.T);
this.emit(id,s,(s.a={arg0:256,arg1:x>>>0,arg2:y}));
}
step(id,pts){
const s=this.sess.get(id),now=this.now();if(!s)return;
if(s.kind===PINCH){
const m=mid(...pts),[x,y]=this.h.local(id,m.x,m.y,s.T);
s.a={arg0:cl(M.round((256*dist(...pts))/s.d0),16,4096),arg1:x>>>0,arg2:y};
}else{
const p=pts[0],dt=M.max(1,now-s.last.at);
s.v=s.inv((p.x-s.last.x)*16e3/dt,(p.y-s.last.y)*16e3/dt).map((q)=>q/16);
s.last={...p,at:now};s.d=s.inv((p.x-s.p0.x)*16,(p.y-s.p0.y)*16);
s.a={arg0:s.d[0],arg1:packVel(...s.v),arg2:s.d[1]};
}
this.emit(id,s,{...s.a,arg4:1});
}
clr(t){this.t.clearTimeout(t);}
end(id,ph){
const s=this.sess.get(id);if(!s)return;
this.clr(s.timer);this.sess.delete(id);
this.emit(id,s,ph===3?{arg0:s.kind===PINCH?256:0,arg4:3}:{...s.a,arg4:2});
this.h.gesture(id,s.kind,false);
}
emit(id,s,a){if(this.h.bound(id,s.kind))this.h.emitContinuous(this.rec(s.kind,id,a));}
kd(){if(this.tp)this.tp.d=1;}
down(e,id,el){
const h=this.h,ep=h.epoch(),pid=e.pointerId;
if(e.pointerType!=="touch")this.g=this.tp=0;
else if(e.isPrimary===false)this.kd();
else if(this.tp?.ev!==e&&!isNat(e.target||el,h.mount)&&(h.bound(id,TAP)||h.bound(id,DTAP)))this.tp={ev:e,id,pid,...pt(e)};
if(this.lpE!==e){this.clr(this.lp);this.lp=0;}
if(h.bound(id,LONG)&&!this.lp){this.lpE=e;this.lp=this.t.setTimeout(()=>{this.lp=0;this.kd();if(h.epoch()===ep&&h.bound(id,LONG))h.emitDirect(this.rec(LONG,id),null);},500);}
if(!h.bound(id,PAN))return;
const g=el.amG,had=g.has(pid);
if(!had&&g.size>(h.bound(id,PINCH)?1:0))return;
el.setPointerCapture?.(pid);g.set(pid,pt(e));this.els.add(el);
if(had)return;
const pts=[...g.values()];
if(pts.length===1)this.begin(id,PAN,pts);
else if(pts.length===2&&h.bound(id,PINCH)){this.kd();this.end(id,2);this.begin(id,PINCH,pts);}
}
move(e,id,el){
const pid=e.pointerId,g=el.amG;this.clr(this.lp);
if(this.tp?.pid===pid&&dist(this.tp,pt(e))>8)this.kd();
if(g.has(pid)){g.set(pid,pt(e));this.step(id,[...g.values()]);}
}
up(e,id,el){
const tp=this.tp,p=pt(e),own=tp&&tp.id===id&&tp.pid===e.pointerId;
this.lift(e,id,el,2);if(!own)return;
this.tp=0;const now=this.now(),g=this.g;
this.g={...p,u:now+650,n:g&&g.u>now&&dist(g,p)<=48?g.n+1:1};
if(!tp.d&&dist(tp,p)<=8&&!el.disabled)this.click(e,id);
}
cancel(e,id,el){if(e.type==="pointercancel"){const t=this.taps.get(id);if(t){this.clr(t.timer);this.taps.delete(id);}}this.lift(e,id,el,3);}
lift(e,id,el,ph){const g=el.amG;if(ph===3&&this.tp?.pid===e.pointerId)this.tp=0;this.clr(this.lp);if(g.delete(e.pointerId)){g.size||this.els.delete(el);this.end(id,ph);}}
touch(e,id){
if(!this.h.bound(id,PINCH)||this.h.bound(id,PAN))return;
const ts=Array.from(e.touches||[],pt).slice(0,2);
if(ts.length>1){this.kd();if(e.type==="touchmove")e.preventDefault();this.sess.has(id)?this.step(id,ts):this.begin(id,PINCH,ts);}
else this.end(id,e.type==="touchcancel"?3:2);
}
wheel(e,id){
if(!e.ctrlKey||!this.h.bound(id,PINCH)||!Number.isFinite(e.deltaY))return;
e.preventDefault();
let s=this.sess.get(id);if(s&&!s.k)return;
const c=pt(e),at=(r)=>[{x:c.x-r,y:c.y},{x:c.x+r,y:c.y}];
if(!s){this.begin(id,PINCH,at(50));(s=this.sess.get(id)).k=1;}
s.k=cl(s.k*M.exp(-e.deltaY/100),1/16,16);this.step(id,at(50*s.k));
this.clr(s.timer);s.timer=this.t.setTimeout(()=>{if(this.sess.get(id)===s)this.end(id,2);},150);
}
drop(id,el){
for(const m of[this.taps,this.sess]){const x=m.get(id);if(x){this.clr(x.timer);m.delete(id);if(m===this.sess)this.h.gesture?.(id,x.kind,false);}}
if(this.tp?.id===id)this.tp=0;if(el){el.amG?.clear();this.els.delete(el);}
}
reset(d){
for(const m of[this.taps,this.sess]){for(const p of m.values())this.clr(p.timer);m.clear();}
for(const el of this.els)el.amG.clear();
this.clr(this.lp);this.lp=this.lpE=this.tp=0;this.els.clear();
if(d){this.g=0;this.h.mount?.removeEventListener?.("click",this.gc,true);this.h.mount?.removeEventListener?.("pointerdown",this.gp,true);}
}
}
