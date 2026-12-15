// ext/game/web/game_render_gl.mjs -- Zero-dependency WebGL2 HDR-Bloom + 3D-Triangle + Instanced-SDF AGDL v1 renderer.
// Renders world-theme aurora gradients (op=12), instanced rects/rounded-rects/strokes (op=2), soft glowing circles (op=3),
// hot-core neon beams/lines (op=4), shaded 3D/2D triangles (op=5), parallax twinkling starfields (op=7),
// radiant shockwave/aurora rings (op=8), and rotated sprites (op=9), with additive HDR glow (flags & 1) and
// a 2-pass half-res separable Gaussian bloom + vignette post-process (plain RGBA8 FBOs for Mobile Safari parity).

const BG_VS = `#version 300 es
precision highp float;
const vec2 POS[3] = vec2[3](vec2(-1.0, -1.0), vec2(3.0, -1.0), vec2(-1.0, 3.0));
out vec2 vUv;
void main() {
  vec2 p = POS[gl_VertexID];
  vUv = p * 0.5 + 0.5;
  gl_Position = vec4(p, 0.0, 1.0);
}`;

const BG_FS = `#version 300 es
precision highp float;
in vec2 vUv;
uniform vec4 uTop;
uniform vec4 uBot;
uniform vec4 uAccent;
uniform vec4 uGlow;
uniform float uTime;
out vec4 oColor;
void main() {
  float y = 1.0 - vUv.y;
  vec3 col = mix(uTop.rgb, uBot.rgb, smoothstep(0.0, 1.0, y));
  // Soft celestial aurora ribbon + radial core nebula glow
  float wave1 = sin(vUv.x * 5.2 + uTime * 0.35 + y * 3.1) * 0.5 + 0.5;
  float wave2 = cos(vUv.x * 8.4 - uTime * 0.25 + y * 5.5) * 0.5 + 0.5;
  float band = exp(-pow((y - 0.34 - 0.08 * sin(vUv.x * 3.5 + uTime * 0.2)) * 5.0, 2.0));
  col += uGlow.rgb * (band * wave1 * 0.16);
  col += uAccent.rgb * (pow(wave1 * wave2, 2.5) * (1.0 - y * 0.6) * 0.09);
  // Horizon radial bloom
  float d = length((vUv - vec2(0.5, 0.58)) * vec2(1.0, 1.35));
  col += uAccent.rgb * exp(-d * d * 4.5) * 0.07;
  oColor = vec4(col, 1.0);
}`;

const INST_VS = `#version 300 es
precision highp float;
layout(location=0) in vec2 aQuad;
layout(location=1) in vec4 aRect;     // cx, cy, hw, hh
layout(location=2) in vec4 aColor;    // r, g, b, a
layout(location=3) in vec4 aExtra;    // shape (0=rect,1=circle,2=ring,3=beam,4=glowSphere), cosR, sinR, innerRatio
uniform vec2 uViewport;
out vec2 vLocal;
out vec4 vColor;
out float vShape;
out float vInner;
out vec2 vHalf;
void main() {
  vec2 scaled = aQuad * aRect.zw;
  vec2 rot = vec2(scaled.x * aExtra.y - scaled.y * aExtra.z, scaled.x * aExtra.z + scaled.y * aExtra.y);
  vec2 pos = aRect.xy + rot;
  vec2 ndc = (pos / uViewport) * 2.0 - 1.0;
  gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
  vLocal = aQuad;
  vColor = aColor;
  vShape = aExtra.x;
  vInner = aExtra.w;
  vHalf = aRect.zw;
}`;

const INST_FS = `#version 300 es
precision highp float;
in vec2 vLocal;
in vec4 vColor;
in float vShape;
in float vInner;
in vec2 vHalf;
out vec4 oColor;
void main() {
  vec3 rgb = vColor.rgb;
  float a = vColor.a;
  if (vShape < 0.5) {
    // Rounded rect SDF when vInner > 0
    if (vInner > 0.01) {
      vec2 p = abs(vLocal) * vHalf;
      float rad = min(vInner, min(vHalf.x, vHalf.y));
      vec2 q = p - (vHalf - vec2(rad));
      float d = length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - rad;
      a *= 1.0 - smoothstep(-1.0, 0.8, d);
      if (a <= 0.002) discard;
    }
    // Subtle top specular sheen for crisp arcade polish
    rgb += vec3(0.06) * max(0.0, -vLocal.y);
  } else if (vShape < 1.5) {
    float r = length(vLocal);
    if (r > 1.0) discard;
    a *= smoothstep(1.0, 0.84, r);
    // Soft radial highlight on solid orbs
    float spec = exp(-length(vLocal + vec2(0.28, 0.28)) * 3.8);
    rgb = mix(rgb, vec3(1.0), spec * 0.28);
  } else if (vShape < 2.5) {
    float r = length(vLocal);
    if (r > 1.0 || r < vInner * 0.85) discard;
    float mid = (1.0 + vInner) * 0.5;
    float halfW = max(0.04, (1.0 - vInner) * 0.5);
    float ring = exp(-pow((r - mid) / halfW, 2.0) * 1.8);
    float core = exp(-pow((r - mid) / (halfW * 0.42), 2.0) * 2.4);
    rgb = mix(rgb, vec3(1.0), core * 0.55);
    a *= ring;
  } else if (vShape < 3.5) {
    // Neon laser beam with blazing white center core + soft outer halo
    float dy = abs(vLocal.y);
    float dx = abs(vLocal.x);
    float endFade = 1.0 - smoothstep(0.88, 1.0, dx);
    float halo = exp(-dy * dy * 4.2);
    float core = exp(-dy * dy * 20.0);
    rgb = mix(rgb, vec3(1.0), core * 0.72);
    a *= halo * endFade;
  } else {
    // Radial volumetric glow orb / thruster plasma plume
    float r = length(vLocal);
    if (r > 1.0) discard;
    float falloff = pow(1.0 - r, 2.1);
    float core = exp(-r * r * 9.0);
    rgb = mix(rgb, vec3(1.0), core * 0.65);
    a *= falloff;
  }
  oColor = vec4(rgb, a);
}`;

const TRI_VS = `#version 300 es
precision highp float;
layout(location=0) in vec3 aPos;
layout(location=1) in vec4 aColor;
layout(location=2) in vec3 aBary;
uniform vec2 uViewport;
out vec4 vColor;
out vec3 vBary;
out vec2 vScreen;
void main() {
  vec2 ndc = (aPos.xy / uViewport) * 2.0 - 1.0;
  gl_Position = vec4(ndc.x, -ndc.y, aPos.z, 1.0);
  vColor = aColor;
  vBary = aBary;
  vScreen = aPos.xy / uViewport;
}`;

const TRI_FS = `#version 300 es
precision highp float;
in vec4 vColor;
in vec3 vBary;
in vec2 vScreen;
uniform vec2 uLightPos;
uniform vec3 uLightCol;
out vec4 oColor;
void main() {
  // Neon wireframe edge rim + dynamic 3D point-light illumination
  float edge = min(min(vBary.x, vBary.y), vBary.z);
  float rim = 1.0 - smoothstep(0.0, 0.065, edge);
  float d = length((vScreen - uLightPos) * vec2(1.0, 1.35));
  float pt = exp(-d * d * 5.2) * 0.28;
  vec3 lit = vColor.rgb + uLightCol * pt;
  vec3 rgb = mix(lit, min(vec3(1.0), lit * 1.45 + vec3(0.14)), rim * 0.34);
  oColor = vec4(min(vec3(1.0), rgb), vColor.a);
}`;

const BLUR_FS = `#version 300 es
precision highp float;
in vec2 vUv;
uniform sampler2D uTex;
uniform vec2 uDir;
uniform float uThresh;
out vec4 oColor;
void main() {
  const float W[5] = float[5](0.227027, 0.1945946, 0.1216216, 0.054054, 0.016216);
  vec3 c0 = texture(uTex, vUv).rgb;
  if (uThresh > 0.0) {
    float lum = dot(c0, vec3(0.2126, 0.7152, 0.0722));
    c0 *= smoothstep(uThresh, uThresh + 0.35, lum);
  }
  vec3 sum = c0 * W[0];
  for (int i = 1; i < 5; i++) {
    vec2 off = uDir * float(i);
    vec3 a = texture(uTex, vUv + off).rgb;
    vec3 b = texture(uTex, vUv - off).rgb;
    if (uThresh > 0.0) {
      float la = dot(a, vec3(0.2126, 0.7152, 0.0722));
      float lb = dot(b, vec3(0.2126, 0.7152, 0.0722));
      a *= smoothstep(uThresh, uThresh + 0.35, la);
      b *= smoothstep(uThresh, uThresh + 0.35, lb);
    }
    sum += (a + b) * W[i];
  }
  oColor = vec4(sum, 1.0);
}`;

const COMP_FS = `#version 300 es
precision highp float;
in vec2 vUv;
uniform sampler2D uScene;
uniform sampler2D uBloom;
uniform float uBloomStrength;
out vec4 oColor;
void main() {
  vec3 scene = texture(uScene, vUv).rgb;
  vec3 bloom = texture(uBloom, vUv).rgb;
  vec3 col = scene + bloom * uBloomStrength;
  // Soft cinematic vignette
  vec2 centered = vUv * 2.0 - 1.0;
  float vig = 1.0 - dot(centered, centered) * 0.14;
  col *= clamp(vig, 0.78, 1.0);
  // Gentle filmic shoulder to keep neon saturated without clipping flat
  col = (col * (2.51 * col + 0.03)) / (col * (2.43 * col + 0.59) + 0.14);
  oColor = vec4(clamp(col, 0.0, 1.0), 1.0);
}`;

const MAX_INSTANCES = 8192;
const FLOATS_PER_INST = 12; // cx, cy, hw, hh, r, g, b, a, shape, cosR, sinR, innerRatio
const MAX_TRI_VERTS = 12288; // 4096 triangles
const FLOATS_PER_TRIV = 10; // x, y, depth, r, g, b, a, b0, b1, b2

function unpackRgba(rgba) {
  return [
    ((rgba >>> 24) & 255) / 255,
    ((rgba >>> 16) & 255) / 255,
    ((rgba >>> 8) & 255) / 255,
    (rgba & 255) / 255,
  ];
}

export class AlienWebGL2Renderer {
  constructor(canvas, opts = {}) {
    this.canvas = canvas;
    this.bloomEnabled = opts.bloom !== false;
    this.bloomStrength = Number.isFinite(opts.bloomStrength) ? opts.bloomStrength : 0.72;
    this.gl = null;
    this.bgProg = null;
    this.instProg = null;
    this.triProg = null;
    this.blurProg = null;
    this.compProg = null;
    this.vao = null;
    this.triVao = null;
    this.emptyVao = null;
    this.qBuf = null;
    this.instBuf = null;
    this.triBuf = null;
    this.data = new Float32Array(MAX_INSTANCES * FLOATS_PER_INST);
    this.addData = new Float32Array(MAX_INSTANCES * FLOATS_PER_INST);
    this.triData = new Float32Array(MAX_TRI_VERTS * FLOATS_PER_TRIV);
    this.depthTriData = new Float32Array(MAX_TRI_VERTS * FLOATS_PER_TRIV);
    this.addTriData = new Float32Array(MAX_TRI_VERTS * FLOATS_PER_TRIV);
    this.count = 0;
    this.addCount = 0;
    this.triCount = 0;
    this.depthTriCount = 0;
    this.addTriCount = 0;
    this.fboW = 0;
    this.fboH = 0;
    this.sceneFbo = null;
    this.sceneTex = null;
    this.sceneDepthRb = null;
    this.hasDepthTris = false;
    this.lightX = 0.5;
    this.lightY = 0.38;
    this.lightR = 0.2;
    this.lightG = 0.92;
    this.lightB = 0.72;
    this.blurFboA = null;
    this.blurTexA = null;
    this.blurFboB = null;
    this.blurTexB = null;
    this.fboReady = false;
    this.ready = false;
    this.contextLost = false;
    this.reducedMotion = false;
    try {
      this.reducedMotion = typeof window !== 'undefined' && typeof window.matchMedia === 'function'
        && !!window.matchMedia('(prefers-reduced-motion: reduce)')?.matches;
    } catch (_) {
      this.reducedMotion = false;
    }
    this._listenersBound = false;
    this._onLost = (e) => {
      e.preventDefault?.();
      this.contextLost = true;
      this.ready = false;
      this.fboReady = false;
      this.fboW = 0;
      this.fboH = 0;
      this.sceneFbo = null;
      this.sceneTex = null;
      this.sceneDepthRb = null;
      this.blurFboA = null;
      this.blurTexA = null;
      this.blurFboB = null;
      this.blurTexB = null;
    };
    this._onRestored = () => {
      this.contextLost = false;
      this.fboReady = false;
      this.fboW = 0;
      this.fboH = 0;
      this._init();
    };
    this._init();
  }

  _compile(gl, type, src) {
    const sh = gl.createShader(type);
    gl.shaderSource(sh, src);
    gl.compileShader(sh);
    if (!gl.getShaderParameter(sh, gl.COMPILE_STATUS)) {
      gl.deleteShader(sh);
      return null;
    }
    return sh;
  }

  _link(gl, vsSrc, fsSrc) {
    const vs = this._compile(gl, gl.VERTEX_SHADER, vsSrc);
    const fs = this._compile(gl, gl.FRAGMENT_SHADER, fsSrc);
    if (!vs || !fs) {
      if (vs) gl.deleteShader(vs);
      if (fs) gl.deleteShader(fs);
      return null;
    }
    const p = gl.createProgram();
    gl.attachShader(p, vs);
    gl.attachShader(p, fs);
    gl.linkProgram(p);
    gl.deleteShader(vs);
    gl.deleteShader(fs);
    if (!gl.getProgramParameter(p, gl.LINK_STATUS)) {
      gl.deleteProgram(p);
      return null;
    }
    return p;
  }

  _makeFbo(gl, w, h, withDepth = false) {
    const tex = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D, tex);
    gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA8, w, h, 0, gl.RGBA, gl.UNSIGNED_BYTE, null);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
    const fbo = gl.createFramebuffer();
    gl.bindFramebuffer(gl.FRAMEBUFFER, fbo);
    gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, tex, 0);
    let depthRb = null;
    if (withDepth) {
      depthRb = gl.createRenderbuffer();
      gl.bindRenderbuffer(gl.RENDERBUFFER, depthRb);
      gl.renderbufferStorage(gl.RENDERBUFFER, gl.DEPTH_COMPONENT16, w, h);
      gl.framebufferRenderbuffer(gl.FRAMEBUFFER, gl.DEPTH_ATTACHMENT, gl.RENDERBUFFER, depthRb);
      gl.bindRenderbuffer(gl.RENDERBUFFER, null);
    }
    const ok = gl.checkFramebufferStatus(gl.FRAMEBUFFER) === gl.FRAMEBUFFER_COMPLETE;
    gl.bindFramebuffer(gl.FRAMEBUFFER, null);
    gl.bindTexture(gl.TEXTURE_2D, null);
    if (!ok) {
      if (depthRb) gl.deleteRenderbuffer(depthRb);
      gl.deleteFramebuffer(fbo);
      gl.deleteTexture(tex);
      return null;
    }
    return { fbo, tex, depthRb };
  }

  _freeFbos() {
    const gl = this.gl;
    if (!gl) return;
    if (this.sceneDepthRb) gl.deleteRenderbuffer(this.sceneDepthRb);
    for (const f of [this.sceneFbo, this.blurFboA, this.blurFboB]) if (f) gl.deleteFramebuffer(f);
    for (const t of [this.sceneTex, this.blurTexA, this.blurTexB]) if (t) gl.deleteTexture(t);
    this.sceneFbo = this.blurFboA = this.blurFboB = null;
    this.sceneTex = this.blurTexA = this.blurTexB = null;
    this.sceneDepthRb = null;
    this.fboW = 0; this.fboH = 0; this.fboReady = false;
  }

  _ensureFbos(w, h) {
    if (!this.bloomEnabled || !this.gl || w < 16 || h < 16) return false;
    if (this.fboReady && this.fboW === w && this.fboH === h) return true;
    this._freeFbos();
    const gl = this.gl;
    const hw = Math.max(8, (w >> 1));
    const hh = Math.max(8, (h >> 1));
    const s = this._makeFbo(gl, w, h, true);
    const a = s ? this._makeFbo(gl, hw, hh, false) : null;
    const b = a ? this._makeFbo(gl, hw, hh, false) : null;
    if (!s || !a || !b) {
      if (s) { if (s.depthRb) gl.deleteRenderbuffer(s.depthRb); gl.deleteFramebuffer(s.fbo); gl.deleteTexture(s.tex); }
      if (a) { gl.deleteFramebuffer(a.fbo); gl.deleteTexture(a.tex); }
      if (b) { gl.deleteFramebuffer(b.fbo); gl.deleteTexture(b.tex); }
      this.fboReady = false;
      return false;
    }
    this.sceneFbo = s.fbo; this.sceneTex = s.tex; this.sceneDepthRb = s.depthRb;
    this.blurFboA = a.fbo; this.blurTexA = a.tex;
    this.blurFboB = b.fbo; this.blurTexB = b.tex;
    this.fboW = w; this.fboH = h; this.fboReady = true;
    return true;
  }

  _init() {
    if (!this.canvas || typeof this.canvas.getContext !== 'function') return;
    // Drop stale FBO/renderbuffer handles from any previously lost context before re-initializing.
    this.sceneFbo = this.blurFboA = this.blurFboB = null;
    this.sceneTex = this.blurTexA = this.blurTexB = null;
    this.sceneDepthRb = null;
    this.fboW = 0; this.fboH = 0; this.fboReady = false;
    let gl = null;
    try { gl = this.canvas.getContext('webgl2', { alpha: false, depth: true, antialias: true, powerPreference: 'high-performance' }); }
    catch (_) { gl = null; }
    if (!gl) return;

    const bgProg = this._link(gl, BG_VS, BG_FS);
    const instProg = this._link(gl, INST_VS, INST_FS);
    const triProg = this._link(gl, TRI_VS, TRI_FS);
    const blurProg = this._link(gl, BG_VS, BLUR_FS);
    const compProg = this._link(gl, BG_VS, COMP_FS);
    if (!bgProg || !instProg || !triProg || !blurProg || !compProg) {
      for (const p of [bgProg, instProg, triProg, blurProg, compProg]) if (p) gl.deleteProgram(p);
      return;
    }

    const emptyVao = gl.createVertexArray();

    // Instanced SDF VAO
    const vao = gl.createVertexArray();
    gl.bindVertexArray(vao);
    const quad = new Float32Array([-1, -1, 1, -1, -1, 1, 1, -1, 1, 1, -1, 1]);
    const qBuf = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, qBuf);
    gl.bufferData(gl.ARRAY_BUFFER, quad, gl.STATIC_DRAW);
    gl.enableVertexAttribArray(0);
    gl.vertexAttribPointer(0, 2, gl.FLOAT, false, 0, 0);

    const instBuf = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, instBuf);
    gl.bufferData(gl.ARRAY_BUFFER, this.data.byteLength, gl.DYNAMIC_DRAW);
    const stride = FLOATS_PER_INST * 4;
    gl.enableVertexAttribArray(1);
    gl.vertexAttribPointer(1, 4, gl.FLOAT, false, stride, 0);
    gl.vertexAttribDivisor(1, 1);
    gl.enableVertexAttribArray(2);
    gl.vertexAttribPointer(2, 4, gl.FLOAT, false, stride, 16);
    gl.vertexAttribDivisor(2, 1);
    gl.enableVertexAttribArray(3);
    gl.vertexAttribPointer(3, 4, gl.FLOAT, false, stride, 32);
    gl.vertexAttribDivisor(3, 1);

    // Triangle VAO (3D/2D hardware depth-buffered shaded polygons)
    const triVao = gl.createVertexArray();
    gl.bindVertexArray(triVao);
    const triBuf = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, triBuf);
    gl.bufferData(gl.ARRAY_BUFFER, this.triData.byteLength, gl.DYNAMIC_DRAW);
    const tStride = FLOATS_PER_TRIV * 4;
    gl.enableVertexAttribArray(0);
    gl.vertexAttribPointer(0, 3, gl.FLOAT, false, tStride, 0);
    gl.enableVertexAttribArray(1);
    gl.vertexAttribPointer(1, 4, gl.FLOAT, false, tStride, 12);
    gl.enableVertexAttribArray(2);
    gl.vertexAttribPointer(2, 3, gl.FLOAT, false, tStride, 28);
    gl.bindVertexArray(null);

    this.gl = gl;
    this.bgProg = bgProg; this.instProg = instProg; this.triProg = triProg;
    this.blurProg = blurProg; this.compProg = compProg;
    this.vao = vao; this.triVao = triVao; this.emptyVao = emptyVao;
    this.qBuf = qBuf; this.instBuf = instBuf; this.triBuf = triBuf;

    this.uBgTop = gl.getUniformLocation(bgProg, 'uTop');
    this.uBgBot = gl.getUniformLocation(bgProg, 'uBot');
    this.uBgAccent = gl.getUniformLocation(bgProg, 'uAccent');
    this.uBgGlow = gl.getUniformLocation(bgProg, 'uGlow');
    this.uBgTime = gl.getUniformLocation(bgProg, 'uTime');
    this.uViewport = gl.getUniformLocation(instProg, 'uViewport');
    this.uTriViewport = gl.getUniformLocation(triProg, 'uViewport');
    this.uTriLightPos = gl.getUniformLocation(triProg, 'uLightPos');
    this.uTriLightCol = gl.getUniformLocation(triProg, 'uLightCol');
    this.uBlurTex = gl.getUniformLocation(blurProg, 'uTex');
    this.uBlurDir = gl.getUniformLocation(blurProg, 'uDir');
    this.uBlurThresh = gl.getUniformLocation(blurProg, 'uThresh');
    this.uCompScene = gl.getUniformLocation(compProg, 'uScene');
    this.uCompBloom = gl.getUniformLocation(compProg, 'uBloom');
    this.uCompStrength = gl.getUniformLocation(compProg, 'uBloomStrength');

    if (!this._listenersBound) {
      this.canvas.addEventListener?.('webglcontextlost', this._onLost);
      this.canvas.addEventListener?.('webglcontextrestored', this._onRestored);
      this._listenersBound = true;
    }
    this.ready = true;
  }

  dispose() {
    this.ready = false;
    if (this._listenersBound) {
      this.canvas?.removeEventListener?.('webglcontextlost', this._onLost);
      this.canvas?.removeEventListener?.('webglcontextrestored', this._onRestored);
      this._listenersBound = false;
    }
    this._freeFbos();
    if (this.gl) {
      const gl = this.gl;
      for (const v of [this.vao, this.triVao, this.emptyVao]) if (v) gl.deleteVertexArray(v);
      for (const b of [this.qBuf, this.instBuf, this.triBuf]) if (b) gl.deleteBuffer(b);
      for (const p of [this.bgProg, this.instProg, this.triProg, this.blurProg, this.compProg]) if (p) gl.deleteProgram(p);
    }
    this.vao = this.triVao = this.emptyVao = null;
    this.qBuf = this.instBuf = this.triBuf = null;
    this.bgProg = this.instProg = this.triProg = this.blurProg = this.compProg = null;
    this.gl = null;
  }

  _push(additive, cx, cy, hw, hh, rgba, shape, cosR = 1, sinR = 0, innerRatio = 0.0) {
    if (!Number.isFinite(cx) || !Number.isFinite(cy) || !Number.isFinite(hw) || !Number.isFinite(hh) ||
        !Number.isFinite(cosR) || !Number.isFinite(sinR) || !Number.isFinite(innerRatio)) return;
    const arr = additive ? this.addData : this.data;
    const idx = additive ? this.addCount : this.count;
    if (idx >= MAX_INSTANCES) return;
    const o = idx * FLOATS_PER_INST;
    arr[o] = cx; arr[o + 1] = cy; arr[o + 2] = hw; arr[o + 3] = hh;
    arr[o + 4] = ((rgba >>> 24) & 255) / 255;
    arr[o + 5] = ((rgba >>> 16) & 255) / 255;
    arr[o + 6] = ((rgba >>> 8) & 255) / 255;
    arr[o + 7] = (rgba & 255) / 255;
    arr[o + 8] = shape; arr[o + 9] = cosR; arr[o + 10] = sinR; arr[o + 11] = innerRatio;
    if (additive) this.addCount++; else this.count++;
  }

  _pushTri(additive, x0, y0, x1, y1, x2, y2, rgba, z16 = 0) {
    if (!Number.isFinite(x0) || !Number.isFinite(y0) || !Number.isFinite(x1) ||
        !Number.isFinite(y1) || !Number.isFinite(x2) || !Number.isFinite(y2)) return;
    const aByte = rgba & 255;
    const isDepthOpaque = !additive && z16 > 0 && aByte >= 252;
    const arr = additive ? this.addTriData : (isDepthOpaque ? this.depthTriData : this.triData);
    const idx = additive ? this.addTriCount : (isDepthOpaque ? this.depthTriCount : this.triCount);
    if (idx + 3 > MAX_TRI_VERTS) return;
    const r = ((rgba >>> 24) & 255) / 255;
    const g = ((rgba >>> 16) & 255) / 255;
    const b = ((rgba >>> 8) & 255) / 255;
    const a = aByte / 255;
    const depth = isDepthOpaque ? ((Math.min(65535, z16) / 65535.0) * 1.96 - 0.98) : 0.0;
    if (isDepthOpaque) this.hasDepthTris = true;
    const o = idx * FLOATS_PER_TRIV;
    arr[o] = x0; arr[o + 1] = y0; arr[o + 2] = depth; arr[o + 3] = r; arr[o + 4] = g; arr[o + 5] = b; arr[o + 6] = a; arr[o + 7] = 1; arr[o + 8] = 0; arr[o + 9] = 0;
    arr[o + 10] = x1; arr[o + 11] = y1; arr[o + 12] = depth; arr[o + 13] = r; arr[o + 14] = g; arr[o + 15] = b; arr[o + 16] = a; arr[o + 17] = 0; arr[o + 18] = 1; arr[o + 19] = 0;
    arr[o + 20] = x2; arr[o + 21] = y2; arr[o + 22] = depth; arr[o + 23] = r; arr[o + 24] = g; arr[o + 25] = b; arr[o + 26] = a; arr[o + 27] = 0; arr[o + 28] = 0; arr[o + 29] = 1;
    if (additive) this.addTriCount += 3;
    else if (isDepthOpaque) this.depthTriCount += 3;
    else this.triCount += 3;
  }

  renderAgdl(frame) {
    if (!this.ready || this.contextLost || !frame || !frame.dv) return false;
    const gl = this.gl;
    const dv = frame.dv;
    const end = Math.min(frame.totalBytes | 0, dv.byteLength);
    if (end < 40) return false;

    this.count = 0;
    this.addCount = 0;
    this.triCount = 0;
    this.depthTriCount = 0;
    this.addTriCount = 0;
    this.hasDepthTris = false;
    let bestLightScore = 0;
    this.lightX = 0.5; this.lightY = 0.36;
    this.lightR = 0.16; this.lightG = 0.88; this.lightB = 0.72;

    let clearRgba = 0x060A16FF;
    let themeTop = 0x060A16FF;
    let themeBot = 0x0D1630FF;
    let themeAcc = 0x1AE8A0FF;
    let themeGlow = 0x5B21B6FF;
    let hasTheme = false;

    const vw = frame.vw || 360;
    const vh = frame.vh || 640;
    let off = 40;
    while (off + 4 <= end) {
      const hdr = dv.getUint32(off, true);
      const op = hdr & 255;
      const flags = (hdr >>> 8) & 255;
      const additive = (flags & 1) !== 0;

      if (op === 1) {
        if (off + 8 > end) break;
        clearRgba = dv.getUint32(off + 4, true);
        if (!hasTheme) { themeTop = clearRgba; themeBot = clearRgba; }
        off += 8;
      } else if (op === 2) {
        if (off + 28 > end) break;
        const rad = ((hdr >>> 16) & 65535) / 16.0;
        const x = dv.getFloat32(off + 4, true), y = dv.getFloat32(off + 8, true);
        const w = dv.getFloat32(off + 12, true), h = dv.getFloat32(off + 16, true);
        const rgba = dv.getUint32(off + 20, true);
        const stroke = dv.getUint32(off + 24, true);
        if ((stroke & 255) > 0 && w > 2 && h > 2) {
          this._push(additive, x + w * 0.5, y + h * 0.5, w * 0.5 + 1.0, h * 0.5 + 1.0, stroke, 0, 1, 0, rad);
        }
        this._push(additive, x + w * 0.5, y + h * 0.5, w * 0.5, h * 0.5, rgba, 0, 1, 0, rad);
        off += 28;
      } else if (op === 3) {
        if (off + 24 > end) break;
        const cx = dv.getFloat32(off + 4, true), cy = dv.getFloat32(off + 8, true);
        const r = dv.getFloat32(off + 12, true), rgba = dv.getUint32(off + 16, true);
        const stroke = dv.getUint32(off + 20, true);
        if ((stroke & 255) > 0) {
          this._push(additive, cx, cy, r + 1.2, r + 1.2, stroke, 1);
        }
        this._push(additive, cx, cy, r, r, rgba, additive ? 4 : 1);
        if (additive && Number.isFinite(r) && Number.isFinite(cx) && Number.isFinite(cy) &&
            r > 0 && r > bestLightScore && r < vw * 0.45) {
          bestLightScore = r;
          this.lightX = cx / vw;
          this.lightY = cy / vh;
          this.lightR = ((rgba >>> 24) & 255) / 255;
          this.lightG = ((rgba >>> 16) & 255) / 255;
          this.lightB = ((rgba >>> 8) & 255) / 255;
        }
        off += 24;
      } else if (op === 4) {
        if (off + 28 > end) break;
        const x0 = dv.getFloat32(off + 4, true), y0 = dv.getFloat32(off + 8, true);
        const x1 = dv.getFloat32(off + 12, true), y1 = dv.getFloat32(off + 16, true);
        const w = Math.max(1.5, dv.getFloat32(off + 20, true)), rgba = dv.getUint32(off + 24, true);
        const dx = x1 - x0, dy = y1 - y0;
        const len = Math.hypot(dx, dy);
        if (len > 1e-4) {
          this._push(additive, (x0 + x1) * 0.5, (y0 + y1) * 0.5, len * 0.5, w * (additive ? 0.95 : 0.6), rgba, additive ? 3 : 0, dx / len, dy / len);
        }
        off += 28;
      } else if (op === 5) {
        if (off + 32 > end) break;
        const z16 = (hdr >>> 16) & 65535;
        const x0 = dv.getFloat32(off + 4, true), y0 = dv.getFloat32(off + 8, true);
        const x1 = dv.getFloat32(off + 12, true), y1 = dv.getFloat32(off + 16, true);
        const x2 = dv.getFloat32(off + 20, true), y2 = dv.getFloat32(off + 24, true);
        const rgba = dv.getUint32(off + 28, true);
        this._pushTri(additive, x0, y0, x1, y1, x2, y2, rgba, z16);
        off += 32;
      } else if (op === 6) {
        const tlen = (hdr >>> 16) & 65535;
        const rec = 24 + ((tlen + 3) & ~3);
        if (off + rec > end) break;
        off += rec;
      } else if (op === 7) {
        if (off + 20 > end) break;
        const stars = Math.min(256, (hdr >>> 16) & 65535);
        let seed = dv.getUint32(off + 4, true) || 1337;
        const scroll = dv.getFloat32(off + 8, true), rgba = dv.getUint32(off + 16, true);
        for (let s = 0; s < stars; s++) {
          seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
          const sx = ((seed >>> 8) % (vw * 10)) * 0.1;
          seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
          const syRaw = ((((seed >>> 8) % (vh * 10)) * 0.1) + scroll) % vh;
          const sy = syRaw < 0 ? syRaw + vh : syRaw;
          const sz = (s % 5 === 0) ? 2.4 : (s % 3 === 0 ? 1.6 : 1.0);
          this._push(true, sx, sy, sz, sz, rgba, 4);
        }
        off += 20;
      } else if (op === 8) {
        if (off + 28 > end) break;
        const cx = dv.getFloat32(off + 4, true), cy = dv.getFloat32(off + 8, true);
        const rIn = dv.getFloat32(off + 12, true), rOut = dv.getFloat32(off + 16, true);
        const rgba = dv.getUint32(off + 20, true);
        const ratio = rOut > 1e-4 ? Math.max(0.05, Math.min(0.95, rIn / rOut)) : 0.72;
        this._push(true, cx, cy, rOut, rOut, rgba, 2, 1, 0, ratio);
        off += 28;
      } else if (op === 9) {
        if (off + 36 > end) break;
        const cx = dv.getFloat32(off + 4, true), cy = dv.getFloat32(off + 8, true);
        const w = dv.getFloat32(off + 12, true), h = dv.getFloat32(off + 16, true);
        const rot = dv.getFloat32(off + 20, true), rgba = dv.getUint32(off + 24, true);
        this._push(additive, cx, cy, w * 0.5, h * 0.5, rgba, additive ? 4 : 1, Math.cos(rot), Math.sin(rot));
        off += 36;
      } else if (op === 10) {
        if (off + 20 > end) break; off += 20;
      } else if (op === 11) {
        if (off + 12 > end) break; off += 12;
      } else if (op === 12) {
        if (off + 20 > end) break;
        themeTop = dv.getUint32(off + 4, true);
        themeBot = dv.getUint32(off + 8, true);
        themeAcc = dv.getUint32(off + 12, true);
        themeGlow = dv.getUint32(off + 16, true);
        hasTheme = true;
        off += 20;
      } else break;
    }

    const cw = this.canvas.width | 0;
    const ch = this.canvas.height | 0;
    const useBloom = this._ensureFbos(cw, ch);

    gl.bindFramebuffer(gl.FRAMEBUFFER, useBloom ? this.sceneFbo : null);
    gl.viewport(0, 0, cw, ch);

    // Pass 0: World-theme gradient + aurora nebula backdrop
    if (hasTheme) {
      gl.disable(gl.BLEND);
      gl.useProgram(this.bgProg);
      gl.uniform4fv(this.uBgTop, unpackRgba(themeTop));
      gl.uniform4fv(this.uBgBot, unpackRgba(themeBot));
      gl.uniform4fv(this.uBgAccent, unpackRgba(themeAcc));
      gl.uniform4fv(this.uBgGlow, unpackRgba(themeGlow));
      gl.uniform1f(this.uBgTime, (frame.tick || 0) * 0.01667);
      gl.bindVertexArray(this.emptyVao);
      gl.drawArrays(gl.TRIANGLES, 0, 3);
    } else {
      const c = unpackRgba(clearRgba);
      gl.clearColor(c[0], c[1], c[2], 1.0);
      gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);
    }

    gl.enable(gl.BLEND);

    // Pass 1a-Z: Opaque 3D triangles with hardware 16-bit Z-buffer + dynamic point light
    if (this.depthTriCount > 0) {
      gl.clearDepth(1.0);
      gl.clear(gl.DEPTH_BUFFER_BIT);
      gl.enable(gl.DEPTH_TEST);
      gl.depthMask(true);
      gl.depthFunc(gl.LEQUAL);
      gl.disable(gl.BLEND);
      gl.useProgram(this.triProg);
      gl.uniform2f(this.uTriViewport, vw, vh);
      gl.uniform2f(this.uTriLightPos, this.lightX, this.lightY);
      gl.uniform3f(this.uTriLightCol, this.lightR, this.lightG, this.lightB);
      gl.bindVertexArray(this.triVao);
      gl.bindBuffer(gl.ARRAY_BUFFER, this.triBuf);
      gl.bufferSubData(gl.ARRAY_BUFFER, 0, this.depthTriData.subarray(0, this.depthTriCount * FLOATS_PER_TRIV));
      gl.drawArrays(gl.TRIANGLES, 0, this.depthTriCount);
      gl.disable(gl.DEPTH_TEST);
      gl.enable(gl.BLEND);
    }

    // Pass 1a-2D: Legacy depth-less & translucent 3D/2D triangles (exact painter's order)
    if (this.triCount > 0) {
      gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA);
      gl.useProgram(this.triProg);
      gl.uniform2f(this.uTriViewport, vw, vh);
      gl.uniform2f(this.uTriLightPos, this.lightX, this.lightY);
      gl.uniform3f(this.uTriLightCol, this.lightR, this.lightG, this.lightB);
      gl.bindVertexArray(this.triVao);
      gl.bindBuffer(gl.ARRAY_BUFFER, this.triBuf);
      gl.bufferSubData(gl.ARRAY_BUFFER, 0, this.triData.subarray(0, this.triCount * FLOATS_PER_TRIV));
      gl.drawArrays(gl.TRIANGLES, 0, this.triCount);
    }

    // Pass 1b: Alpha-blended instanced SDF geometry
    if (this.count > 0) {
      gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA);
      gl.useProgram(this.instProg);
      gl.uniform2f(this.uViewport, vw, vh);
      gl.bindVertexArray(this.vao);
      gl.bindBuffer(gl.ARRAY_BUFFER, this.instBuf);
      gl.bufferSubData(gl.ARRAY_BUFFER, 0, this.data.subarray(0, this.count * FLOATS_PER_INST));
      gl.drawArraysInstanced(gl.TRIANGLES, 0, 6, this.count);
    }

    // Pass 1c: Additive HDR glow triangles (3D warp gates, crystal beams)
    if (this.addTriCount > 0) {
      gl.blendFunc(gl.SRC_ALPHA, gl.ONE);
      gl.useProgram(this.triProg);
      gl.uniform2f(this.uTriViewport, vw, vh);
      gl.uniform2f(this.uTriLightPos, this.lightX, this.lightY);
      gl.uniform3f(this.uTriLightCol, this.lightR, this.lightG, this.lightB);
      gl.bindVertexArray(this.triVao);
      gl.bindBuffer(gl.ARRAY_BUFFER, this.triBuf);
      gl.bufferSubData(gl.ARRAY_BUFFER, 0, this.addTriData.subarray(0, this.addTriCount * FLOATS_PER_TRIV));
      gl.drawArrays(gl.TRIANGLES, 0, this.addTriCount);
    }

    // Pass 1d: Additive HDR glow particles, lasers, plasma rings & stars
    if (this.addCount > 0) {
      gl.blendFunc(gl.SRC_ALPHA, gl.ONE);
      gl.useProgram(this.instProg);
      gl.uniform2f(this.uViewport, vw, vh);
      gl.bindVertexArray(this.vao);
      gl.bindBuffer(gl.ARRAY_BUFFER, this.instBuf);
      gl.bufferSubData(gl.ARRAY_BUFFER, 0, this.addData.subarray(0, this.addCount * FLOATS_PER_INST));
      gl.drawArraysInstanced(gl.TRIANGLES, 0, 6, this.addCount);
    }

    // Pass 2: Half-res separable HDR Gaussian bloom + ACES filmic composite
    if (useBloom) {
      const hw = Math.max(8, (cw >> 1));
      const hh = Math.max(8, (ch >> 1));
      gl.disable(gl.BLEND);
      gl.bindVertexArray(this.emptyVao);
      gl.useProgram(this.blurProg);
      gl.uniform1i(this.uBlurTex, 0);

      // Horizontal bright-extract + blur (sceneTex -> blurFboA)
      gl.bindFramebuffer(gl.FRAMEBUFFER, this.blurFboA);
      gl.viewport(0, 0, hw, hh);
      gl.activeTexture(gl.TEXTURE0);
      gl.bindTexture(gl.TEXTURE_2D, this.sceneTex);
      gl.uniform2f(this.uBlurDir, 1.8 / hw, 0.0);
      gl.uniform1f(this.uBlurThresh, 0.34);
      gl.drawArrays(gl.TRIANGLES, 0, 3);

      // Vertical blur (blurTexA -> blurFboB)
      gl.bindFramebuffer(gl.FRAMEBUFFER, this.blurFboB);
      gl.bindTexture(gl.TEXTURE_2D, this.blurTexA);
      gl.uniform2f(this.uBlurDir, 0.0, 1.8 / hh);
      gl.uniform1f(this.uBlurThresh, 0.0);
      gl.drawArrays(gl.TRIANGLES, 0, 3);

      // Composite scene + bloom -> default screen FBO
      gl.bindFramebuffer(gl.FRAMEBUFFER, null);
      gl.viewport(0, 0, cw, ch);
      gl.useProgram(this.compProg);
      gl.activeTexture(gl.TEXTURE0);
      gl.bindTexture(gl.TEXTURE_2D, this.sceneTex);
      gl.uniform1i(this.uCompScene, 0);
      gl.activeTexture(gl.TEXTURE1);
      gl.bindTexture(gl.TEXTURE_2D, this.blurTexB);
      gl.uniform1i(this.uCompBloom, 1);
      gl.uniform1f(this.uCompStrength, this.reducedMotion ? this.bloomStrength * 0.45 : this.bloomStrength);
      gl.drawArrays(gl.TRIANGLES, 0, 3);
    }

    gl.bindVertexArray(null);
    return true;
  }
}

// Unified WebGL2 + Canvas2D HUD Text composite helper used by all AlienGames web pages.
// Automatically mounts a synced WebGL2 layer behind the HUD canvas and falls back to Canvas2D cleanly.
export class AlienCompositeRenderer {
  constructor(hudCanvas, opts = {}) {
    this.hudCanvas = hudCanvas;
    this.hudCtx = hudCanvas.getContext('2d');
    this.glCanvas = null;
    this.gl = null;
    if (opts.webgl2 !== false && typeof document !== 'undefined' && hudCanvas.parentElement) {
      try {
        const parent = hudCanvas.parentElement;
        if (getComputedStyle(parent).position === 'static') parent.style.position = 'relative';
        const glc = document.createElement('canvas');
        glc.width = hudCanvas.width;
        glc.height = hudCanvas.height;
        glc.style.cssText = 'position:absolute;inset:0;width:100%;height:100%;pointer-events:none;border-radius:inherit;z-index:0;';
        hudCanvas.style.position = 'relative';
        hudCanvas.style.zIndex = '1';
        hudCanvas.style.background = 'transparent';
        parent.insertBefore(glc, hudCanvas);
        const renderer = new AlienWebGL2Renderer(glc, opts);
        if (renderer.ready) {
          this.glCanvas = glc;
          this.gl = renderer;
        } else {
          glc.remove();
        }
      } catch (_) {
        this.gl = null;
      }
    }
  }

  get usingWebGL2() { return !!(this.gl && this.gl.ready && !this.gl.contextLost); }

  syncSize(w, h) {
    if (this.hudCanvas.width !== w || this.hudCanvas.height !== h) {
      this.hudCanvas.width = w;
      this.hudCanvas.height = h;
    }
    if (this.glCanvas && (this.glCanvas.width !== w || this.glCanvas.height !== h)) {
      this.glCanvas.width = w;
      this.glCanvas.height = h;
    }
  }

  render(frame, fallbackRender2D, audio = null, hapticsEnabled = true, lastSfxCommit = { seq: -1 }, ghostFrame = null) {
    if (!frame || !frame.dv) return;
    this.syncSize(this.hudCanvas.width, this.hudCanvas.height);
    if (this.usingWebGL2 && this.gl.renderAgdl(frame)) {
      const ctx = this.hudCtx;
      const cw = this.hudCanvas.width, ch = this.hudCanvas.height;
      ctx.clearRect(0, 0, cw, ch);
      ctx.save();
      ctx.scale(cw / (frame.vw || 360), ch / (frame.vh || 640));
      // Draw ghost silhouette overlay if racing a ?replay= ghost
      if (ghostFrame && ghostFrame.dv) {
        ctx.save();
        ctx.globalAlpha = 0.36;
        renderGhostOverlay2D(ctx, ghostFrame);
        ctx.restore();
      }
      // Draw crisp HUD text (op=6) + dispatch audio/haptic events (op=10, op=11)
      renderAgdlHudAndEvents(ctx, frame, audio, hapticsEnabled, lastSfxCommit);
      ctx.restore();
      return;
    }
    fallbackRender2D(this.hudCtx, frame, audio, hapticsEnabled, lastSfxCommit);
    if (ghostFrame && ghostFrame.dv) {
      const ctx = this.hudCtx;
      ctx.save();
      ctx.scale(this.hudCanvas.width / (frame.vw || 360), this.hudCanvas.height / (frame.vh || 640));
      ctx.globalAlpha = 0.36;
      renderGhostOverlay2D(ctx, ghostFrame);
      ctx.restore();
    }
  }

  dispose() {
    if (this.gl) this.gl.dispose();
    if (this.glCanvas) this.glCanvas.remove();
    this.gl = null; this.glCanvas = null;
  }
}

const TD = new TextDecoder();

function rgbaCss(u) {
  return `rgba(${(u >>> 24) & 255},${(u >>> 16) & 255},${(u >>> 8) & 255},${((u & 255) / 255).toFixed(3)})`;
}

export function renderAgdlHudAndEvents(ctx, frame, audio = null, hapticsEnabled = true, lastSfxCommit = { seq: -1 }) {
  const { dv, bytes, totalBytes, commitSeq } = frame;
  const emitEvents = commitSeq !== lastSfxCommit.seq;
  if (emitEvents) lastSfxCommit.seq = commitSeq;
  let off = 40;
  const end = Math.min(totalBytes | 0, dv.byteLength);
  while (off + 4 <= end) {
    const hdr = dv.getUint32(off, true);
    const op = hdr & 255;
    if (op === 1) off += 8;
    else if (op === 2) off += 28;
    else if (op === 3) off += 24;
    else if (op === 4) off += 28;
    else if (op === 5) off += 32;
    else if (op === 6) {
      const align = (hdr >>> 8) & 255;
      const tlen = (hdr >>> 16) & 65535;
      const rec = 24 + ((tlen + 3) & ~3);
      if (off + rec > end) break;
      const x = dv.getFloat32(off + 4, true), y = dv.getFloat32(off + 8, true);
      const rawSz = dv.getFloat32(off + 12, true);
      const sz = Number.isFinite(rawSz) ? Math.max(8, Math.min(256, rawSz)) : 12;
      const rgba = dv.getUint32(off + 16, true);
      if (Number.isFinite(x) && Number.isFinite(y)) {
        const txt = TD.decode(bytes.subarray(off + 24, off + 24 + tlen));
        ctx.font = `700 ${sz.toFixed(1)}px "SF Pro Display", -apple-system, system-ui, sans-serif`;
        ctx.textAlign = align === 1 ? 'center' : align === 2 ? 'right' : 'left';
        ctx.textBaseline = 'middle';
        ctx.fillStyle = 'rgba(4,8,18,0.65)';
        ctx.fillText(txt, x + 1, y + 1.5);
        ctx.fillStyle = rgbaCss(rgba);
        ctx.fillText(txt, x, y);
      }
      off += rec;
    } else if (op === 7) off += 20;
    else if (op === 8) off += 28;
    else if (op === 9) off += 36;
    else if (op === 10) {
      if (off + 20 > end) break;
      if (emitEvents && audio) {
        const sfxId = (hdr >>> 8) & 255;
        audio.trigger(sfxId, dv.getFloat32(off + 4, true), dv.getFloat32(off + 8, true), dv.getFloat32(off + 12, true));
      }
      off += 20;
    } else if (op === 11) {
      if (off + 12 > end) break;
      if (emitEvents && hapticsEnabled && typeof navigator !== 'undefined' && typeof navigator.vibrate === 'function') {
        const ms = Math.min(80, Math.max(4, (hdr >>> 16) & 65535));
        try { navigator.vibrate(ms); } catch (_) {}
      }
      off += 12;
    } else if (op === 12) off += 20;
    else break;
  }
}

export function renderGhostOverlay2D(ctx, frame) {
  const { dv, totalBytes } = frame;
  let off = 40;
  const end = Math.min(totalBytes | 0, dv.byteLength);
  ctx.strokeStyle = '#38BDF8';
  ctx.fillStyle = 'rgba(56,189,248,0.28)';
  ctx.lineWidth = 1.6;
  while (off + 4 <= end) {
    const hdr = dv.getUint32(off, true);
    const op = hdr & 255;
    if (op === 1) off += 8;
    else if (op === 2) off += 28;
    else if (op === 3) {
      if (off + 24 > end) break;
      const cx = dv.getFloat32(off + 4, true), cy = dv.getFloat32(off + 8, true), r = dv.getFloat32(off + 12, true);
      if (r >= 6 && r <= 26) {
        ctx.beginPath(); ctx.arc(cx, cy, r, 0, Math.PI * 2); ctx.stroke();
      }
      off += 24;
    } else if (op === 4) off += 28;
    else if (op === 5) {
      if (off + 32 > end) break;
      const x0 = dv.getFloat32(off + 4, true), y0 = dv.getFloat32(off + 8, true);
      const x1 = dv.getFloat32(off + 12, true), y1 = dv.getFloat32(off + 16, true);
      const x2 = dv.getFloat32(off + 20, true), y2 = dv.getFloat32(off + 24, true);
      ctx.beginPath(); ctx.moveTo(x0, y0); ctx.lineTo(x1, y1); ctx.lineTo(x2, y2); ctx.closePath(); ctx.stroke();
      off += 32;
    } else if (op === 6) {
      const tlen = (hdr >>> 16) & 65535;
      const rec = 24 + ((tlen + 3) & ~3);
      if (off + rec > end) break;
      off += rec;
    } else if (op === 7) off += 20;
    else if (op === 8) off += 28;
    else if (op === 9) {
      if (off + 36 > end) break;
      const cx = dv.getFloat32(off + 4, true), cy = dv.getFloat32(off + 8, true);
      const w = dv.getFloat32(off + 12, true), h = dv.getFloat32(off + 16, true);
      ctx.strokeRect(cx - w * 0.5, cy - h * 0.5, w, h);
      off += 36;
    } else if (op === 10) off += 20;
    else if (op === 11) off += 12;
    else if (op === 12) off += 20;
    else break;
  }
}

export function renderAgdlToCanvas2D(ctx, frame, audio = null, hapticsEnabled = true, lastSfxCommit = { seq: -1 }) {
  if (!frame || !frame.dv) return;
  const { dv, bytes, cmdCount, vw, vh, commitSeq } = frame;
  const end = Math.min(frame.totalBytes | 0, dv.byteLength);
  if (end < 40) return;
  const emitEvents = commitSeq !== lastSfxCommit.seq;
  if (emitEvents) lastSfxCommit.seq = commitSeq;
  let themeBgBot = null, off = 40;
  let depthTris = null;
  const flushDepthTris = () => {
    if (!depthTris || depthTris.length === 0) return;
    depthTris.sort((u, v) => v.z - u.z);
    for (let k = 0; k < depthTris.length; k++) {
      const t = depthTris[k];
      ctx.beginPath(); ctx.moveTo(t.x0, t.y0); ctx.lineTo(t.x1, t.y1); ctx.lineTo(t.x2, t.y2); ctx.closePath();
      ctx.fillStyle = rgbaCss(t.col); ctx.fill();
    }
    depthTris.length = 0;
  };
  for (let i = 0; i < cmdCount && off + 4 <= end; i++) {
    const hdr = dv.getUint32(off, true), op = hdr & 255, a = (hdr >>> 8) & 255, b = (hdr >>> 16) & 65535;
    if (op !== 5 || b === 0 || (a & 1) !== 0) flushDepthTris();
    if (op === 12) {
      if (off + 20 > end) break;
      themeBgBot = { top: rgbaCss(dv.getUint32(off + 4, true)), bot: rgbaCss(dv.getUint32(off + 8, true)) };
      off += 20;
    } else if (op === 1) {
      if (off + 8 > end) break;
      const col = dv.getUint32(off + 4, true);
      if (themeBgBot) {
        const g = ctx.createLinearGradient(0, 0, 0, vh);
        g.addColorStop(0, themeBgBot.top); g.addColorStop(1, themeBgBot.bot); ctx.fillStyle = g;
      } else ctx.fillStyle = rgbaCss(col);
      ctx.fillRect(0, 0, vw, vh); off += 8;
    } else if (op === 7) {
      if (off + 20 > end) break;
      const stars = Math.min(256, b);
      let s = (dv.getUint32(off + 4, true) || 0x13579bdf) >>> 0;
      const sy0 = dv.getFloat32(off + 8, true), px = dv.getFloat32(off + 12, true), tint = dv.getUint32(off + 16, true);
      if (Number.isFinite(vw) && Number.isFinite(vh) && vw > 0 && vh > 0 && Number.isFinite(sy0) && Number.isFinite(px)) {
        const tr = (tint >>> 24) & 255, tg = (tint >>> 16) & 255, tb = (tint >>> 8) & 255;
        for (let k = 0; k < stars; k++) {
          s ^= (s << 13) >>> 0; s ^= (s >>> 17); s ^= (s << 5) >>> 0;
          const sx = (s & 0xffff) / 65536 * vw;
          s ^= (s << 13) >>> 0; s ^= (s >>> 17); s ^= (s << 5) >>> 0;
          const d = 0.35 + ((s & 255) / 255) * 0.95, sy = ((((s >>> 8) & 0xffff) / 65536 * vh) + sy0 * d * px) % vh;
          ctx.fillStyle = (k & 3) === 0 ? `rgba(${tr},${tg},${tb},${(0.35 + d * 0.35).toFixed(2)})` : `rgba(220,248,255,${(0.2 + d * 0.45).toFixed(2)})`;
          ctx.fillRect(sx, sy < 0 ? sy + vh : sy, d > 1 ? 1.8 : 1.1, d > 1 ? 1.8 : 1.1);
        }
      }
      off += 20;
    } else if (op === 2) {
      if (off + 28 > end) break;
      const x = dv.getFloat32(off + 4, true), y = dv.getFloat32(off + 8, true), w = dv.getFloat32(off + 12, true), h = dv.getFloat32(off + 16, true);
      if (Number.isFinite(x) && Number.isFinite(y) && Number.isFinite(w) && Number.isFinite(h)) {
        const fill = dv.getUint32(off + 20, true), stroke = dv.getUint32(off + 24, true), rad = b / 16;
        ctx.beginPath();
        if (rad > 0 && w > 0 && h > 0 && typeof ctx.roundRect === 'function') ctx.roundRect(x, y, w, h, Math.max(0, Math.min(rad, w * 0.5, h * 0.5)));
        else ctx.rect(x, y, Math.max(0, w), Math.max(0, h));
        if ((fill & 255) > 0) { ctx.fillStyle = rgbaCss(fill); ctx.fill(); }
        if ((stroke & 255) > 0) { ctx.strokeStyle = rgbaCss(stroke); ctx.lineWidth = 1.25; ctx.stroke(); }
      }
      off += 28;
    } else if (op === 3) {
      if (off + 24 > end) break;
      const cx = dv.getFloat32(off + 4, true), cy = dv.getFloat32(off + 8, true), rawR = dv.getFloat32(off + 12, true);
      if (Number.isFinite(cx) && Number.isFinite(cy) && Number.isFinite(rawR)) {
        const r = Math.max(0.5, rawR);
        const fill = dv.getUint32(off + 16, true), stroke = dv.getUint32(off + 20, true), prev = ctx.globalCompositeOperation;
        if (a & 1) ctx.globalCompositeOperation = 'lighter';
        ctx.beginPath(); ctx.arc(cx, cy, r, 0, Math.PI * 2);
        if ((fill & 255) > 0) { ctx.fillStyle = rgbaCss(fill); ctx.fill(); }
        if ((stroke & 255) > 0) { ctx.strokeStyle = rgbaCss(stroke); ctx.lineWidth = 1.25; ctx.stroke(); }
        if (a & 1) ctx.globalCompositeOperation = prev;
      }
      off += 24;
    } else if (op === 4) {
      if (off + 28 > end) break;
      const x0 = dv.getFloat32(off + 4, true), y0 = dv.getFloat32(off + 8, true);
      const x1 = dv.getFloat32(off + 12, true), y1 = dv.getFloat32(off + 16, true);
      const rawLw = dv.getFloat32(off + 20, true);
      if (Number.isFinite(x0) && Number.isFinite(y0) && Number.isFinite(x1) && Number.isFinite(y1) && Number.isFinite(rawLw)) {
        const prev = ctx.globalCompositeOperation;
        if (a & 1) ctx.globalCompositeOperation = 'lighter';
        ctx.beginPath(); ctx.moveTo(x0, y0); ctx.lineTo(x1, y1);
        ctx.lineWidth = Math.max(0.5, rawLw); ctx.strokeStyle = rgbaCss(dv.getUint32(off + 24, true)); ctx.stroke();
        if (a & 1) ctx.globalCompositeOperation = prev;
      }
      off += 28;
    } else if (op === 5) {
      if (off + 32 > end) break;
      const x0 = dv.getFloat32(off + 4, true), y0 = dv.getFloat32(off + 8, true);
      const x1 = dv.getFloat32(off + 12, true), y1 = dv.getFloat32(off + 16, true);
      const x2 = dv.getFloat32(off + 20, true), y2 = dv.getFloat32(off + 24, true);
      const col = dv.getUint32(off + 28, true);
      if (Number.isFinite(x0) && Number.isFinite(y0) && Number.isFinite(x1) && Number.isFinite(y1) && Number.isFinite(x2) && Number.isFinite(y2)) {
        if (b > 0 && (a & 1) === 0 && (col & 255) >= 252) {
          if (!depthTris) depthTris = [];
          depthTris.push({ z: b, x0, y0, x1, y1, x2, y2, col });
        } else {
          flushDepthTris();
          const prev = ctx.globalCompositeOperation;
          if (a & 1) ctx.globalCompositeOperation = 'lighter';
          ctx.beginPath(); ctx.moveTo(x0, y0); ctx.lineTo(x1, y1); ctx.lineTo(x2, y2); ctx.closePath();
          ctx.fillStyle = rgbaCss(col); ctx.fill();
          if (a & 1) ctx.globalCompositeOperation = prev;
        }
      }
      off += 32;
    } else if (op === 6) {
      const rec = 24 + ((b + 3) & ~3);
      if (off + rec > end) break;
      const x = dv.getFloat32(off + 4, true), y = dv.getFloat32(off + 8, true), sz = dv.getFloat32(off + 12, true), rgba = dv.getUint32(off + 16, true);
      if (Number.isFinite(x) && Number.isFinite(y) && Number.isFinite(sz)) {
        ctx.font = `700 ${Math.max(9, Math.min(256, sz))}px ui-monospace, SFMono-Regular, Menlo, monospace`;
        ctx.textAlign = a === 1 ? 'center' : a === 2 ? 'right' : 'left'; ctx.textBaseline = 'alphabetic';
        ctx.fillStyle = rgbaCss(rgba); ctx.fillText(TD.decode(bytes.subarray(off + 24, off + 24 + b)), x, y);
      }
      off += rec;
    } else if (op === 8) {
      if (off + 28 > end) break;
      const cx = dv.getFloat32(off + 4, true), cy = dv.getFloat32(off + 8, true);
      const rawIn = dv.getFloat32(off + 12, true), rawOut = dv.getFloat32(off + 16, true);
      if (Number.isFinite(cx) && Number.isFinite(cy) && Number.isFinite(rawIn) && Number.isFinite(rawOut)) {
        const rIn = Math.max(0.5, rawIn), rOut = Math.max(rIn + 0.5, rawOut);
        const g = ctx.createRadialGradient(cx, cy, rIn * 0.25, cx, cy, rOut);
        g.addColorStop(0, rgbaCss(dv.getUint32(off + 20, true))); g.addColorStop(1, rgbaCss(dv.getUint32(off + 24, true)));
        ctx.fillStyle = g; ctx.beginPath(); ctx.arc(cx, cy, rOut, 0, Math.PI * 2); ctx.fill();
      }
      off += 28;
    } else if (op === 9) {
      if (off + 36 > end) break;
      const cx = dv.getFloat32(off + 4, true), cy = dv.getFloat32(off + 8, true), w = dv.getFloat32(off + 12, true), h = dv.getFloat32(off + 16, true);
      const rot = dv.getFloat32(off + 20, true), accent = dv.getUint32(off + 24, true), glow = dv.getUint32(off + 28, true);
      if (Number.isFinite(cx) && Number.isFinite(cy) && Number.isFinite(w) && Number.isFinite(h) && Number.isFinite(rot) && w > 0 && h > 0) {
        ctx.save(); ctx.translate(cx, cy); if (rot !== 0) ctx.rotate(rot);
        const gThr = ctx.createRadialGradient(0, h * 0.3, Math.min(2, w * 0.2), 0, h * 0.45, Math.max(0.5, w * 0.42));
        gThr.addColorStop(0, rgbaCss((glow & 0xffffff00) | 180)); gThr.addColorStop(1, 'rgba(0,0,0,0)');
        ctx.fillStyle = gThr; ctx.beginPath(); ctx.ellipse(0, h * 0.32, w * 0.44, h * 0.45, 0, 0, Math.PI * 2); ctx.fill();
        ctx.beginPath(); ctx.ellipse(0, 2, w * 0.5, h * 0.42, 0, 0, Math.PI * 2); ctx.fillStyle = '#11222c'; ctx.fill();
        ctx.lineWidth = 2; ctx.strokeStyle = rgbaCss(accent); ctx.stroke();
        ctx.beginPath(); ctx.ellipse(0, -3, w * 0.23, h * 0.36, 0, Math.PI, Math.PI * 2); ctx.fillStyle = rgbaCss((glow & 0xffffff00) | 200); ctx.fill();
        ctx.fillStyle = '#ffffff';
        for (const lx of [-0.34, -0.17, 0, 0.17, 0.34]) { ctx.beginPath(); ctx.arc(w * lx, 2, 2.1, 0, Math.PI * 2); ctx.fill(); }
        ctx.restore();
      }
      off += 36;
    } else if (op === 10) {
      if (off + 20 > end) break;
      if (emitEvents && audio) audio.trigger(a, dv.getFloat32(off + 4, true), dv.getFloat32(off + 8, true), dv.getFloat32(off + 12, true));
      off += 20;
    } else if (op === 11) {
      if (off + 12 > end) break;
      if (emitEvents && hapticsEnabled && typeof navigator !== 'undefined' && typeof navigator.vibrate === 'function') {
        try { navigator.vibrate(Math.max(4, Math.min(60, b))); } catch (_) {}
      }
      off += 12;
    } else break;
  }
  flushDepthTris();
}
