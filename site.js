(()=>{const $=s=>document.querySelector(s),$$=s=>[...document.querySelectorAll(s)],R=document.documentElement,calm=matchMedia('(prefers-reduced-motion:reduce)').matches;
if(/iPhone|iPad|iPod/.test(navigator.userAgent))$('#ios').style.display='block';
const VALS=[[["الأمانة","البرتقال الضائع","وجدت البرتقال ولم تأخذ منه شيئًا، بل أعدته إلى صاحبه. هذه هي الأمانة."],["النظافة","الشاطئ النظيف","جمعت المخلفات وفرزتها، فحميت البحرَ والحيوانات. النظافةُ أن نترك المكانَ جميلًا لنا ولغيرنا."],["العلم والتركيز","أحجار الحكمة","راقبت بهدوء، وحفظت، ثم طبَّقت. بالانتباه والتَّكرار تقوى الذاكرة."],["الرحمة","وادي الأعاصير","خاف الثعلبُ وحده، فذهبت إليه بلطف. الرحيمُ يساعد كلَّ مخلوقٍ ضعيف."],["التعاون","جسر القرية","كلُّ واحدٍ حمل جزءًا، فصار الثقيلُ خفيفًا. هذا هو التعاون."],["الصبر","قمة الريح","كان الجبل عاليًا، لكنك صعدت خطوةً بعد خطوة. هذا هو الصبر."],["إتقان العمل","نور المنارة","راجعت كلَّ قطعة حتى صارت في مكانها الصحيح. هذا هو الإتقان."]],[["الصدق","ساعة المدينة","كان قولُ الحقيقة صعبًا، لكنه أصلح المشكلة. الصدقُ يُنجي."],["احترام الكبير","طريق الجد","مشيت على قدر خُطوة الجد، وكلَّمته بلطف. هذا هو احترامُ الكبير."],["آداب الطريق","إشارات المدينة","انتظرت الإشارة ونظرت قبل العبور. الالتزامُ بالنظام يحميك ويحمي غيرك."],["حفظ الوقت","ساعي البريد","خطَّطت قبل أن تبدأ، فكفاك الوقت. الوقتُ كنزٌ لا يعود."],["مساعدة المحتاج","سلال الخير","قسَّمت الطعام بالعدل، وأعطيته بلطف. هكذا نساعد المحتاج."],["التسامح","الصديقتان","سمعت من الاثنتين، ولم تَمِل مع واحدة. والتسامحُ أعاد الصداقة."],["حب الخير للناس","أنوار المدينة","لم تُفكِّر في نفسك فقط، بل أحببت الخيرَ لكل الناس."]],[["حفظ النعمة","قنوات الماء","أصلحت التسرُّب وحفظت الماء. من شكر النعمة ألا نُسرف فيها."],["الكرم","ضيوف القافلة","قدَّمت أحسنَ ما عندك بوجهٍ مبتسم. هذا هو الكرم."],["بر الوالدين","دواء الأم","تعبت لتُحضر الدواء. وبرُّ الوالدين أن نساعدهما ونُحسن الكلام معهما."],["الشجاعة","الكهف المظلم","خِفت قليلًا، لكنك فكَّرت وتقدَّمت. الشجاعةُ ليست تهوُّرًا."],["العدل وعدم الغش","سباق الجمال","رأيت الطريقَ المختصر ولم تسلكه. الفوزُ بالغش ليس فوزًا."],["الوفاء بالوعد","الوعد","كانت العاصفة عذرًا سهلًا، لكنك وفيت. الناسُ يثقون بمن يفي بوعده."],["الشكر","عودة الواحة","تذكَّرت النعمَ حولك وشكرت من ساعدك. الشكرُ يزيد الفرح."]]];
const P=['a_','b_','c_'],GEM=[[0xffb52e,0x35c1ff,0x9b6bff,0xff7a3d,0x3ddc84,0xff5470,0xffe45c],[0x35c1ff,0xffb52e,0xff5470,0x3ddc84,0xff7a3d,0x9b6bff,0xffe45c],[0x35c1ff,0xffb52e,0x3ddc84,0xff5470,0xff7a3d,0x9b6bff,0xffe45c]];
const RAD=[0,.5,.75,.98,1.16,1.34,1.54,2.5],YAW=[-.35,.5,-.5],PIT=[.4,.44,.44],ease=(a,b,k)=>a+(b-a)*k,cl=(x,a,b)=>Math.min(b,Math.max(a,x));
const world=$('#world'),cv=$('#c'),tell=$('#tell'),ch=$('#ch'),sb=$$('#st button');
let s=0,done=[new Set,new Set,new Set],rad=[0,0,0],yaw=YAW[0],pit=PIT[0],vy=0,ty=null,been=[1],fade=1,next=null,g=Array(7).fill(0),intro=true,held=0;
function chips(){ch.replaceChildren(...VALS[s].map((v,i)=>{const b=document.createElement('button');b.textContent=v[0];b.style.setProperty('--c','#'+GEM[s][i].toString(16).padStart(6,'0'));b.setAttribute('aria-pressed',done[s].has(i));b.onclick=()=>{intro=false;done[s].has(i)&&done[s].size<7?done[s].delete(i):done[s].add(i);say(i);marks();wake()};return b}));marks()}
function marks(){[...ch.children].forEach((b,i)=>b.setAttribute('aria-pressed',done[s].has(i)));$('#storm').hidden=done[s].size==0}
function say(i){const v=VALS[s][i],b=document.createElement('b'),p=document.createElement('p');b.textContent=v[0]+'، في مهمة «'+v[1]+'»';p.textContent=v[2];tell.replaceChildren(b,p);if(done[s].size==7){const e=document.createElement('p');e.textContent='عادت كل الألوان إلى المكان.';tell.append(e)}}
function idle(){const p=document.createElement('p');p.textContent=done[s].size==7?'سبع مهمات في كل مرحلة، ولكل مهمة قيمة. اضغط أي قيمة لتقرأ درسها.':'المكان رمادي الآن. اضغط قيمة ليعود جزء من لونه.';tell.replaceChildren(p)}
function stage(n){if(n==s&&next==null)return;intro=false;next=n;if(!been[n]){been[n]=1;for(let k=0;k<7;k++)done[n].add(k)}sb.forEach((b,i)=>b.setAttribute('aria-pressed',i==n));world.dataset.s=n;const o=s;s=n;chips();idle();s=o;if(!eng||calm)swap();wake()}
function swap(){s=next;next=null;if(!eng)$('#view img').src='generated/'+['hero','city','oasis'][s]+'.png';yaw=YAW[s]-(calm?0:.9);ty=YAW[s];pit=PIT[s];g.fill(0);rad[s]=calm?RAD[done[s].size]:0;if(calm)yaw=YAW[s]}
sb.forEach((b,i)=>b.onclick=()=>stage(i));
$('#storm').onclick=()=>{intro=false;done[s].clear();marks();idle();wake()};
for(let k=0;k<7;k++)done[0].add(k);chips();idle();

/* --- المشهد الرئيسي --- */
let eng=null,seen=true,run=0,last=0,slow=0,t0=0;
try{eng=saql(cv,{prefix:'a_'})}catch(e){R.classList.add('dead')}
const wake=()=>{if(eng&&!run&&seen&&!document.hidden){last=0;run=requestAnimationFrame(tick)}};
function tick(now){run=0;if(!seen||document.hidden)return;const dt=last?Math.min(.05,(now-last)/1000):.016;
 if(last){slow=ease(slow,now-last,.06);if(slow>30&&eng.quality>.55){eng.quality*=.82;slow=18}}last=now;t0+=calm?0:dt;const k=1-Math.exp(-dt*5);
 if(next!=null){fade=Math.max(0,fade-dt*4.5);if(!fade)swap()}else fade=Math.min(1,fade+dt*3);
 if(!held){if(ty!=null){yaw=ease(yaw,ty,k*.7);if(Math.abs(yaw-ty)<.01)ty=null}else{yaw+=vy*dt;vy=ease(vy,calm?0:.1,1-Math.exp(-dt*1.6))}pit=ease(pit,PIT[s],k*.25)}
 const full=done[s].size==7,to=intro&&t0<.7&&!calm?0:RAD[done[s].size];if(calm)rad[s]=to;else rad[s]=to>rad[s]?Math.min(to,rad[s]+dt*(full?1.05:.9)):Math.max(to,rad[s]-dt*2.2);
 const parts={},p=P[s];for(let i=0;i<7;i++){g[i]=ease(g[i],done[s].has(i)?1:0,k);parts[p+'gem'+i]=g[i]+(done[s].has(i)&&!calm?.12*Math.sin(t0*2+i):0)}
 const fly=(.06+t0*.035)%1;for(const x of['fk1','fk2','fk3','fln','ftop','fleg','fskin','fhair','fbag'])parts['a_'+x]=fly;parts[p+'cloud']=(t0*.008)%1;
 const a=cv.clientWidth/Math.max(1,cv.clientHeight),d=Math.max(s==0?4.75:4.6,4.35/a);
 try{eng.draw({show:p,yaw,pitch:pit,distance:d,rise:s==0?-.12:-.05,parts,wave:[0,.1,rad[s]>=2.45?9:rad[s]],night:s==1?.78:0,fade,time:t0})}catch(e){eng=null;R.classList.add('dead');return}
 R.classList.add('live');if(calm&&next==null&&fade==1&&!held&&g.every((x,i)=>Math.abs(x-(done[s].has(i)?1:0))<.01))return;run=requestAnimationFrame(tick)}
cv.addEventListener('webglcontextlost',e=>{e.preventDefault();eng=null;R.classList.remove('live');R.classList.add('dead')});
let px=0,py=0,pt=0;cv.onpointerdown=e=>{held=1;px=e.clientX;py=e.clientY;pt=e.timeStamp;ty=null;vy=0;cv.setPointerCapture(e.pointerId);wake()};
cv.onpointermove=e=>{if(!held)return;const dx=e.clientX-px,dy=e.clientY-py,q=Math.max(8,e.timeStamp-pt)/1000;px=e.clientX;py=e.clientY;pt=e.timeStamp;yaw+=dx*.0075;vy=ease(vy,cl(dx*.0075/q,-5,5),.4);if(e.pointerType=='mouse')pit=cl(pit+dy*.005,.12,1.1);if(Math.abs(dx)>1)R.classList.add('moved');wake()};
cv.onpointerup=cv.onpointercancel=()=>{held=0;wake()};
cv.onkeydown=e=>{const m={ArrowLeft:[-.25,0],ArrowRight:[.25,0],ArrowUp:[0,-.12],ArrowDown:[0,.12]}[e.key];if(m){ty=(ty??yaw)+m[0];pit=cl(pit+m[1],.12,1.1)}else if(e.key==' ')stage((s+1)%3);else if(e.key=='Escape')ty=YAW[s];else return;e.preventDefault();wake()};
new IntersectionObserver(e=>{seen=e[0].isIntersecting;wake()}).observe($('#view'));
document.addEventListener('visibilitychange',()=>{wake();wakeP()});addEventListener('resize',()=>{wake();wakeP()});wake();

/* --- جوال التثبيت --- */
const ph=$('#ph'),pc=$('#p'),sp=$$('.steps button');let pe=null,ps=0,pin=0,prun=0,plast=0,st=0;
const HIDE=[['card','text','ok','no','bar','track','knob'],['arrow','bar','track','knob','icon','hw','hr'],['card','text','ok','no','track','knob','arrow'],['ok','no','btn','arrow','bar','icon','hw','hr'],['card','text','ok','no','track','knob','arrow'],['card','text','ok','no','bar','track','knob','arrow','btn']];
function step(i){if(i==ps&&st)return;ps=i;st=0;sp.forEach((b,k)=>k==i?b.setAttribute('aria-current','step'):b.removeAttribute('aria-current'));ph.classList.toggle('land',i==5);wakeP()}
const wakeP=()=>{if(pe&&!prun&&pin&&!document.hidden){plast=0;prun=requestAnimationFrame(tickP)}};
function tickP(now){prun=0;if(!pin||document.hidden)return;const dt=plast?Math.min(.05,(now-plast)/1000):.016;plast=now;st+=dt;const t=calm?3:st,omit=HIDE[ps].map(x=>'p_'+x),parts={},colors={},press=a=>Math.max(0,Math.sin(cl((t%3-a)/.45,0,1)*Math.PI));
 const fills=ps==2||ps==4?cl(Math.floor((t%4.5)*(ps==2?4:3.2)),0,8):0;for(let i=0;i<8;i++){if(i>=fills)omit.push('p_fill'+i);parts['p_fill'+i]=i==fills-1?.6:0}
 if(ps==0||ps==2||ps==4)parts.p_btn=ps==0?press(1.2):fills==8?press(2.3):0;if(ps==1)parts.p_ok=press(1.2);if(ps==3){const k=cl(((t%3.6)-.9)/.35,0,1);parts.p_knob=k;colors.p_track=k>.5?0x1f8f52:0xaab4b8}if(ps==5)colors.p_screen=0x8fd3ea;
 try{pe.draw({show:'p_',yaw:ps==5?-.12:-.32+.07*Math.sin(st*.8),pitch:.1,distance:4.35,omit,parts,colors,time:0})}catch(e){pe=null;R.classList.remove('live2');return}
 R.classList.add('live2');if(!calm)prun=requestAnimationFrame(tickP)}
new IntersectionObserver(e=>{pin=e[0].isIntersecting;if(pin&&!pe&&!R.classList.contains('dead2')){try{pe=saql(pc,{prefix:'p_'})}catch(x){R.classList.add('dead2')}}wakeP()},{rootMargin:'200px'}).observe(ph);
sp.forEach((b,i)=>b.onclick=()=>{lock=Date.now()+4000;st=0;step(i)});let lock=0;step(0);
addEventListener('scroll',()=>{R.classList.toggle('down',scrollY>40);if(Date.now()<lock||!pin)return;const small=innerWidth<=860,mid=innerHeight*(small?.66:.5);let best=0,bd=1e9;sp.forEach((b,i)=>{const r=b.getBoundingClientRect(),d=Math.abs((r.top+r.bottom)/2-mid);if(d<bd){bd=d;best=i}});if(best!=ps)step(best)},{passive:true});

/* --- السؤال --- */
const ans=$$('.q button'),out=$('.q output');ans.forEach(b=>b.onclick=()=>{ans.forEach(x=>x.className='');const y='y'in b.dataset;b.className=y?'y':'n';out.textContent=y?'أحسنت! الأمين يعيد الشيء إلى صاحبه حتى لو لم يره أحد.':'فكّر مرة أخرى: ماذا يتمنى صاحب القلم؟'});

/* --- المقاطع: يُنشأ المشغّل عند الاقتراب منها --- */
const all=[];$$('a[data-t]').forEach(a=>{const make=()=>{const v=document.createElement('video');v.src=a.href+'#t='+a.dataset.t;v.controls=true;v.playsInline=true;v.preload='metadata';v.setAttribute('aria-label',a.textContent);let first=true;v.onplay=()=>{if(first){first=false;v.currentTime=0}all.forEach(o=>o!=v&&o.pause())};all.push(v);return v};
 if(a.parentNode.classList.contains('v'))new IntersectionObserver((e,o)=>{if(e[0].isIntersecting){o.disconnect();a.replaceWith(make())}},{rootMargin:'300px'}).observe(a);
 else a.onclick=e=>{e.preventDefault();const d=document.createElement('div'),v=make();d.className='v';d.append(v);a.replaceWith(d);v.play()}});
})();
