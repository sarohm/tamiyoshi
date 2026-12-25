'use strict';
const T = {
  he: {title:'תמיושי',lang:'English',soundOn:'צליל פועל',soundOff:'צליל כבוי',feed:'להאכיל',play:'לשחק',clean:'לנקות',sleep:'לישון',wake:'להעיר',heal:'תרופה',warm:'לחמם',jump:'לקפוץ!',out:'לצאת',park:'לפארק',beach:'לים',moon:'לירח',stay:'להישאר בבית',home:'הביתה',where:'לאן הולכים?',chase:'לרדוף אחרי פרפר',swim:'לשחות',float:'לרחף',at_park:'איזה כיף בפארק!',at_beach:'המים נעימים!',at_moon:'אני על הירח!',yay:'יש! עוד פעם!',met:'פגשתי את מיכאל!',wrongMed:'לא הייתי חולה! עכשיו אני כן.',shh:'ששש... אני ישן.',tooSick:'כואב לי. קודם תרופה.',tooTired:'אין לי כוח. קודם לישון.',together:'כיף פה עם מיכאל!',backHome:'חזרנו הביתה.',outing:'בא לי לצאת לטייל!',rested:'ישנתי מספיק. אפשר להעיר אותי.',fresh:'להתחיל מחדש',chick:'אפרוח',cat:'חתול',rabbit:'ארנב',choose:'איזו חיה תרצה לגדל?',install:'להתקין בטלפון',stuffed:'אוף, אכלתי יותר מדי.',tooMuch:'אכלתי יותר מדי ועכשיו כואבת לי הבטן.',noSleep:'לא ישנתי מספיק ונהייתי חולה.',
    food:'שובע',fun:'שמחה',energy:'אנרגיה',health:'בריאות',nameQ:'בקעה חיה! איך קוראים לה?',ok:'זה השם',
    egg:'יש כאן ביצה. חימום עוזר לה לבקוע.',warmer:'הביצה זזה קצת.',idle:'הכול טוב.',hungry:'בא לי לאכול!',bored:'בא לי לשחק!',tired:'בא לי לישון!',dirty:'אפשר לנקות פה?',sick:'כואב לי. אפשר תרופה?',alerts:'להפעיל התראות',alertsNo:'ההתראות חסומות בהגדרות הדפדפן',asleep:'ששש, ישנים.',
    ate:'טעים!',cleaned:'נקי.',healed:'כבר יותר טוב.',run:'לקפוץ מעל המכשולים!',over:(n,b)=>`קפצתי מעל ${n}. השיא: ${b}`,shot:'איי! רק דקירה קטנה.',sweeping:'מטאטאים...',gone:'החיה עזבה לחפש מקום אחר. אפשר להתחיל שוב.',grew:'גדלתי!',
    age:(d,h)=>`גיל: ${d} ימים ו־${h} שעות`,note:'החיה נשמרת בדפדפן הזה, והזמן עובר גם כשהדף סגור.'},
  en: {title:'Tamiyoshi',lang:'עברית',soundOn:'Sound on',soundOff:'Sound off',feed:'Feed',play:'Play',clean:'Clean',sleep:'Sleep',wake:'Wake',heal:'Medicine',warm:'Warm it',jump:'Jump!',out:'Go out',park:'Park',beach:'Beach',moon:'Moon',stay:'Stay home',home:'Go home',where:'Where shall we go?',chase:'Chase a butterfly',swim:'Swim',float:'Float',at_park:'The park is so much fun!',at_beach:'The water is lovely!',at_moon:'I’m on the moon!',yay:'Yes! Again!',met:'I met Michael!',wrongMed:'I wasn’t ill! Now I am.',shh:'Shh... I’m asleep.',tooSick:'I feel ill. Medicine first.',tooTired:'I’m worn out. Sleep first.',together:'It’s fun here with Michael!',backHome:'We’re back home.',outing:'I want to go out!',rested:'I’ve slept enough. You can wake me.',fresh:'Start again',chick:'Chick',cat:'Cat',rabbit:'Rabbit',choose:'Which animal would you like to raise?',install:'Install on phone',stuffed:'Oof, I ate too much.',tooMuch:'I ate far too much and now my tummy hurts.',noSleep:'I didn’t get enough sleep and now I’m ill.',
    food:'Food',fun:'Fun',energy:'Energy',health:'Health',nameQ:'It hatched! What is its name?',ok:'That’s the name',
    egg:'There is an egg here. Warming it helps it hatch.',warmer:'The egg moved a little.',idle:'All is well.',hungry:'I want to eat!',bored:'I want to play!',tired:'I want to sleep!',dirty:'Could you clean up in here?',sick:'I feel ill. Can I have medicine?',alerts:'Turn on alerts',alertsNo:'Alerts are blocked in the browser settings',asleep:'Shh, sleeping.',
    ate:'Tasty!',cleaned:'All clean.',healed:'Feeling better.',run:'Jump over the obstacles!',over:(n,b)=>`Jumped over ${n}. Best: ${b}`,shot:'Ouch! Just a little jab.',sweeping:'Sweeping...',gone:'Your pet left to find another home. You can start again.',grew:'I grew!',
    age:(d,h)=>`Age: ${d} days, ${h} hours`,note:'Your pet is saved in this browser, and time passes even when the page is closed.'}
};
const KEY='tamiyoshi-v2', H=3600, $=id=>document.getElementById(id);
const clamp=n=>Math.max(0,Math.min(100,n));
const local=['localhost','127.0.0.1'].includes(location.hostname);
const speed=local?Math.max(1,Number(new URLSearchParams(location.search).get('speed'))||1):1; // testing only

const newPet=()=>({stage:'choose',kind:'chick',sick:false,stuffed:0,awakeTired:0,name:'',warmth:0,food:55,fun:50,energy:85,health:100,age:0,poop:0,dirt:0,poopIn:.5*H,asleep:false,care:70,crown:false,place:'',friend:false,placeFor:0,sinceOut:0,best:0,last:0,at:Date.now()});
let pet, prefs={lang:'he',sound:false};
function load(){
  try{
    const s=JSON.parse(localStorage.getItem(KEY));
    if(s&&s.pet&&Number.isFinite(s.pet.at)){pet={...newPet(),...s.pet};prefs={...prefs,...s.prefs};if(!T[prefs.lang])prefs.lang='he';return}
  }catch{}
  pet=newPet();
}
function save(){try{localStorage.setItem(KEY,JSON.stringify({pet,prefs}))}catch{}}

// All needs are 0-100. Rates are in game seconds.
function step(dt){
  const p=pet;
  if(p.stage==='gone'||p.stage==='choose')return;
  if(p.stage==='egg'){p.warmth+=dt*100/60;if(p.warmth>=100)hatch();return}
  p.age+=dt;
  const slow=p.asleep?.35:1;
  // Asleep is the quiet mode: needs fall slowly, stop at 15 and never do harm.
  const drop=(v,hours)=>p.asleep?Math.max(Math.min(v,15),v-dt*100/(hours*H)*slow):clamp(v-dt*100/(hours*H));
  p.food=drop(p.food,9);
  p.fun=p.place?clamp(p.fun+dt*100/(20*60)):drop(p.fun,8);
  p.energy=clamp(p.energy+(p.asleep?dt*100/(6*H):-dt*100/((p.place?5:14)*H)));
  // Too much food or too little sleep makes the pet ill.
  p.stuffed=Math.max(0,p.stuffed-dt/(2*H));
  p.awakeTired=p.asleep?0:p.energy<=0?p.awakeTired+dt:p.awakeTired;
  if(p.awakeTired>=4*H)fallIll('noSleep');
  p.sinceOut=p.place?0:p.sinceOut+dt;
  if(p.place){p.placeFor+=dt;if(p.placeFor>1800||p.energy<8){p.place='';p.friend=false;flash('backHome',4)}}
  if(!p.asleep&&!p.place){p.poopIn-=dt;p.dirt=clamp(p.dirt+dt*100/(10*H))}
  if(p.poopIn<=0){p.poop=Math.min(4,p.poop+1);p.poopIn=(3+Math.random()*2)*H}
  const bad=p.asleep?0:(p.food<=0)+(p.fun<=0)*.5+(p.poop>=3)*.7+(p.dirt>=100)*.5+(p.sick?1.3:0);
  p.health=clamp(p.health+(bad?-dt*100/(48*H)*bad:dt*100/(36*H)));
  p.care+=((p.food+p.fun+p.health)/3-p.care)*Math.min(1,dt/(24*H));
  if(p.health<=0){p.stage='gone';p.asleep=false;game=null;return}
  const next=p.age>=3*24*H?'adult':p.age>=H?'child':'baby';
  if(next!==p.stage){p.stage=next;if(next==='adult')p.crown=p.care>65;play('grow',2);flash('grew',4)}
}
function fallIll(why){if(pet.sick)return;pet.sick=true;pet.health=Math.min(pet.health,60);flash(why,6)}
function hatch(){pet.stage='baby';play('hatch',1.8);beep(520,780,1040)}
function advance(){
  const now=Date.now();
  let s=Math.min(14*24*H,Math.max(0,(now-pet.at)/1000)*speed);
  pet.at=now;
  while(s>0){const d=Math.min(60,s);step(d);s-=d}
}

let msg=null, msgUntil=0, game=null, anim=null;
const flash=(k,s=2.5)=>{msg=k;msgUntil=performance.now()+s*1000};
const play=(kind,s=1.6)=>{anim={kind,start:performance.now(),until:performance.now()+s*1000}};
const later=(k,s)=>{const a=anim;setTimeout(()=>{if(anim===a){flash(k);render()}},s*1000)};
const busy=()=>!!anim&&['heal','clean','eat','hatch','leave','arrive','meet','chase','swim','float'].includes(anim.kind);
const need=()=>pet.sick||pet.health<45?'sick':pet.food<25?'hungry':pet.poop>1||pet.dirt>60?'dirty':pet.energy<20?'tired':pet.fun<25?'bored':pet.sinceOut>5*H&&!pet.place?'outing':'idle';

// No button is ever dead. During an animation the press waits for it to end
// (a second press of the same button is dropped); otherwise the pet does it or says why not.
let queued=null;
function press(k){
  if(!k)return;
  if(busy()){if(k!==anim.by)queued=k;return}
  advance();
  if(!buttons().some(([b])=>b===k))return;
  const no=['feed','play','out'].includes(k)&&pet.asleep?'shh':!['play','out'].includes(k)?'':pet.sick?'tooSick':pet.energy<(k==='play'?5:10)?'tooTired':'';
  if(no){flash(no);play('no',.9);beep(220,180)}
  else{const before=anim;act[k]();if(anim&&anim!==before)anim.by=k}
  save();render();
}
const act={
  warm(){pet.warmth+=8;play('shake',.5);flash('warmer');beep(300);if(pet.warmth>=100)hatch()},
  feed(){const over=pet.food>85;pet.food=clamp(pet.food+25);pet.poopIn-=.4*H;pet.dirt=clamp(pet.dirt+3);play('eat',2.6);
    if(!over){flash('ate');beep(440,440,560);return}
    pet.stuffed++;flash('stuffed');beep(220,180);if(pet.stuffed>=3)fallIll('tooMuch')},
  play(){startGame()},jump(){jump()},
  clean(){play('clean',2.4);anim.poop=pet.poop;anim.dirt=pet.dirt;pet.poop=0;pet.dirt=0;flash('sweeping',1.8);later('cleaned',1.8);beep(300,360,300,360)},
  out(){menu=true;msg=null;beep(500)},stay(){menu=false},
  park(){travel('park')},beach(){travel('beach')},moon(){travel('moon')},home(){travel('')},
  chase(){enjoy('chase')},swim(){enjoy('swim')},float(){enjoy('float')},
  sleep(){pet.asleep=true;msg=null;beep(400,300)},
  wake(){pet.asleep=false;if(pet.energy<30)pet.awakeTired+=2*H;msg=null;play('wake',1.2);beep(300,400)},
  chick(){choose('chick')},cat(){choose('cat')},rabbit(){choose('rabbit')},
  heal(){
    // Medicine without a reason makes a healthy pet ill.
    const ill=pet.sick||pet.health<70;
    if(ill){pet.sick=false;pet.stuffed=0;pet.awakeTired=0;pet.health=clamp(pet.health+35)}else fallIll('wrongMed');
    play('heal',3.8);anim.bad=!ill;flash('shot',2.2);later(ill?'healed':'wrongMed',2.2);setTimeout(()=>beep(900,200),1000);setTimeout(()=>beep(...(ill?[350,500,700]:[300,220,150])),2400)},
  fresh(){pet=newPet();msg=null;beep(300,450)}
};
// Outings: walk off one side, arrive in the new place from the other.
const PLACES={park:'chase',beach:'swim',moon:'float'};
let menu=false;
function travel(to){
  menu=false;msg=null;play('leave',1.3);beep(400,500,600);
  anim.then=()=>{pet.place=to;pet.placeFor=0;play('arrive',1.3);
    pet.friend=!!to&&Math.random()<.5; // Michael the chick is there half the time
    if(!to)flash('backHome');
    if(pet.friend)anim.then=()=>{pet.fun=clamp(pet.fun+10);play('meet',2.8);flash('met',5);beep(700,900,700,900,1100)};
    save()};
}
function enjoy(kind){pet.fun=clamp(pet.fun+(pet.friend?18:12));pet.energy=clamp(pet.energy-2);play(kind,4);flash('yay',4);beep(600,750,900,750)}
function choose(kind){pet.kind=kind;pet.stage='egg';pet.at=Date.now();msg=null;beep(400,600)}
// Jumping game, drawn on a finer 96x66 grid.
const RUN={x:18,floor:58,v:117,g:313};
function startGame(){
  game={y:0,vy:0,speed:42,score:0,rocks:[],gap:30,ground:0,over:false};
  flash('run',9999);beep(500,620);
}
function jump(){
  if(!game)return;
  if(game.over){ // press again to replay
    if(Date.now()-game.ended<500)return;
    if(pet.energy<5||pet.sick){game=null;flash(pet.sick?'tooSick':'tooTired');render();return}
    startGame();render();return;
  }
  if(game.y>0)return;
  game.vy=RUN.v;game.y=.01;beep(520);
}
function runGame(dt){
  const g=game;
  if(!g||g.over)return;
  if(g.y>0){g.y+=g.vy*dt;g.vy-=RUN.g*dt;if(g.y<=0){g.y=0;g.vy=0}}
  const move=g.speed*dt;g.ground+=move;g.gap-=move;
  if(g.gap<=0){
    g.rocks.push({x:98,...[{w:5,h:6},{w:4,h:9},{w:8,h:5}][Math.floor(Math.random()*3)]});
    g.gap=g.speed*(1.05+Math.random()*.8);
  }
  const reach=pet.stage==='baby'?4:6;
  for(const o of g.rocks){
    o.x-=move;
    if(!o.passed&&o.x+o.w<RUN.x-reach){o.passed=true;g.score++;g.speed=Math.min(85,g.speed+1.6);beep(740)}
    if(o.x<RUN.x+reach&&o.x+o.w>RUN.x-reach&&g.y<o.h-1){endGame();return}
  }
  g.rocks=g.rocks.filter(o=>o.x>-10);
}
function endGame(){
  const g=game;g.over=true;g.ended=Date.now();
  pet.last=g.score;pet.best=Math.max(pet.best,g.score);
  pet.fun=clamp(pet.fun+Math.min(45,12+g.score*4));pet.energy=clamp(pet.energy-4);
  flash('over',4);beep(300,220,160);save();render();
  setTimeout(()=>{if(game===g){game=null;if(g.score>2)play('happy');render()}},1600);
}

let audio;
function beep(...notes){
  if(!prefs.sound)return;
  try{
    audio??=new AudioContext();audio.resume();
    notes.forEach((f,i)=>{const o=audio.createOscillator(),g=audio.createGain(),t=audio.currentTime+i*.1;
      o.type='square';o.frequency.value=f;g.gain.value=.04;o.connect(g).connect(audio.destination);o.start(t);o.stop(t+.08)});
  }catch{}
}

// Interface
const KINDS=['chick','cat','rabbit'];
let shown='';
function buttons(){
  const p=pet;
  if(p.stage==='gone')return[['fresh']];
  if(p.stage==='choose')return KINDS.map(k=>[k]);
  if(p.stage==='egg')return[['warm']];
  if(game)return[['jump']];
  if(p.place)return[PLACES[p.place],'feed','home'].map(k=>[k]);
  if(menu)return['park','beach','moon','stay'].map(k=>[k]);
  return[['feed'],['play'],['clean'],[p.asleep?'wake':'sleep'],['heal'],['out']];
}
function render(){
  const t=T[prefs.lang],p=pet;
  const spec=JSON.stringify([buttons(),prefs.lang]);
  if(spec!==shown){
    shown=spec;
    const focused=document.activeElement?.dataset?.act,box=$('actions');
    box.replaceChildren(...buttons().map(([k])=>{const b=document.createElement('button');b.type='button';b.dataset.act=k;b.textContent=t[k];return b}));
    if(focused)(box.querySelector(`[data-act="${focused}"]`)||box.querySelector('button'))?.focus();
  }
  document.documentElement.lang=prefs.lang;document.documentElement.dir=prefs.lang==='he'?'rtl':'ltr';
  document.title=t.title;
  $('title').textContent=p.name||t.title;$('lang').textContent=t.lang;$('lang').lang=prefs.lang==='he'?'en':'he';
  $('sound').textContent=prefs.sound?t.soundOn:t.soundOff;$('note').textContent=t.note;$('install').textContent=t.install;
  const perm=window.Notification?.permission;$('alerts').hidden=perm!=='default';$('alerts').textContent=t.alerts;if(perm==='denied')$('note').textContent+=' '+t.alertsNo+'.';
  $('nameLabel').textContent=t.nameQ;$('nameOk').textContent=t.ok;
  if(performance.now()>msgUntil)msg=null;
  const key=p.stage==='gone'?'gone':msg||(p.stage==='choose'?'choose':p.stage==='egg'?'egg':p.asleep?(p.energy>=100?'rested':'asleep'):menu?'where':p.place&&need()==='idle'?(p.friend?'together':'at_'+p.place):need());
  const line=typeof t[key]==='function'?t[key](p.last,p.best):t[key];
  if($('say').textContent!==line)$('say').textContent=line;
  $('lcd').setAttribute('aria-label',`${p.name||t.title}: ${line}`);
  const alive=['baby','child','adult'].includes(p.stage);
  $('meters').hidden=!alive;$('meters').style.display=alive?'':'none';
  if($('meters').dataset.lang!==prefs.lang){
    $('meters').dataset.lang=prefs.lang;
    $('meters').replaceChildren(...['food','fun','energy','health'].map(k=>{
      const d=document.createElement('div'),dt=document.createElement('dt'),dd=document.createElement('dd'),m=document.createElement('div');
      dt.textContent=t[k];m.className='bar';m.setAttribute('role','meter');m.setAttribute('aria-valuemin',0);m.setAttribute('aria-valuemax',100);m.append(document.createElement('i'));m.dataset.k=k;m.setAttribute('aria-label',t[k]);dd.append(m);d.append(dt,dd);return d}));
  }
  $('meters').querySelectorAll('.bar').forEach(m=>{const v=Math.round(p[m.dataset.k]);m.setAttribute('aria-valuenow',v);m.firstChild.style.width=v+'%';m.classList.toggle('low',v<25)});
  $('age').textContent=alive?t.age(Math.floor(p.age/86400),Math.floor(p.age%86400/3600)):'';
  if(alive&&!p.name&&!anim&&!$('naming').open){$('naming').showModal();$('name').focus()}
}

// Pixel screen
const c=$('lcd').getContext('2d'),INK='#26301c',BG='#c3cfa1',MID='#8f9f70';
const still=matchMedia('(prefers-reduced-motion: reduce)');
const px=(x,y,w=1,h=1,col=INK)=>{c.fillStyle=col;c.fillRect(Math.round(x),Math.round(y),w,h)};
function oval(cx,cy,rx,ry,col){for(let y=-ry;y<=ry;y++){const w=Math.round(rx*Math.sqrt(Math.max(0,1-(y/(ry+.5))**2)));px(cx-w,cy+y,w*2+1,1,col)}}
function sprite(rows,x,y,col=INK){rows.forEach((r,j)=>[...r].forEach((ch,i)=>ch==='#'&&px(x+i,y+j,1,1,col)))}
const POOP=['...#...','..##...','..####.','.##.##.','#######'],Z=['####','..#.','.#..','####'],HEART=['.#.#.','#####','#####','.###.','..#..'],FOOD={chick:['..#...','.###..','..#.#.','#..###','##..#.'],cat:['.###..#','#.####.','######.','.###..#'],rabbit:['..#.#','...#.','.###.','.##..','##...']};
function body(cx,floor,now,p=pet){
  const size={baby:[7,6],child:[9,8],adult:[10,11]}[p.stage];
  const [rx,ry]=size,t=still.matches?0:now;
  const since=anim?(now-anim.start)/1000:0;
  const hop=p.run?0:anim?.kind==='happy'||(anim?.kind==='heal'&&!anim.bad&&since>2.5)||anim?.kind==='wake'||['leave','arrive','meet','chase'].includes(anim?.kind)?Math.abs(Math.sin(t/110))*5:p.asleep?Math.floor(t/1400)%2:Math.floor(t/500)%2;
  const cy=Math.round(floor-ry-2-hop);
  const glance=Math.floor(t/900)%11,side=p.run||p.asleep||anim?0:glance===4?1:glance===8?-1:0;
  if(p.kind==='rabbit')for(const s of[-1,1]){const h=p.stage==='baby'?3:5;oval(cx+s*(rx-4),cy-ry-h+3,2,h,INK);oval(cx+s*(rx-4),cy-ry-h+3,1,h-1,BG)}
  if(p.kind==='cat')for(const s of[-1,1])for(let i=0;i<5;i++)px(s<0?cx-rx+1:cx+rx-1-i,cy-ry-3+i,i+1,1);
  if(p.cap){px(cx-3,cy-ry-3,7,1);px(cx-4,cy-ry-2,9,3);px(cx-9,cy-ry,5,1)}
  else if(p.kind==='chick'){px(cx,cy-ry-3,1,3);px(cx-2,cy-ry-2,1,2);px(cx+2,cy-ry-2,1,2)}
  const leg=floor-cy-ry,stride=p.run?(p.air?2:Math.floor(now/90)%2+1):0;
  px(cx-5,cy+ry,3,leg-(stride===1?2:0));px(cx+3,cy+ry,3,leg-(stride===2?2:0));
  oval(cx,cy,rx,ry,INK);oval(cx,cy,rx-1,ry-1,BG);
  if(p.kind==='chick')for(const s of[-1,1])px(s<0?cx-rx-2:cx+rx,cy+1,3,3);
  if(p.kind==='cat')for(const s of[-1,1])for(const y of[2,4])px(s<0?cx-rx-1:cx+rx-1,cy+y,3,1);
  if(p.crown)sprite(['#.#.#','#####'],cx-2,cy-ry-(p.kind==='chick'?5:2));
  const ex=side*3,ey=cy-2,blink=!still.matches&&Math.floor(now/160)%22===0;
  for(const s of[-1,1]){
    const x=cx+s*4+ex-(s<0?1:0);
    if(p.asleep||blink)px(x,ey+1,2,1); else if((p.sick||p.health<45)){px(x,ey);px(x+1,ey+1);px(x,ey+2)} else px(x,ey,2,3);
  }
  const mood=p.run||p.happy||(anim?.kind==='heal'&&!anim.bad&&since>2.5)?'idle':p.sick?'sick':need(),my=cy+3;
  if(p.kind==='chick'){const open=anim?.kind==='eat'&&Math.floor(now/200)%2;px(cx+ex-2,my-1,5,1);px(cx+ex-1,my+(open?1:0),3,1);if(!open)px(cx+ex,my+1)}
  else if(anim?.kind==='eat'&&Math.floor(now/200)%2)px(cx+ex-1,my-1,3,3);
  else if(p.asleep)px(cx,my,1,1);
  else if(mood==='idle'||anim?.kind==='happy'){px(cx+ex-2,my);px(cx+ex-1,my+1,3,1);px(cx+ex+2,my)}
  else{px(cx+ex-1,my,3,1);px(cx+ex-2,my+1);px(cx+ex+2,my+1)}
}
const NUM=['### #.# #.# #.# ###','.#. ##. .#. .#. ###','### ..# ### #.. ###','### ..# ### ..# ###','#.# #.# ### ..# ..#','### #.. ### ..# ###','### #.. ### #.# ###','### ..# ..# .#. .#.','### #.# ### #.# ###','### #.# ### ..# ###'].map(n=>n.split(' '));
const number=(n,x,y)=>[...String(n)].forEach((d,i)=>sprite(NUM[d],x+i*4,y));
const ease=n=>{n=Math.max(0,Math.min(1,n));return n*n*(3-2*n)};
const spark=(x,y,big)=>{px(x,y);if(big){px(x-1,y);px(x+1,y);px(x,y-1);px(x,y+1)}};

function drawGame(now){
  const g=game,f=RUN.floor;
  px(0,0,96,66,BG);
  const cloud=x=>{px(x+2,12,8,1,MID);px(x,13,13,2,MID)};
  cloud(96-(g.ground*.2)%115);cloud(96-(g.ground*.2+60)%115);
  px(0,f,96,1);for(let i=0;i<9;i++)px(96-(g.ground+i*12)%108,f+3+i%2*2,3,1,MID);
  for(const o of g.rocks){
    if(o.h===9){px(o.x+1,f-9,2,9);px(o.x-1,f-6,2,1);px(o.x-1,f-8,1,2);px(o.x+3,f-5,2,1);px(o.x+4,f-7,1,2)}
    else{px(o.x+1,f-o.h,o.w-2,o.h);px(o.x,f-o.h+2,o.w,o.h-2);px(o.x+2,f-o.h+1,1,1,BG)}
  }
  body(RUN.x,f-Math.round(g.y),now,{...pet,run:true,air:g.y>0||g.over,sick:g.over,stage:pet.stage==='baby'?'baby':'child'});
  if(g.over){spark(RUN.x+12,f-22,true);spark(RUN.x+16,f-17);spark(RUN.x-11,f-21,true)}
  number(g.score,4,4);
}

function drawSyringe(tip,y,press){
  px(tip,y,6,1);                                   // needle
  px(tip+6,y-1,1,3);
  px(tip+7,y-3,13,7);px(tip+8,y-2,11,5,BG);        // barrel
  const fill=Math.round(9*(1-press));
  px(tip+8,y-2,fill,5,MID);px(tip+8+fill,y-2,2,5); // medicine and stopper
  const back=tip+20+Math.round(8*(1-press));
  px(tip+10+fill,y,back-tip-10-fill,1);px(back,y-2,1,5);
}
function drawBroom(x,floor){
  for(let i=0;i<18;i++)px(x-6+i/3,floor-24+i,2,1);
  px(x-2,floor-6,7,2);for(let i=0;i<4;i++)px(x-3+i*2,floor-4,1,4);px(x-2,floor-4,7,2);
}

// Dust, crumbs, stains and finally a cobweb, one more for every 11 points of dirt.
const DUST=['.#.#.','#.#.#','.###.','#.#.#'],STAIN=['.##..','####.','.####','..#..'],CRUMBS=['#..#.','..#..'],WEB=['#######','#.#..#.','##..#..','#..#...','#.#....','##.....','#......'];
const DIRT=[[22,36,CRUMBS],[12,34,DUST,MID],[41,36,CRUMBS],[52,14,STAIN,MID],[34,34,DUST,MID],[9,19,STAIN,MID],[58,34,DUST,MID],[27,8,STAIN,MID],[0,0,WEB]];
function drawDirt(level,from=-9){DIRT.slice(0,Math.floor(level/11)).forEach(([x,y,rows,col])=>{if(x>=from)sprite(rows,x,y,col)})}
function drawPlace(place,m){
  const f=38;
  if(place==='moon'){
    px(0,0,64,44,INK);
    [[5,6],[14,15],[24,4],[38,9],[59,20],[8,26],[47,3],[60,5]].forEach(([x,y],i)=>px(x,y,1,1,Math.floor(m/500+i)%5?BG:MID));
    oval(50,11,5,5,BG);px(47,9,4,2,MID);px(50,12,4,2,MID);
    px(0,f-1,64,8,BG);[[4,41,6],[24,42,8],[48,41,9]].forEach(([x,y,w])=>px(x,y,w,1,MID));
    return;
  }
  oval(8,8,4,4,INK);oval(8,8,3,3,BG);
  const on=Math.floor(m/600)%2;[[8,1+on],[15-on,8],[13,13],[3,13]].forEach(([x,y])=>px(x,y));
  if(place==='park'){
    px(53,24,3,14);oval(54,17,8,8,INK);oval(54,17,7,7,MID);px(50,14,2,1);px(56,18,2,1);px(53,21,1,1);
    for(let i=0;i<8;i++){px(2+i*8,f-2,1,2);px(4+i*8,f-1)}
    for(const x of[5,19,42]){px(x,f-3,1,3);px(x+1,f-2);sprite(['##.##','#...#','.#.#.','##.##'],x-2,f-7)}
  }else{
    px(52,17,1,21);for(let i=0;i<5;i++)px(52-i*2-1,14+i,i*4+3,1,i%2?MID:INK);
    px(0,30,64,1,MID);
    for(let x=-8;x<64;x+=8)px(x+Math.floor(m/250)%8,33,4,1,MID);
  }
}
function drawFun(kind,s,m,x,floor){
  if(kind==='chase'){const bx=x+15,by=17+Math.sin(m/150)*4,w=Math.floor(m/90)%2+1;px(bx,by,1,4);px(bx-w,by,w,2);px(bx+1,by,w,2);px(bx-1,by+2);px(bx+1,by+2)}
  if(kind==='swim'){
    px(0,30,64,14,MID);for(let i=0;i<10;i++)px((i*8+Math.floor(m/120))%72-8,30+i%2,5,1);
    for(let i=0;i<6;i++){const q=(s*1.6+i/6)%1;px(x+(i%2?1:-1)*(10+q*8),30-Math.sin(q*Math.PI)*8)}
  }
}

let lastDraw=0;
function draw(now){
  const dt=Math.min(.04,Math.max(0,(now-lastDraw)/1000));lastDraw=now;
  if(anim&&now>anim.until){const a=anim;anim=null;a.then?.();render();if(queued&&!busy()){const k=queued;queued=null;press(k)}}
  runGame(dt);
  const lcd=$('lcd'),wide=game?96:64;
  if(lcd.width!==wide){lcd.width=wide;lcd.height=game?66:44}
  if(game){drawGame(now);requestAnimationFrame(draw);return}
  const p=pet,floor=38,m=still.matches?0:now,kind=anim?.kind,s=anim?(now-anim.start)/1000:0;
  px(0,0,64,44,BG);
  if(p.asleep){oval(10,9,4,4,INK);oval(12,8,4,4,BG);[[24,5],[33,10],[20,14],[57,24]].forEach(([x,y],i)=>spark(x,y,Math.floor(m/700)%4===i))}
  px(0,floor,64,1,MID);for(let x=3;x<64;x+=9)px(x,floor+3,3,1,MID);
  if(p.stage==='choose'){
    const order=prefs.lang==='he'?[...KINDS].reverse():KINDS;
    order.forEach((k,i)=>body(11+i*21,floor,now+i*170,{...p,kind:k,stage:'baby'}));
  }else if(p.stage==='egg'){
    const w=kind==='shake'?Math.round(Math.sin(m/40)*2):Math.floor(m/1500)%3===0?Math.round(Math.sin(m/90)):0;
    oval(32+w,26,9,11,INK);oval(32+w,26,8,10,BG);
    px(28+w,20,3,2,MID);px(34+w,25,4,3,MID);px(27+w,29,3,2,MID);
    if(p.warmth>50)sprite(['#...#...#','.#.#.#.#.','..#...#..'],28+w,23);
    if(kind==='shake')for(const x of[17,46])for(let i=0;i<5;i++)px(x+(Math.floor(m/120)+i)%2,14+i*3,1,2,MID);
  }else if(p.stage==='gone'){
    px(44,22,2,16);px(36,20,18,7);px(37,21,16,5,BG);px(39,23,10,1);px(48,22,1,3);
    for(let i=0;i<4;i++)px(6+i*8,34+i%2*2,2,1);
  }else{
    if(p.place)drawPlace(p.place,m);
    else if(kind==='clean'&&s<1.7)drawDirt(anim.dirt,-4+76*ease(s/1.7));
    else drawDirt(p.dirt);
    const ill=kind==='heal'?(anim.bad?s>1:s<2.2):p.sick;
    let x=game||p.asleep||anim?32:32+Math.round(Math.sin(m/2600)*9);
    if(kind==='heal'){x=22;if(s>1&&s<1.5)x+=Math.floor(m/45)%2?1:-1}
    else if(ill&&!p.asleep&&Math.floor(m/1000)%3===0)x+=Math.floor(m/80)%2;
    if(kind==='no'&&!p.asleep)x+=Math.round(Math.sin(s*22)*3);
    let ground=floor;
    if(kind==='leave')x=32+Math.round(48*ease(s/1.3));
    if(kind==='arrive')x=-16+Math.round(48*ease(s/1.3));
    if(kind==='chase')x=22+Math.round(Math.sin(s*Math.PI/2)*8);
    if(kind==='swim'){x=32+Math.round(Math.sin(s*Math.PI/2)*14);ground=floor-(p.stage==='baby'?7:3)+Math.round(Math.sin(m/250))}
    if(kind==='float'){x=32+Math.round(Math.sin(s*1.6)*10);ground=floor-Math.round(Math.abs(Math.sin(s*Math.PI/2))*9)}
    const pal=p.friend&&kind!=='arrive';
    if(pal){
      if(!kind)x=20+Math.round(Math.sin(m/1300)*2);
      if(kind==='meet')x=20;
      if(kind==='eat')x=30;
      if(kind==='chase')x=18+Math.round(Math.sin(s*Math.PI/2)*5);
      if(kind==='swim')x=18+Math.round(Math.sin(s*Math.PI/2)*5);
      if(kind==='float')x=19+Math.round(Math.sin(s*1.6)*3);
      let mx=47,my=floor;
      if(kind==='meet')mx=74-Math.round(27*ease(s/1.2));
      if(kind==='eat')mx=54;
      if(kind==='chase')mx=50+Math.round(Math.sin(s*Math.PI/2)*5);
      if(kind==='swim'){mx=48-Math.round(Math.sin(s*Math.PI/2)*5);my=floor-7+Math.round(Math.sin(m/250+2))}
      if(kind==='float')my=floor-Math.round(Math.abs(Math.sin(s*Math.PI/2+1))*12);
      if(p.place==='moon'){oval(mx,my-9,11,10,MID);oval(mx,my-9,10,9,BG)}
      body(mx,my,now+230,{kind:'chick',stage:'baby',health:100,cap:true,happy:true});
      if(kind==='meet'&&s>1.2)for(let i=0;i<2;i++)sprite(HEART,31+i*3,16-((s*.6+i*.5)%1)*14,p.place==='moon'?BG:INK);
    }
    if(p.place==='moon'){const b={baby:9,child:12,adult:15}[p.stage];oval(x,ground-b+1,b+1,b,MID);oval(x,ground-b+1,b,b-1,BG)}
    if(kind!=='grow'||Math.floor(s*8)%2||s>1.4)body(x,ground,now,{...p,sick:ill});
    drawFun(kind,s,m,x,floor);
    if(!p.place)for(let i=0;i<p.poop;i++)sprite(POOP,[2,55,10,47][i],floor-5);
    if(p.asleep){const k=Math.floor(m/600)%3;for(let i=0;i<=k;i++)sprite(Z,46+i*6,13-i*5)}
    if(kind==='eat'){
      const drop=Math.min(1,s/.5),bites=Math.max(0,Math.floor((s-.6)/.4)),food=FOOD[p.kind];
      sprite(food.slice(bites),13,2+drop*drop*23+bites);
      if(s>.6&&bites<food.length)for(let i=0;i<4;i++){const f=(s*2.5+i*.25)%1;px(17+(i-1.5)*6*f,27-6*f+14*f*f)}
    }
    if(kind==='heal'){
      const size={baby:7,child:9,adult:10}[p.stage],hit=22+size-1;
      if(s<2.4)drawSyringe(Math.round(s<2?66-(66-hit)*ease(s/1):hit+(66-hit)*ease((s-2)/.4)),floor-9,ease((s-1.1)/.8));
      else if(!anim.bad)for(let i=0;i<4;i++){const f=(s-2.4)*.8+i*.12;if(f<1.2)sprite(['.#.','###','.#.'],[4,38,46,54][i],30-f*26)}
    }
    if(kind==='happy'||kind==='wake'){
      if(kind==='happy')for(let i=0;i<3;i++)sprite(HEART,[8,50,43][i],22-((s*.7+i*.33)%1)*20);
      else for(const q of[-1,1])for(let i=0;i<3;i++)px(32+q*(16+i*2),16-i*2,2,1);
    }
    if(kind==='clean'){
      const bx=-4+76*ease(s/1.7);
      for(let i=0;i<(anim.poop||0);i++){const at=[2,55,10,47][i];sprite(POOP,Math.max(at,bx+4+i*2),floor-5-(bx+4>at?Math.floor(m/70+i)%2:0))}
      if(s<1.7){drawBroom(Math.round(bx),floor);for(let i=0;i<3;i++)px(bx-6-i*4,floor-2-(Math.floor(m/90)+i)%3,1,1,MID)}
      else[[8,30],[16,14],[50,12],[56,30],[44,34]].forEach(([a,b],i)=>spark(a,b,(Math.floor(m/130)+i)%2));
    }
    if(kind==='hatch'){
      const f=Math.min(1,s/1.1);
      for(const q of[-1,1]){const ex=32+q*(6+f*22),ey=30-Math.sin(f*Math.PI)*18+f*6;sprite(q<0?['.####','#....','#....','#.#.#','.#.#.']:['####.','....#','....#','#.#.#','.#.#.'],ex-2,ey-2)}
    }
    if(kind==='grow')for(let i=0;i<8;i++){const a=i*Math.PI/4+s,d=12+s*8;spark(32+Math.cos(a)*d,22+Math.sin(a)*d*.7,i%2)}
    if(ill&&kind!=='heal')sprite(['.#.','###','.#.'],56,4);
  }
  if(p.asleep){c.fillStyle='rgba(38,48,28,.28)';c.fillRect(0,0,64,44)}
  requestAnimationFrame(draw);
}

$('actions').addEventListener('click',e=>press(e.target.closest('button')?.dataset.act));
// Jump on press, not release: the button, the screen, or Space / Arrow up.
$('actions').addEventListener('pointerdown',e=>{if(e.target.closest('[data-act="jump"]'))jump()});
$('lcd').addEventListener('pointerdown',()=>jump());
addEventListener('keydown',e=>{if(game&&(e.code==='Space'||e.code==='ArrowUp')){e.preventDefault();if(!e.repeat)jump()}});
$('lang').onclick=()=>{prefs.lang=prefs.lang==='he'?'en':'he';save();render()};
$('sound').onclick=()=>{prefs.sound=!prefs.sound;beep(600,800);save();render()};
$('naming').addEventListener('cancel',e=>e.preventDefault());
$('naming').querySelector('form').addEventListener('submit',e=>{
  const n=$('name').value.trim();if(!n){e.preventDefault();return}
  pet.name=n;$('name').value='';play('happy');save();render();
});
// Another tab changed the pet: use its copy. Only the visible tab saves.
addEventListener('storage',e=>{if(e.key===KEY){load();render()}});
let installer=null;
addEventListener('beforeinstallprompt',e=>{e.preventDefault();installer=e;$('install').hidden=false});
addEventListener('appinstalled',()=>{installer=null;$('install').hidden=true});
$('install').onclick=async()=>{if(!installer)return;const i=installer;installer=null;$('install').hidden=true;await i.prompt()};
if('serviceWorker' in navigator)navigator.serviceWorker.register('sw.js').catch(()=>{});
// Say what the pet wants when the need begins, then every 3 minutes. Never while
// it sleeps. This works while the page is
// open, also in the background; a closed page needs a push server.
const alive=()=>['baby','child','adult'].includes(pet.stage);
const REMIND=3*60*1000;
let lastNeed='idle',lastCall=0;
function announce(){
  const n=alive()&&!pet.asleep&&!game&&!busy()?need():'idle';
  if(n==='idle'){if(!game&&!busy())lastNeed=n;return}
  if(n===lastNeed&&Date.now()-lastCall<REMIND)return;
  lastNeed=n;lastCall=Date.now();
  if(!document.hidden){beep(880,0,880);navigator.vibrate?.([120,80,120]);return}
  if(window.Notification?.permission==='granted')navigator.serviceWorker?.ready.then(r=>r.showNotification(pet.name||T[prefs.lang].title,{body:T[prefs.lang][n],icon:'icon-192.png',tag:'need',renotify:true,vibrate:[120,80,120],lang:prefs.lang,dir:prefs.lang==='he'?'rtl':'ltr'})).catch(()=>{});
}
$('alerts').onclick=async()=>{await Notification.requestPermission();render()};
// A hidden page keeps time but does not save, so it never overwrites the open one.
const tick=()=>{advance();announce();if(document.hidden)return;save();render()};
document.addEventListener('visibilitychange',()=>{if(!document.hidden){load();tick()}});
load();advance();save();render();setInterval(tick,1000);requestAnimationFrame(draw);
