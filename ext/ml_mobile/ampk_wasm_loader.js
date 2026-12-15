/* AMPK WebAssembly browser/Node/Bun loader (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 7.9 and 7.11).
 * Pure ASCII, zero deps; SIMD128/Relaxed probe, pre-instantiation Memory gate, zero-grow inference. */
(function(r,f){if(typeof module==='object'&&module.exports)module.exports=f();else r.AmpkWasm=f();}(
typeof globalThis!=='undefined'?globalThis:this,function(){
'use strict';
const PG=65536,PX=1152,SM=8<<20,GIB=1024**3,EA=1,EF=2,EM=3,EU=4,IME=4096,IMS=1<<20;
const SP=new Uint8Array([0,97,115,109,1,0,0,0,1,7,1,96,2,123,123,1,123,3,2,1,0,10,11,1,9,0,32,0,32,1,253,156,1,11]);
const RP=new Uint8Array([0,97,115,109,1,0,0,0,1,8,1,96,3,123,123,123,1,123,3,2,1,0,10,13,1,11,0,32,0,32,1,32,2,253,147,2,11]);
const enc=new TextEncoder(),dec=new TextDecoder();
const mk=(c,m)=>{const e=new Error('AMPK error '+c+(m?': '+m:''));e.code=c;return e;};
const vCeil=(v)=>{
  const n=typeof v==='number'&&Number.isFinite(v)?Math.floor(v):0;
  if(n<=0||!Number.isSafeInteger(n))
    throw mk(EA,'memoryCeiling must be a positive finite integer');
  return n;
};
const vU64=(v,nm)=>{
  if(typeof v==='bigint'){if(v<0n||v>0xFFFFFFFFFFFFFFFFn)throw mk(EA,'invalid '+nm);return v;}
  if(typeof v!=='number'||!Number.isSafeInteger(v)||v<0)throw mk(EA,'invalid '+nm);
  return BigInt(v);
};
const vI32=(v,nm)=>{
  if(typeof v!=='number'||!Number.isInteger(v)||v<0||v>0x7FFFFFFF)throw mk(EA,'invalid '+nm);
  return v;
};
function detectWasmTier(){
  if(typeof WebAssembly!=='object'||typeof WebAssembly.validate!=='function')return'none';
  if(WebAssembly.validate(RP))return'relaxed';
  return WebAssembly.validate(SP)?'simd128':'none';
}
function defaultCeilingBytes(nav){
  const n=nav!==undefined?nav:(typeof navigator!=='undefined'?navigator:null);
  const dm=n&&typeof n.deviceMemory==='number'?n.deviceMemory:NaN;
  return(Number.isFinite(dm)&&dm>0)?Math.min(Math.floor((dm/2)*GIB),4*GIB):GIB;
}
function parseInitialMemoryBytes(bytes){
  const u=bytes instanceof Uint8Array?bytes:new Uint8Array(bytes);
  if(u.length<8||u[0]||u[1]!==97||u[2]!==115||u[3]!==109||u[4]!==1||u[5]||u[6]||u[7])throw mk(EF,'invalid wasm v1 header');
  let p=8,fm=false,ip=0;
  const ul=(l)=>{let v=0,s=0;for(let i=0;i<5;i++){if(p>=l)throw mk(EF,'truncated wasm leb128');const b=u[p++];if(i===4&&(b&0xf0))throw mk(EF,'wasm uleb32 overflow');v|=(b&0x7f)<<s;if(!(b&0x80))return v>>>0;s+=7;}throw mk(EF,'bad wasm leb128');};
  const sk=(l)=>{const n=ul(l);if(p+n>l)throw mk(EF,'truncated wasm name');p+=n;};
  while(p<u.length){
    const id=u[p++],sz=ul(u.length),end=p+sz;
    if(end>u.length)throw mk(EF,'truncated wasm section');
    if(id===2){
      for(let i=0,c=ul(end);i<c;i++){
        sk(end);sk(end);if(p>=end)throw mk(EF,'truncated import');
        const k=u[p++];
        if(k===0)ul(end);else if(k===1){p++;const fl=ul(end);ul(end);if(fl&1)ul(end);}
        else if(k===2)throw mk(EU,'imported wasm memory unsupported');else if(k===3)p+=2;else throw mk(EF,'unknown import kind');
        if(p>end)throw mk(EF,'import overran section');
      }
    }else if(id===5){
      if(fm)throw mk(EF,'duplicate memory section');
      if(ul(end)!==1)throw mk(EU,'expected exactly one wasm32 memory');
      const fl=ul(end);if(fl!==0&&fl!==1)throw mk(EU,'unsupported wasm memory flags');
      ip=ul(end);if(fl===1)ul(end);if(p!==end)throw mk(EF,'trailing bytes in memory section');
      fm=true;
    }
    p=end;
  }
  if(!fm)throw mk(EF,'missing wasm memory section');
  return ip*PG;
}
function cstr(mem,ptr){if(!ptr)return'';const u=new Uint8Array(mem.buffer);let e=ptr;while(e<u.length&&u[e])e++;return dec.decode(u.subarray(ptr,e));}
async function toBytes(s){
  if(s instanceof Uint8Array)return s;if(s instanceof ArrayBuffer)return new Uint8Array(s);
  if(typeof s==='string'){const r=await fetch(s);if(!r.ok)throw mk(EF,'fetch failed: '+r.status);return new Uint8Array(await r.arrayBuffer());}
  throw mk(EA,'unsupported wasm source');
}
class AmpkInstance{
  constructor(inst,tier,ceil){this._i=inst;this.e=inst.exports;this.tier=tier;this._ceiling=ceil;this._m=0;this._ctl=this.e.ampk_wasm_ctl_buf(0)>>>0;this._stage=this.e.ampk_wasm_stage()>>>0;}
  _dv(){return new DataView(this.e.memory.buffer);}
  _u8(){return new Uint8Array(this.e.memory.buffer);}
  _chk(rc){if(rc)throw mk(rc,this._errMsg());}
  _errMsg(){return cstr(this.e.memory,this._dv().getUint32(this._ctl+68,true));}
  _resolveCeiling(o){if(!o||o.memoryCeiling===undefined)return this._ceiling;const c=vCeil(o.memoryCeiling);if(c>this._ceiling)throw mk(EM,'open memoryCeiling exceeds instance ceiling');return c;}
  _writeOpts(o,rc){
    const dv=this._dv(),b=this._ctl,u8=this._u8();u8.fill(0,b,b+56);
    const cn=rc!==undefined?rc:this._resolveCeiling(o);
    dv.setUint32(b+4,(o&&o.maxCtx)>>>0,true);dv.setUint32(b+8,1,true);dv.setUint32(b+12,(o&&o.backend)>>>0,true);
    dv.setBigUint64(b+16,BigInt(cn),true);
    const mg=(o&&o.marginBytes!==undefined)?Math.max(0,Math.floor(o.marginBytes)):0;
    if(!Number.isFinite(mg)||!Number.isSafeInteger(mg))throw mk(EA,'invalid marginBytes');
    dv.setBigUint64(b+24,BigInt(mg),true);
    dv.setUint32(b+32,(o&&o.disableAvailCheck)?1:0,true);dv.setUint32(b+36,(o&&o.disableThreadPinning)?1:0,true);
    dv.setUint32(b+40,(o&&o.maxInput)>>>0,true);
    if(o&&o.forceTier!==undefined&&o.forceTier!==null){
      if(typeof o.forceTier!=='string')throw mk(EA,'forceTier must be string');
      const fb=enc.encode(o.forceTier);
      if(fb.length>128||fb.includes(0))throw mk(EA,'forceTier exceeds 128 bytes or contains NUL');
      const fp=b+288;u8.set(fb,fp);u8[fp+fb.length]=0;dv.setUint32(b+44,fp,true);
    }
    if(o&&o.metalProfilePolicy!==undefined){
      if(typeof o.metalProfilePolicy!=='number'||!Number.isInteger(o.metalProfilePolicy)||o.metalProfilePolicy<0||o.metalProfilePolicy>0xFFFFFFFF)
        throw mk(EA,'invalid metalProfilePolicy');
      dv.setUint32(b+48,o.metalProfilePolicy>>>0,true);
    }
    return b;
  }
  initialExtent(){return Number(this.e.ampk_wasm_initial_extent());}
  retainedBytes(){return Number(this.e.ampk_wasm_retained_bytes());}
  memoryBytes(){return this.e.memory.buffer.byteLength;}
  metalActiveProfile(){return this.e.ampk_metal_active_profile?this.e.ampk_metal_active_profile(this._m):0;}
  budgetPrefix(pb,fs,o){
    if(pb.length!==PX)throw mk(EA,'prefix must be 1152 bytes');
    const fsz=vU64(fs,'fileSize');
    this._u8().set(pb,this._stage);const op=this._writeOpts(o||{}),bp=this._ctl+128;
    this._chk(this.e.ampk_wasm_budget_prefix(this._stage,PX,fsz,op,bp,this._ctl+64));
    const dv=this._dv();
    return{totalBytes:Number(dv.getBigUint64(bp,true)),ownedBytes:Number(dv.getBigUint64(bp+8,true)),slabBytes:Number(dv.getBigUint64(bp+40,true)),
      effCtx:dv.getUint32(bp+64,true),effThreads:dv.getUint32(bp+68,true),wasmInitialExtent:Number(dv.getBigUint64(bp+72,true)),wasmRetainedBytes:Number(dv.getBigUint64(bp+80,true))};
  }
  async open(src,o){
    const rd=normSrc(src),fsize=vU64(rd.size,'source size'),px=await rd.readAt(0,PX);if(px.length!==PX)throw mk(EF,'short prefix');
    this._u8().set(px,this._stage);
    const op=this._writeOpts(o||{}),rp=this._ctl+512,gp=this._ctl+224,ep=this._ctl+64;
    this._chk(this.e.ampk_wasm_open_begin(this._stage,PX,fsize,op,rp,gp,ep));
    const d0=this._dv(),gen=d0.getUint32(gp,true),cnt=d0.getUint32(rp,true),rq=[];
    for(let i=0;i<cnt;i++){const b=rp+8+i*24;rq.push({id:d0.getUint32(b,true),stage:d0.getUint32(b+4,true),offset:Number(d0.getBigUint64(b+8,true)),length:Number(d0.getBigUint64(b+16,true))});}
    try{
      for(let pa=0;pa<2;pa++)for(const q of rq){
        if((pa===0)!==(q.stage===1))continue;
        for(let pos=0;pos<q.length;){
          const w=Math.min(SM,q.length-pos),ch=await rd.readAt(q.offset+pos,w);
          if(ch.length!==w)throw mk(EF,'short chunk');
          this._u8().set(ch,this._stage);this._chk(this.e.ampk_wasm_open_write(gen,q.id,pos,w,ep));pos+=w;
        }
      }
      const fl=vU64(await rd.finalSize(),'finalSize'),mp=this._ctl+228;
      this._chk(this.e.ampk_wasm_open_finish(gen,fl,mp,ep));
      this._m=this._dv().getUint32(mp,true);return this;
    }catch(err){this.e.ampk_wasm_open_abort(gen);throw err;}
  }
  tokenize(txt,ps){
    const tb=txt instanceof Uint8Array?txt:enc.encode(String(txt));if(tb.length>65536)throw mk(EA,'input exceeds 65536 bytes');
    const ip=this._stage,op=ip+65536,np=this._ctl+232;this._u8().set(tb,ip);
    this._chk(this.e.ampk_tokenize(this._m,ip,tb.length,ps?1:0,op,65536,np,this._ctl+64));
    const n=this._dv().getUint32(np,true);
    if(n>65536||op+n*4>this.e.memory.buffer.byteLength)throw mk(EF,'tokenize output out of bounds');
    return new Int32Array(this.e.memory.buffer,op,n).slice();
  }
  tokenBytes(id){
    const tid=vI32(id,'token id');
    const pp=this._ctl+236,lp=this._ctl+240,rc=this.e.ampk_token_bytes(this._m,tid,pp,lp);
    if(rc)throw mk(rc,'bad token id');
    const dv=this._dv(),p=dv.getUint32(pp,true),l=dv.getUint32(lp,true),u=this._u8();
    if(p+l>u.length)throw mk(EF,'tokenBytes slice out of bounds');
    return u.slice(p,p+l);
  }
  prefill(toks){
    if(!toks||typeof toks.length!=='number')throw mk(EA,'tokens must be array-like');
    const n=toks.length;if(!Number.isInteger(n)||n<0||n*4>SM)throw mk(EA,'too many tokens');
    const d=new Int32Array(this.e.memory.buffer,this._stage,n);for(let i=0;i<n;i++)d[i]=vI32(toks[i],'token id');
    this._chk(this.e.ampk_prefill(this._m,this._stage,n,this._ctl+64));
  }
  append(t){this._chk(this.e.ampk_append(this._m,vI32(t,'token id'),this._ctl+64));}
  _ws(s){
    const dv=this._dv(),b=this._ctl+80;
    dv.setFloat64(b,s&&s.temperature!==undefined?s.temperature:0,true);
    dv.setInt32(b+8,s&&s.topK!==undefined?(s.topK|0):0,true);
    dv.setFloat64(b+16,s&&s.topP!==undefined?s.topP:1,true);
    dv.setFloat64(b+24,s&&s.minP!==undefined?s.minP:0,true);
    dv.setFloat64(b+32,s&&s.repetitionPenalty!==undefined?s.repetitionPenalty:1,true);
    dv.setBigUint64(b+40,vU64(s&&s.seed!==undefined?s.seed:0,'seed'),true);
    return b;
  }
  _st(fn,s){const tp=this._ctl+244;this._chk(fn(this._m,this._ws(s),tp,this._ctl+64));return this._dv().getInt32(tp,true);}
  sample(s){return this._st(this.e.ampk_sample,s);}
  decode(s){return this._st(this.e.ampk_decode,s);}
  logits(){
    const vp=this._ctl+248,p=this.e.ampk_logits(this._m,vp)>>>0;
    if(!p)return null;
    const n=this._dv().getUint32(vp,true),buf=this.e.memory.buffer;
    if((p&3)!==0||p+n*4>buf.byteLength)throw mk(EF,'logits pointer out of bounds');
    return new Float32Array(buf,p,n);
  }
  reset(k){this._chk(this.e.ampk_reset(this._m,k===undefined?0:vI32(k,'reset keep'),this._ctl+64));}
  _sp(nm){const fn=this.e[nm];if(typeof fn!=='function')throw mk(EU,'wasm module lacks speech export '+nm);return fn;}
  audioEncode(pcm){
    const fn=this._sp('ampk_audio_encode'),f=pcm instanceof Float32Array?pcm:new Float32Array(pcm),n=f.length;
    if(n*4>SM)throw mk(EA,'PCM input exceeds staging buffer');
    if(n>0)new Float32Array(this.e.memory.buffer,this._stage,n).set(f);
    this._chk(fn(this._m,n>0?this._stage:0,n|0,this._ctl+64));
  }
  vadStep(p5){
    const fn=this._sp('ampk_vad_step'),f=p5 instanceof Float32Array?p5:new Float32Array(p5);
    if(f.length!==512)throw mk(EA,'vadStep requires 512 samples');
    new Float32Array(this.e.memory.buffer,this._stage,512).set(f);
    const pp=this._ctl+252;this._chk(fn(this._m,this._stage,pp,this._ctl+64));return this._dv().getFloat32(pp,true);
  }
  vadReset(){this._chk(this._sp('ampk_vad_reset')(this._m,this._ctl+64));}
  imageEmbed(rgb,w,h,stride){
    if(!this._m)throw mk(EA,'no open model');
    const fn=this.e.ampk_image_embed,ig=this.e.ampk_wasm_image_ingress;
    if(typeof fn!=='function'||typeof ig!=='function')throw mk(EU,'wasm module lacks vision export ampk_image_embed');
    const cp=this._ctl+264,op=this._ctl+256,dp=this._ctl+260,ing=ig(cp)>>>0,cap=ing?this._dv().getUint32(cp,true)>>>0:0;
    if(!ing||!cap)throw mk(EU,'model has no image-ingress buffer');
    if(!(rgb instanceof Uint8Array||rgb instanceof Uint8ClampedArray))throw mk(EA,'rgb must be a Uint8Array or Uint8ClampedArray');
    let me=Math.floor(Math.sqrt(cap/3));while(me>0&&3*me*me>cap)me--;while(3*(me+1)*(me+1)<=cap)me++;if(me>IME)me=IME;
    const st=stride===undefined?3*w:stride;
    if(!Number.isSafeInteger(w)||!Number.isSafeInteger(h)||!Number.isSafeInteger(st)||w<1||h<1||w>me||h>me||st<3*w||st>IMS||rgb.length<(h-1)*st+3*w)
      throw mk(EA,'invalid image size, stride or short buffer (max_input '+me+')');
    const m=this._u8();for(let y=0;y<h;y++)m.set(rgb.subarray(y*st,y*st+3*w),ing+y*3*w);
    this._chk(fn(this._m,ing,3*w*h,w,h,3*w,op,dp,this._ctl+64));
    const dv=this._dv(),outP=dv.getUint32(op,true),outD=dv.getUint32(dp,true),buf=this.e.memory.buffer;
    if(!outP||(outP&3)!==0||outP+outD*4>buf.byteLength)throw mk(EF,'imageEmbed output out of bounds');
    return new Float32Array(buf,outP,outD).slice();
  }
  close(){if(this._m){this.e.ampk_close(this._m);this._m=0;}}
}
function normSrc(s){
  if(s&&typeof s.readAt==='function'&&typeof s.size==='number'){if(typeof s.finalSize!=='function')throw mk(EA,'custom source requires finalSize() to verify final byte length');return s;}
  if(s instanceof Uint8Array||s instanceof ArrayBuffer){const u=s instanceof Uint8Array?s:new Uint8Array(s);return{size:u.length,readAt:async(o,l)=>u.subarray(o,o+l),finalSize:async()=>u.length};}
  if(typeof Blob!=='undefined'&&s instanceof Blob)return{size:s.size,readAt:async(o,l)=>new Uint8Array(await s.slice(o,o+l).arrayBuffer()),finalSize:async()=>s.size};
  throw mk(EA,'unsupported package source');
}
async function instantiate(mods,o){
  const t=(o&&o.forceModule)||detectWasmTier();if(t==='none')throw mk(EU,'WebAssembly SIMD128 unsupported');
  const ch=(t==='relaxed'&&mods.relaxed)?'relaxed':'simd128',src=ch==='relaxed'?mods.relaxed:mods.simd128;
  if(!src)throw mk(EA,'missing wasm module for tier '+ch);
  const bs=await toBytes(src),ceil=vCeil(o&&o.memoryCeiling!==undefined?o.memoryCeiling:defaultCeilingBytes());
  if(parseInitialMemoryBytes(bs)>ceil)throw mk(EM,'initial wasm extent exceeds ceiling');
  const res=await WebAssembly.instantiate(bs,(o&&o.imports)||{});
  return new AmpkInstance(res.instance||res,ch==='relaxed'?'wasm_relaxed':'wasm_simd128',ceil);
}
return{detectWasmTier,defaultCeilingBytes,parseInitialMemoryBytes,instantiate,AmpkInstance};
}));
