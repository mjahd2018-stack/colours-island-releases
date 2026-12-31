// WebGL 2 runtime for the islands: object-space sun, shadow map, night, emissive parts and the colour wave.
window.saql=function(canvas,{scene=window.SAQL_SCENE,prefix=''}={}){
  const gl=canvas.getContext('webgl2',{alpha:true,antialias:true,premultipliedAlpha:true});
  if(!gl||!scene?.parts?.length)throw Error('SAQL needs WebGL 2 and a built scene');
  const make=(vs,fs)=>{const p=gl.createProgram();for(const[t,b]of[[gl.VERTEX_SHADER,vs],[gl.FRAGMENT_SHADER,fs]]){const s=gl.createShader(t);gl.shaderSource(s,'#version 300 es\nprecision highp float;precision highp sampler2DShadow;\n'+b);gl.compileShader(s);if(!gl.getShaderParameter(s,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(s));gl.attachShader(p,s);gl.deleteShader(s)}gl.linkProgram(p);if(!gl.getProgramParameter(p,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(p));const u={};for(let i=0,n=gl.getProgramParameter(p,gl.ACTIVE_UNIFORMS);i<n;i++){const a=gl.getActiveUniform(p,i).name;u[a]=gl.getUniformLocation(p,a)}return{p,u}};
  const HEAD=`layout(location=0) in vec3 position;layout(location=1) in vec3 normal;
uniform vec3 pivot,travel,axis;uniform float angle,t;uniform mat3 L;
vec3 rot(vec3 v,vec3 a,float r){return v*cos(r)+cross(a,v)*sin(r)+a*dot(a,v)*(1.-cos(r));}
vec3 place(){return rot(position-pivot,axis,angle*t)+pivot+travel*t;}
vec3 sun(vec3 p){vec3 q=L*p;return vec3(q.xy/2.15,q.z/2.6);}`;
  const main=make(HEAD+`
uniform float yaw,pitch,dist,aspect,rise;uniform vec2 shift;out vec3 N,V,O,S;
vec3 orbit(vec3 v){return rot(rot(v,vec3(0,1,0),yaw),vec3(1,0,0),pitch);}
void main(){O=place();vec3 p=orbit(O+vec3(0,rise,0));N=rot(normal,axis,angle*t);V=vec3(0,0,dist)-p;S=sun(O);
gl_Position=vec4(2.6*p.x/aspect+shift.x*V.z,2.6*p.y+shift.y*V.z,1.002*V.z-.2002,V.z);}`,`
in vec3 N,V,O,S;out vec4 frag;
uniform vec3 base,key,eye,wave;uniform float rough,metal,night,dim,fade,time,clear;uniform sampler2DShadow map;
float h(vec2 p){return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5453);}
float ns(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h(i),h(i+vec2(1,0)),f.x),mix(h(i+vec2(0,1)),h(i+1.),f.x),f.y);}
void main(){vec3 v=normalize(eye-O),n=normalize(N);if(dot(n,v)<0.)n=-n;
 vec3 a=pow(base,vec3(2.2));bool em=metal>.99&&rough>.99;vec3 c;
 if(em)c=a*(1.+.25*max(0.,dot(n,v)))*mix(1.,1.55,night);
 else{float k=dot(n,key),vis=0.;
  if(k>0.){vec3 q=S*.5+.5;float b=.0035+.006*(1.-k);for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++)vis+=texture(map,vec3(q.xy+vec2(i,j)*.0011,q.z-b));vis/=9.;}
  if(rough<.2)n=normalize(n+.09*vec3(ns(O.xz*22.+time*.7)-.5,0.,ns(O.zx*19.-time*.6)-.5));
  a*=.93+.14*ns(O.xz*34.+O.y*21.);
  vec3 sun=mix(vec3(1.2,1.1,.94),vec3(.16,.2,.36),night),amb=mix(vec3(.38,.42,.47),vec3(.085,.105,.2),night);
  c=a*(amb*(1.+.45*n.y)+vec3(.10,.08,.05)*max(0.,-n.y)+sun*max(0.,k)*vis);
  vec3 r=reflect(-v,n);float fr=pow(1.-max(0.,dot(n,v)),5.);
  c+=(.04+.3*fr*(1.-rough))*pow(max(0.,dot(r,key)),mix(120.,6.,rough))*vis*(1.-.85*rough)*3.*sun;
  c+=fr*.10*mix(vec3(.7,.85,1.),vec3(.1,.14,.3),night)*(1.-.5*rough);
  c+=night*a*vec3(1.,.62,.26)*.42*exp(-2.2*max(0.,O.y))*(.5+.5*ns(O.xz*3.))*(1.-.35*rough);}
 // موجة اللون: خارجها رمادي تحت العاصفة
 float d=length(O.xz-wave.xy)+.16*ns(O.xz*6.+O.y*4.)+.35*max(0.,-O.y-.1),in_=1.-smoothstep(wave.z-.05,wave.z+.05,d);
 float g=dot(c,vec3(.3,.5,.2));vec3 dead=mix(vec3(g),vec3(g)*vec3(.86,.93,1.02),.7)*(em?.5:.62)+.012;c=mix(dead,c,in_);
 c+=vec3(1.,.82,.45)*.9*exp(-pow((d-wave.z)/.035,2.))*step(.02,wave.z)*(1.-step(4.,wave.z));
 c=c/(1.+.22*c);frag=vec4(pow(max(c,0.),vec3(1./2.2)),1.)*fade;}`);
  const deep=make(HEAD+'void main(){vec3 q=sun(place());gl_Position=vec4(q.xy,q.z,1.);}','void main(){}');
  const unit=a=>{const l=Math.hypot(...a);return a.map(x=>x/l)},cross=(a,b)=>[a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]];
  const key=unit([-.62,.95,.7]),X=unit(cross([0,1,0],key)),Y=cross(key,X),L=new Float32Array([X[0],Y[0],-key[0],X[1],Y[1],-key[1],X[2],Y[2],-key[2]]);
  const Z=innerWidth<700?1024:2048,tex=gl.createTexture(),fbo=gl.createFramebuffer();gl.bindTexture(gl.TEXTURE_2D,tex);gl.texStorage2D(gl.TEXTURE_2D,1,gl.DEPTH_COMPONENT24,Z,Z);
  for(const[k,v]of[['MIN_FILTER','LINEAR'],['MAG_FILTER','LINEAR'],['WRAP_S','CLAMP_TO_EDGE'],['WRAP_T','CLAMP_TO_EDGE'],['COMPARE_MODE','COMPARE_REF_TO_TEXTURE'],['COMPARE_FUNC','LEQUAL']])gl.texParameteri(gl.TEXTURE_2D,gl['TEXTURE_'+k],gl[v]);
  gl.bindFramebuffer(gl.FRAMEBUFFER,fbo);gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.DEPTH_ATTACHMENT,gl.TEXTURE_2D,tex,0);gl.drawBuffers([gl.NONE]);gl.bindFramebuffer(gl.FRAMEBUFFER,null);
  const cache={};const group=pre=>cache[pre]??=scene.parts.filter(p=>p.id.startsWith(pre)).map(p=>{const vao=gl.createVertexArray();gl.bindVertexArray(vao);gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ARRAY_BUFFER,new Float32Array(p.vertices),gl.STATIC_DRAW);gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,new Uint32Array(p.indices),gl.STATIC_DRAW);for(let i=0;i<2;i++){gl.enableVertexAttribArray(i);gl.vertexAttribPointer(i,3,gl.FLOAT,false,24,i*12)}return{p,vao,n:p.indices.length}});
  let draws=0,scale=1;
  function draw({show=prefix,yaw=0,pitch=0,distance=5,rise=0,shift=[0,0],parts={},colors={},omit=[],wave=[0,0,9],night=0,fade=1,time=0}={}){
    const dpr=Math.min(2,devicePixelRatio||1)*scale,w=Math.max(1,Math.round(canvas.clientWidth*dpr)),h=Math.max(1,Math.round(canvas.clientHeight*dpr));if(canvas.width!==w||canvas.height!==h){canvas.width=w;canvas.height=h}
    const M=group(show).filter(m=>!omit.includes(m.p.id)),place=(u,p)=>{gl.uniform3fv(u.pivot,p.pivot);gl.uniform3fv(u.travel,p.travel);gl.uniform3fv(u.axis,p.axis);gl.uniform1f(u.angle,p.angle);gl.uniform1f(u.t,parts[p.id]??0)};
    gl.enable(gl.DEPTH_TEST);gl.bindTexture(gl.TEXTURE_2D,null);gl.bindFramebuffer(gl.FRAMEBUFFER,fbo);gl.viewport(0,0,Z,Z);gl.clear(gl.DEPTH_BUFFER_BIT);gl.useProgram(deep.p);gl.uniformMatrix3fv(deep.u.L,false,L);
    for(const m of M){gl.bindVertexArray(m.vao);place(deep.u,m.p);gl.drawElements(gl.TRIANGLES,m.n,gl.UNSIGNED_INT,0)}
    gl.bindFramebuffer(gl.FRAMEBUFFER,null);gl.bindTexture(gl.TEXTURE_2D,tex);gl.viewport(0,0,w,h);gl.clearColor(0,0,0,0);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);
    const u=main.u;gl.useProgram(main.p);const f=(k,v)=>u[k]&&gl.uniform1f(u[k],v);f('yaw',yaw);f('pitch',pitch);f('dist',distance);f('aspect',w/h);f('rise',rise);f('night',night);f('fade',fade);f('time',time);gl.uniform2fv(u.shift,shift);gl.uniform3fv(u.wave,wave);gl.uniform3fv(u.key,key);gl.uniformMatrix3fv(u.L,false,L);
    // العين في إحداثيات الجزيرة
    const cp=Math.cos(pitch),sp=Math.sin(pitch),ez=distance*cp,ey=distance*sp;gl.uniform3f(u.eye,-Math.sin(yaw)*ez,ey-rise,Math.cos(yaw)*ez);
    for(const{p,vao,n}of M){gl.bindVertexArray(vao);place(u,p);f('rough',p.rough);f('metal',p.metal);const c=colors[p.id]??p.color;gl.uniform3f(u.base,(c>>16&255)/255,(c>>8&255)/255,(c&255)/255);gl.drawElements(gl.TRIANGLES,n,gl.UNSIGNED_INT,0)}
    if(!draws&&gl.getError()!==gl.NO_ERROR)throw Error('SAQL draw failed');canvas.dataset.saqlBuild=scene.build;canvas.dataset.saqlFrames=String(++draws)}
  return{draw,warm:group,set quality(v){scale=v},get quality(){return scale}}};
