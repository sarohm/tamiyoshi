'use strict';
const count=(n,word)=>`${n} ${word}${n===1?'':'s'}`;
const T = {
  he: {title:'טמיושי',lang:'English',soundOn:'צליל פועל',voice_cute:'קול חמוד',voice_plain:'קול רגיל',voice_deep:'קול עבה',voice_squirrel:'קול סנאי',voice_robot:'קול רובוט',voice_animal:'קול של חיה',voice_text:'רק בכתב',voice_more:n=>`קול ${n}`,sample:'היי! ככה אני נשמע.',soundOff:'צליל כבוי',feed:'להאכיל',play:'לשחק',clean:'לנקות',sleep:'לישון',wake:'להעיר',heal:'תרופה',warm:'לחמם',jump:'לקפוץ!',park:'לפארק',beach:'לים',moon:'לירח',stay:'חזרה',home:'הביתה',out:'לצאת',ambulance:'ניגו ניגו! האמבולנס בדרך!',leg:'נשברה לי הרגל!',scrape:'השתפשפה לי הברך!',bump:'יש לי מכה בראש!',bite:'הכריש נשך אותי!',cut:'יש לי שריטה!',air:'קשה לי לנשום!',cast:'גבס',wash:'חיטוי',ice:'קרח',stitch:'תפרים',plaster:'פלסטר',oxygen:'חמצן',sharkAhead:'כריש מולך!',notThat:()=>({hungry:'ביקשתי אוכל! לא את זה!',bored:'ביקשתי לשחק! לא את זה!',outing:'ביקשתי לצאת! לא את זה!',tired:'ביקשתי לישון! לא את זה!',dirty:'ביקשתי שתנקה! לא את זה!',messy:'ביקשתי שתסדר! לא את זה!',needToilet:'אמרתי שירותים!',sick:'ביקשתי תרופה! לא את זה!',sad:'ביקשתי לשחק! לא את זה!'})[need()]||'לא את זה ביקשתי!',says:()=>voice(...said,'he'),pick:n=>n<PICKS?`איזה אופי יהיה לו? בחרו 5 תכונות (${n} מתוך 5)`:'זה האופי שלו!',surprise:'תפתיע אותי',more:n=>n===1?'עוד תכונה אחת':`עוד ${n} תכונות`,traitsOk:'יאללה',finally1:'סוף סוף!',finally2:'סוף סוף! כמה אפשר לחכות?!',poke0:'היי! זה מדגדג.',poke1:'די לגעת בי!',poke2:'תפסיק כבר!!',wrongCure:'לא, זה לא יעזור לי.',cured:'אהה, זה עזר!',treated:'הרבה יותר טוב. תודה, דוקטור!',tidy:'לסדר',lego:'לגו',hop:'לקפוץ',what:'במה משחקים?',turn:'לסובב',drop:'להפיל',run_bricks:'לבנות שורות מלאות!',built:()=>`יצא לי ${builtName('he')}!`,noRoom:'אין מקום לעוד לגו. קודם לסדר.',goodnight:'לילה טוב...',tidying:'מסדרים...',tidied:'הכול מסודר.',tidyAlready:'אין מה לסדר.',messy:'אפשר לסדר את הלגו?',where:'לאן יוצאים?',skate:'לסקייטפארק',garden:'לגינת דה מודינה',laser:'ללייזר טאג',at_laser:'אף אחד לא יתפוס אותי פה!',run_laser:'לירות ברובוטים ולהתחמק מהקרניים!',fire:'לירות!',at_garden:'כיף בגינת דה מודינה!',run_garden:'לא לתת לכדור ליפול!',trick:'טריק!',at_skate:'איזה סקייטפארק!',run_skate:'לקפוץ, לעלות על רמפות ולעשות טריקים באוויר!',toilet:'שירותים',needToilet:'אני צריך שירותים!',sitting:'רגע... אני באמצע.',relief:'אחחח, הרבה יותר טוב.',noNeed:'אני לא צריך עכשיו.',accident:'אופס... לא הספקתי.',left:'שמאלה',right:'ימינה',up:'למעלה',down:'למטה',at_park:'איזה כיף בפארק!',at_beach:'המים נעימים!',at_moon:'אני על הירח!',met:()=>`פגשתי את ${friendName('he')}!`,wrongMed:'לא הייתי חולה! עכשיו אני כן.',shh:'ששש... אני ישן.',tooSick:'כואב לי. קודם תרופה.',tooTired:'אין לי כוח. קודם לישון.',together:()=>`כיף פה עם ${friendName('he')}!`,backHome:'חזרנו הביתה.',outing:'בא לי לצאת לטייל!',rested:'ישנתי מספיק. אפשר להעיר אותי.',fresh:'להתחיל מחדש',chick:'אפרוח',cat:'חתול',rabbit:'ארנב',choose:'איזו חיה תרצה לגדל?',install:'להתקין בטלפון',stuffed:'אוף, אכלתי יותר מדי.',tooMuch:'אכלתי יותר מדי ועכשיו כואבת לי הבטן.',noSleep:'לא ישנתי מספיק ונהייתי חולה.',
    food:'שובע',fun:'שמחה',energy:'אנרגיה',health:'בריאות',nameQ:'בקעה חיה! איך קוראים לה?',ok:'זה השם',
    egg:'יש כאן ביצה. חימום עוזר לה לבקוע.',warmer:'הביצה זזה קצת.',idle:'הכול טוב.',hungry:()=>pet.dish?`בא לי ${dishName(pet.dish,'he')}!`:'בא לי לאכול!',cookWhat:'מה מבשלים?',cookAdd:()=>`מכינים ${dishName(cook?.dish,'he')}. מה להוסיף?`,cooking:'מבשלים...',refused:()=>`${dishName(refused,'he')}? אני אוהב רק ${dishName(pet.dish,'he')}! את זה אני לא אוכל!`,pickDish:'ומה המאכל שהוא הכי אוהב?',dishOk:'זה המאכל',pickOne:'בחרו מאכל',pickVoice:'ואיך הוא מדבר? לחצו כדי לשמוע',voiceOk:'זה הקול',bored:'בא לי לשחק!',tired:'בא לי לישון!',dirty:'אפשר לנקות פה?',sick:'כואב לי. אפשר תרופה?',alerts:'להפעיל התראות',alertsNo:'ההתראות חסומות בהגדרות הדפדפן',asleep:'ששש, ישנים.',
    ate:'טעים!',cleaned:'נקי.',healed:'כבר יותר טוב.',run_rocks:'לקפוץ מעל המכשולים!',run_moon:'לקפוץ מעל המכתשים!',run_park:'לתפוס פרפרים!',run_beach:'להתחמק מהכרישים!',over:(n,b,g)=>({rocks:'מכשולים שעברתי',moon:'מכתשים שעברתי',skate:'נקודות בסקייט',garden:'הקפצות',laser:'רובוטים שתפסתי',bricks:'נקודות בלגו',park:'פרפרים שתפסנו',beach:'כרישים שהתחמקתי מהם'})[g]+`: ${n}. השיא: ${b}`,shot:'איי! רק דקירה קטנה.',sweeping:'מטאטאים...',spent:'נגמרה לי האנרגיה! תן לי לישון עכשיו, או שאני אמות!',dying:'אני מרגיש ממש רע. בבקשה תעזור לי!',sad:'אני ממש עצוב... תשחק איתי?',sadDream:'ששש... אני חולם חלום עצוב.',gone:()=>`${pet.name||'טמיושי'} מת${{sad:' מעצב',spent:' כי נגמרה לו האנרגיה'}[pet.cause]||''}. חיינו יחד ${Math.floor(pet.age/86400)} ימים ו־${Math.floor(pet.age%86400/3600)} שעות.`,grew:'גדלתי!',
    age:(d,h)=>`גיל: ${d} ימים ו־${h} שעות`,note:'החיה נשמרת בדפדפן הזה, והזמן עובר גם כשהדף סגור.'},
  en: {title:'Tamiyoshi',lang:'עברית',soundOn:'Sound on',voice_cute:'Cute voice',voice_plain:'Plain voice',voice_deep:'Deep voice',voice_squirrel:'Squirrel voice',voice_robot:'Robot voice',voice_animal:'Animal voice',voice_text:'Text only',voice_more:n=>`Voice ${n}`,sample:'Hi! This is how I sound.',soundOff:'Sound off',feed:'Feed',play:'Play',clean:'Clean',sleep:'Sleep',wake:'Wake',heal:'Medicine',warm:'Warm it',jump:'Jump!',park:'Park',beach:'Beach',moon:'Moon',stay:'Back',home:'Go home',out:'Go out',ambulance:'Nee-naw! The ambulance is coming!',leg:'I broke my leg!',scrape:'I scraped my knee!',bump:'I bumped my head!',bite:'The shark bit me!',cut:'I have a scratch!',air:'I can’t breathe well!',cast:'Cast',wash:'Disinfect',ice:'Ice',stitch:'Stitches',plaster:'Plaster',oxygen:'Oxygen',sharkAhead:'Shark ahead!',notThat:()=>({hungry:'I asked for food! Not that!',bored:'I asked to play! Not that!',outing:'I asked to go out! Not that!',tired:'I asked to sleep! Not that!',dirty:'I asked you to clean! Not that!',messy:'I asked you to tidy! Not that!',needToilet:'I said toilet!',sick:'I asked for medicine! Not that!',sad:'I asked to play! Not that!'})[need()]||'That’s not what I asked for!',says:()=>voice(...said,'en'),pick:n=>n<PICKS?`What is it like? Pick 5 traits (${n} of 5)`:'That’s its character!',surprise:'Surprise me',more:n=>`${n} more to pick`,traitsOk:'Let’s go',finally1:'Finally!',finally2:'Finally! How long can a pet wait?!',poke0:'Hey! That tickles.',poke1:'Stop touching me!',poke2:'Stop it already!!',wrongCure:'No, that won’t help me.',cured:'Ahh, that helped!',treated:'Much better. Thank you, doctor!',tidy:'Tidy up',lego:'Bricks',hop:'Jumping',what:'What shall we play?',turn:'Turn',drop:'Drop',run_bricks:'Fill whole rows!',built:()=>`I built a ${builtName('en')}!`,noRoom:'No room for more bricks. Tidy up first.',goodnight:'Good night...',tidying:'Tidying up...',tidied:'All tidy.',tidyAlready:'Nothing to tidy.',messy:'Could you tidy up the bricks?',where:'Where shall we go?',skate:'Skate park',garden:'De Modena garden',laser:'Laser tag',at_laser:'Nobody will catch me here!',run_laser:'Zap the robots and dodge the beams!',fire:'Fire!',at_garden:'De Modena garden is fun!',run_garden:'Keep the ball in the air!',trick:'Trick!',at_skate:'What a skate park!',run_skate:'Jump, ride the ramps and do tricks in the air!',toilet:'Toilet',needToilet:'I need the toilet!',sitting:'One moment... I’m busy.',relief:'Ahh, much better.',noNeed:'I don’t need to go.',accident:'Oops... I couldn’t hold it.',left:'Left',right:'Right',up:'Up',down:'Down',at_park:'The park is so much fun!',at_beach:'The water is lovely!',at_moon:'I’m on the moon!',met:()=>`I met ${friendName('en')}!`,wrongMed:'I wasn’t ill! Now I am.',shh:'Shh... I’m asleep.',tooSick:'I feel ill. Medicine first.',tooTired:'I’m worn out. Sleep first.',together:()=>`It’s fun here with ${friendName('en')}!`,backHome:'We’re back home.',outing:'I want to go out!',rested:'I’ve slept enough. You can wake me.',fresh:'Start again',chick:'Chick',cat:'Cat',rabbit:'Rabbit',choose:'Which animal would you like to raise?',install:'Install on phone',stuffed:'Oof, I ate too much.',tooMuch:'I ate far too much and now my tummy hurts.',noSleep:'I didn’t get enough sleep and now I’m ill.',
    food:'Food',fun:'Fun',energy:'Energy',health:'Health',nameQ:'It hatched! What is its name?',ok:'That’s the name',
    egg:'There is an egg here. Warming it helps it hatch.',warmer:'The egg moved a little.',idle:'All is well.',hungry:()=>pet.dish?`I want ${dishName(pet.dish,'en')}!`:'I want to eat!',cookWhat:'What are we cooking?',cookAdd:()=>`Making ${dishName(cook?.dish,'en')}. What goes in?`,cooking:'Cooking...',refused:()=>`${dishName(refused,'en')}? I only like ${dishName(pet.dish,'en')}! I’m not eating that!`,pickDish:'And what is its favourite food?',dishOk:'That’s the one',pickOne:'Pick a dish',pickVoice:'And how does it speak? Tap to listen',voiceOk:'That’s the voice',bored:'I want to play!',tired:'I want to sleep!',dirty:'Could you clean up in here?',sick:'I feel ill. Can I have medicine?',alerts:'Turn on alerts',alertsNo:'Alerts are blocked in the browser settings',asleep:'Shh, sleeping.',
    ate:'Tasty!',cleaned:'All clean.',healed:'Feeling better.',run_rocks:'Jump over the obstacles!',run_moon:'Jump over the craters!',run_park:'Catch the butterflies!',run_beach:'Dodge the sharks!',over:(n,b,g)=>({rocks:'Obstacles cleared',moon:'Craters cleared',skate:'Skate points',garden:'Headers',laser:'Robots tagged',bricks:'Brick points',park:'Butterflies caught',beach:'Sharks dodged'})[g]+`: ${n}. Best: ${b}`,shot:'Ouch! Just a little jab.',sweeping:'Sweeping...',spent:'I’m out of energy! Let me sleep now, or I’ll die!',dying:'I feel really bad. Please help me!',sad:'I’m so sad... will you play with me?',sadDream:'Shh... I’m having a sad dream.',gone:()=>`${pet.name||'Tamiyoshi'} has died${{sad:' of sadness',spent:' because it ran out of energy'}[pet.cause]||''}. We had ${count(Math.floor(pet.age/86400),'day')} and ${count(Math.floor(pet.age%86400/3600),'hour')} together.`,grew:'I grew!',
    age:(d,h)=>`Age: ${count(d,'day')}, ${count(h,'hour')}`,note:'Your pet is saved in this browser, and time passes even when the page is closed.'}
};
// A short temper: the longer a wish waits, the ruder it is asked. [annoyed lines, furious lines]
const RANTS={
  he:{hungry:[['נו, תאכיל אותי כבר!','הבטן שלי מקרקרת. אתה שומע?','ביקשתי אוכל. מזמן.'],['אוכל! עכשיו!','מה, שכחת שאני קיים?!','עוד רגע אני אוכל את הכפתורים!']],
    bored:[['נו, לשחק! משעמם לי!','אני סופר פיקסלים. זה המצב.','הלו? יש פה מישהו?'],['משעמם לי בטירוף!','עד מתי אני אחכה לך?!','אתה הבנאדם הכי משעמם בעולם!']],
    outing:[['נו, יוצאים כבר?','אני תקוע פה כל היום!'],['תוציא אותי מפה!','אני משתגע בבית הזה!']],
    tired:[['נו, תן לי לישון כבר!','העיניים שלי נסגרות. נו!'],['לישון! עכשיו! ושקט!','אני עייף ועצבני, אל תתחיל איתי!']],
    dirty:[['נו, תנקה פה כבר!','איכס. אתה היית גר ככה?'],['זה דיר חזירים פה!','אני לא זז עד שמנקים!']],
    messy:[['נו, תסדר את הלגו כבר!','דרכתי על לגו. תודה רבה לך.'],['דרכתי על לגו! שוב!!','מי יסדר את זה, אני?!']],
    needToilet:[['נו, שירותים! מהר!','אני לא אחזיק עוד הרבה!'],['שירותים! עכשיו!!','זה עומד להיות באשמתך!']],
    sick:[['נו, איפה התרופה שלי?','כואב לי, ואתה סתם מסתכל.'],['תרופה! עכשיו!','אתה הרופא הכי גרוע בעולם!']],
    sad:[['נו, תשחק איתי. אני עצוב.','שכחת ממני, נכון?'],['אתה בכלל לא אוהב אותי!','לא מדבר איתך! ...תשחק איתי?']]},
  en:{hungry:[['Come on, feed me already!','My tummy is growling. Can you hear it?','I asked for food. Ages ago.'],['Food! Now!','Did you forget I exist?!','I’m about to eat the buttons!']],
    bored:[['Come on, play! I’m bored!','I’m counting pixels. That’s how bad it is.','Hello? Anyone there?'],['I’m so bored I could scream!','How long do I have to wait for you?!','You are the most boring human ever!']],
    outing:[['Come on, are we going out?','I’ve been stuck here all day!'],['Get me out of here!','This house is driving me mad!']],
    tired:[['Come on, let me sleep!','My eyes are closing. Come on!'],['Sleep! Now! And quiet!','I’m tired and grumpy, don’t start!']],
    dirty:[['Come on, clean up already!','Yuck. Would you live like this?'],['This place is a pigsty!','I’m not moving until you clean!']],
    messy:[['Come on, tidy the bricks!','I stepped on a brick. Thanks a lot.'],['I stepped on a brick! Again!!','Who’s going to tidy this, me?!']],
    needToilet:[['Come on, toilet! Quick!','I can’t hold it much longer!'],['Toilet! Now!!','This is about to be your fault!']],
    sick:[['So where is my medicine?','It hurts, and you just stare.'],['Medicine! Now!','You’re the worst doctor ever!']],
    sad:[['Come on, play with me. I’m sad.','You forgot me, didn’t you?'],['You don’t even love me!','I’m not talking to you! ...Will you play?']]}
};
// Which buttons answer which wish.
const ANSWERS={hungry:['feed'],bored:['play','out'],outing:['out'],tired:['sleep'],spent:['sleep'],dirty:['clean'],messy:['tidy'],needToilet:['toilet'],sick:['heal'],sad:['play','out']};
const temper=()=>pet.asleep||pet.ward.length||pet.anger<20?0:pet.anger<60?1:2;
const rant=(wish,l)=>{const lines=temper()&&RANTS[l][wish]?.[temper()-1];return lines?lines[Math.floor(Date.now()/9000)%lines.length]:''};
// Cooking: pick a dish, put in its three ingredients, and see whether it is the right one.
let cook=null,refused='';
const dishName=(d,l)=>DISHES[d]?.[l][0]||'';
for(const d in DISHES)for(const l of['he','en'])DISHES[d][l].forEach((name,i)=>{T[l][i?`i_${d}${i}`:`d_${d}`]=name});
const has=t=>pet.traits.includes(t);
const THANKED={feed:0,clean:1,tidy:1,heal:2};
const voice=(t,sit,l)=>sit in THANKED?THANKS[l][t][THANKED[sit]]:TRAITS[t][l][1][sit];
// Every other line is one of its traits speaking; the rest say plainly what it wants.
function chatter(key,l){
  const slot=Math.floor(Date.now()/9000);
  if(slot%2===0||!pet.traits.length||key==='dying'||key==='spent')return '';
  const sit=key==='idle'?(pet.place?'fun':'idle'):key==='sick'||key==='sad'?'bad':RANTS[l][key]?'wait':'';
  return sit&&voice(pet.traits[(slot>>1)%pet.traits.length],sit,l);
}
let said=['short','idle'];
// It comments on what was just done, but only half the time, and never with the same trait twice running.
const react=(sit,s=3.5)=>{
  if(!pet.traits.length||(sit in THANKED&&Math.random()<.5))return;
  const others=pet.traits.filter(t=>t!==said[0]),from=others.length?others:pet.traits;
  said=[from[Math.floor(Math.random()*from.length)],sit];flash('says',s);
};
// Each place has its own friend, who is there half the time.
const FRIENDS={park:{he:'הלל',en:'Hillel'},beach:{he:'יהונתן',en:'Yonatan'},moon:{he:'שניר',en:'Snir'},skate:{he:'מיכאל',en:'Michael'},garden:{he:'מיכאל',en:'Michael'},laser:{he:'איתמר',en:'Itamar'}};
const friendName=l=>FRIENDS[pet.place]?.[l]||'';
// Bricks is a falling-block game; the pile left at the end is what the pet built.
const COLS=8,ROWS=14;
const PIECES=[[[-1,0],[0,0],[1,0],[2,0]],[[0,0],[1,0],[0,1],[1,1]],[[-1,0],[0,0],[1,0],[0,1]],[[-1,0],[0,0],[1,0],[1,1]],[[-1,0],[0,0],[1,0],[-1,1]],[[0,0],[1,0],[-1,1],[0,1]],[[-1,0],[0,0],[0,1],[1,1]]];
const TONES='#+o';
const BUILT={he:['מגדל','ג׳ירפה','רקטה','טירה','רובוט','מגדלור','מפלצת'],en:['tower','giraffe','rocket','castle','robot','lighthouse','monster']};
const SPOTS=[1,47];
const builtName=l=>BUILT[l][pet.lego.at(-1)?.name||0];
const KEY='tamiyoshi-v2', H=3600, $=id=>document.getElementById(id);
const clamp=n=>Math.max(0,Math.min(100,n));
const local=['localhost','127.0.0.1'].includes(location.hostname);
const speed=local?Math.max(1,Number(new URLSearchParams(location.search).get('speed'))||1):1; // testing only

const newPet=()=>({stage:'choose',kind:'chick',sick:false,stuffed:0,awakeTired:0,name:'',warmth:0,food:55,fun:50,energy:85,health:100,age:0,poop:0,dirt:0,poopIn:.5*H,holding:0,asleep:false,care:70,crown:false,anger:0,traits:[],dish:'',voiced:false,spentFor:0,bandage:0,ward:[],cured:[],wardFor:0,lego:[],legoFor:0,sleptFor:0,sadFor:0,cause:'',place:'',friend:false,placeFor:0,sinceOut:0,best:{},last:0,lastGame:'rocks',at:Date.now()});
let pet, prefs={lang:'he',sound:false};
function load(){
  try{
    const s=JSON.parse(localStorage.getItem(KEY));
    if(s&&s.pet&&Number.isFinite(s.pet.at)){pet={...newPet(),...s.pet};pet.lego=pet.lego.filter(l=>l.rows);pet.traits=pet.traits.filter(k=>TRAITS[k]);if(!DISHES[pet.dish])pet.dish='';if(typeof pet.best!=='object')pet.best={rocks:pet.best||0};prefs={...prefs,...s.prefs};if(!T[prefs.lang])prefs.lang='he';return}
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
  // Ignored, a short-tempered pet is annoyed after two minutes and furious after six; others take
  // three times as long, a polite one longer still. It calms down in a minute and a half.
  p.anger=clamp(p.anger+(!p.asleep&&!p.ward.length&&need()!=='idle'?dt*100/(has('short')?600:has('polite')?4500:1800):-dt*100/90));
  // Asleep is the quiet mode: needs fall slowly, stop at 15 and never do harm.
  // After two days without being woken, though, happiness falls all the way.
  p.sleptFor=p.asleep?p.sleptFor+dt:0;
  const drop=(v,hours)=>p.asleep?Math.max(Math.min(v,15),v-dt*100/(hours*H)*slow):clamp(v-dt*100/(hours*H));
  p.food=drop(p.food,has('greedy')?7:9);
  p.fun=p.place?clamp(p.fun+dt*100/(20*60))
    :p.sleptFor>48*H?clamp(p.fun-dt*100/(24*H))
    :drop(p.fun,!p.asleep&&need()!=='idle'?4:8); // an unanswered wish makes it sad twice as fast
  p.sadFor=p.fun<=0?p.sadFor+dt:0;
  p.energy=clamp(p.energy+(p.asleep?dt*100/30:-dt*100/((p.place?5:14)*(has('lazy')?1.4:has('hyper')?.75:1)*H)));
  // Too much food or too little sleep makes the pet ill.
  p.stuffed=Math.max(0,p.stuffed-dt/(2*H));
  p.awakeTired=p.asleep?0:p.energy<=0?p.awakeTired+dt:p.awakeTired;
  if(p.awakeTired>=4*H)fallIll('noSleep');
  // With no energy left at all it has three hours to be put to bed or fed.
  p.spentFor=!p.asleep&&p.energy<=0?p.spentFor+dt:0;
  p.bandage=Math.max(0,p.bandage-dt);
  if(p.ward.length&&(p.wardFor+=dt)>1800)discharge(); // left alone, it is sent home after half an hour
  p.sinceOut=p.place?0:p.sinceOut+dt;
  if(p.place&&!game){p.placeFor+=dt;if(p.placeFor>1800||p.energy<8){p.place='';p.friend=false;flash('backHome',4)}}
  if(!p.asleep&&!p.place){p.poopIn-=dt;if(p.poopIn<=0)p.holding+=dt;p.dirt=clamp(p.dirt+dt*100/(10*H));p.legoFor=p.lego.length?p.legoFor+dt:0}
  // It asks for the toilet, holds on for an hour, and then has an accident.
  if(p.holding>=H){
    p.poop=Math.min(4,p.poop+1);p.fun=clamp(p.fun-35);emptied();
    flash('accident',6);if(!anim)play('no',1.2);
  }
  const bad=p.asleep?0:(p.food<=0)+(p.fun<=0)*.5+(p.poop>=3)*.7+(p.dirt>=100)*.5+(p.sick?1.3:0);
  p.health=clamp(p.health+(bad?-dt*100/(72*H)*Math.min(1,bad):dt*100/(36*H)));
  p.care+=((p.food+p.fun+p.health)/3-p.care)*Math.min(1,dt/(24*H));
  if(p.health<=0||p.sadFor>=48*H||p.spentFor>=3*H){p.cause=p.health<=0?'':p.spentFor>=3*H?'spent':'sad';p.was=p.stage;p.stage='gone';p.place='';p.ward=[];cook=null;p.friend=false;p.asleep=false;game=null;return}
  const next=p.age>=3*24*H?'adult':p.age>=H?'child':'baby';
  if(next!==p.stage){p.stage=next;if(next==='adult')p.crown=p.care>65;play('grow',2);flash('grew',4)}
}
function emptied(){pet.holding=0;pet.poopIn=(3+Math.random()*2)*H}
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
const tire=n=>{pet.energy=clamp(pet.energy-n)};
const later=(k,s)=>{const a=anim;setTimeout(()=>{if(anim===a){flash(k);render()}},s*1000)};
const busy=()=>!!anim&&['heal','clean','eat','hatch','leave','arrive','meet','toilet','lego','tidy','ambulance','cure','treat','bed','cook','refuse'].includes(anim.kind);
const need=()=>pet.ward.length?pet.ward[0]:pet.energy<=0?'spent':pet.health<25?'dying':pet.sick||pet.health<45?'sick':pet.fun<=0?'sad':pet.poopIn<=0&&!pet.place?'needToilet':pet.food<25?'hungry':pet.poop>1||pet.dirt>60?'dirty':pet.legoFor>1800?'messy':pet.energy<20?'tired':pet.fun<25?'bored':pet.sinceOut>5*H&&!pet.place?'outing':'idle';

// No button is ever dead. During an animation the press waits for it to end
// (a second press of the same button is dropped); otherwise the pet does it or says why not.
let queued=null;
// Touching the pet: ticklish at first, then it loses its patience.
function poke(){
  if(!alive()||busy()||pet.ward.length)return;
  advance();
  if(pet.asleep)flash('shh');
  else{flash('poke'+temper());pet.anger=clamp(pet.anger+12);play('no',.6);beep(...[[700,900],[300,240],[200,150,120]][temper()])}
  save();render();
}
function press(k){
  if(!k)return;
  if(busy()){if(k!==anim.by)queued=k;return}
  advance();
  if(!buttons().some(([b])=>b===k))return;
  const no=['feed','play','out','toilet','tidy'].includes(k)&&pet.asleep?'shh':!['play','out'].includes(k)?'':pet.sick?'tooSick':pet.energy<8?'tooTired':'';
  if(no){flash(no);play('no',.9);beep(220,180)}
  else{
    const before=anim,wish=pet.asleep||(k==='feed'&&!pet.place)?'':need(),mad=temper();
    act[k]();if(anim&&anim!==before)anim.by=k;
    // Once it has been looked after, one of its traits has something to say about it.
    if(k in THANKED&&anim&&anim!==before&&anim.kind!=='no'){const a=anim,then=a.then;a.then=()=>{then?.();if(!anim)react(a.bad?'bad':k)}}
    if(ANSWERS[wish]?.includes(k)){if(mad)flash('finally'+mad,2);pet.anger=Math.max(0,pet.anger-50)}
    else if(ANSWERS[wish]&&!game&&!pet.asleep&&['feed','play','out','clean','toilet','tidy'].includes(k)){pet.anger=clamp(pet.anger+10);if(need()===wish)flash('notThat',2.2)}
  }
  save();render();
}
const act={
  warm(){pet.warmth+=8;play('shake',.5);flash('warmer');beep(300);if(pet.warmth>=100)hatch()},
  feed(){if(pet.place)eat();else{cook={dish:'',left:[],used:0,at:0};msg=null;beep(500)}}, // away from home it has a packed lunch
  play(){if(pet.place)startGame(pet.place);else{menu='play';msg=null;beep(500)}},out(){menu='out';msg=null;beep(500)},
  hop(){menu=false;startGame('rocks')},
  lego(){
    menu=false;
    if(pet.lego.length>=SPOTS.length){flash('noRoom',4);play('no',.9);beep(220,180);return}
    startGame('bricks');
  },
  tidy(){
    if(!pet.lego.length){flash('tidyAlready');play('no',.9);beep(220,180);return}
    play('tidy',3.4);anim.lego=pet.lego;pet.lego=[];pet.legoFor=0;tire(6);
    flash('tidying',2.6);later('tidied',2.6);beep(500,450,400,350);
  },
  jump(){control('jump')},left(){control('left')},right(){control('right')},up(){control('up')},down(){control('down')},trick(){control('trick')},
  clean(){play('clean',2.4);anim.poop=pet.poop;anim.dirt=pet.dirt;pet.poop=0;pet.dirt=0;tire(5);flash('sweeping',1.8);later('cleaned',1.8);beep(300,360,300,360)},
  toilet(){
    if(pet.poopIn>1.2*H){flash('noNeed');play('no',.9);beep(220,180);return}
    emptied();pet.fun=clamp(pet.fun+5);play('toilet',4.4);flash('sitting',2.6);later('relief',2.6);
    beep(400,500);setTimeout(()=>beep(500,420,340,260,200),2600);
  },
  stay(){menu=false;cook=null},
  park(){travel('park')},beach(){travel('beach')},moon(){travel('moon')},skate(){travel('skate')},garden(){travel('garden')},laser(){travel('laser')},home(){travel('')},
  sleep(){pet.asleep=true;play('bed',4.2);flash('goodnight',4.2);beep(400,300);setTimeout(()=>beep(900),2000)},
  wake(){pet.asleep=false;if(pet.energy<30)pet.awakeTired+=2*H;msg=null;play('wake',1.2);beep(300,400)},
  chick(){choose('chick')},cat(){choose('cat')},rabbit(){choose('rabbit')},
  heal(){
    // Medicine without a reason makes a healthy pet ill.
    const ill=pet.sick||pet.health<70;
    if(ill){pet.sick=false;pet.stuffed=0;pet.awakeTired=0;pet.health=clamp(pet.health+35)}else fallIll('wrongMed');
    play('heal',3.8);anim.bad=!ill;flash('shot',2.2);later(ill?'healed':'wrongMed',2.2);setTimeout(()=>beep(900,200),1000);setTimeout(()=>beep(...(ill?[350,500,700]:[300,220,150])),2400)},
  fresh(){pet=newPet();cook=null;menu=false;msg=null;beep(300,450)}
};
// Outings: walk off one side, arrive in the new place from the other.
let menu=false;
for(const d in DISHES){
  act['d_'+d]=()=>{cook.dish=d;cook.left=[1,2,3].map(i=>[Math.random(),`i_${d}${i}`]).sort((a,b)=>a[0]-b[0]).map(x=>x[1]);msg=null;beep(500,600)};
  for(const i of[1,2,3])act[`i_${d}${i}`]=()=>{
    cook.left=cook.left.filter(k=>k!==`i_${d}${i}`);cook.used++;cook.at=performance.now();beep(400+cook.used*120);
    if(!cook.left.length)serve();
  };
}
function eat(){
  const over=pet.food>85;
  pet.food=clamp(pet.food+25);pet.poopIn-=.4*H;pet.dirt=clamp(pet.dirt+3);play('eat',2.6);
  if(!over){pet.energy=clamp(pet.energy+8);flash('ate');beep(440,440,560);return}
  pet.stuffed++;flash('stuffed');beep(220,180);if(pet.stuffed>=3)fallIll('tooMuch');
}
function serve(){
  const dish=cook.dish;
  play('cook',2.4);flash('cooking',2.4);
  anim.then=()=>{
    cook=null;queued=null;
    if(!pet.dish||dish===pet.dish){
      const mad=temper();
      eat();anim.dish=dish;pet.anger=Math.max(0,pet.anger-50);if(mad)flash('finally'+mad,2.2);
      const a=anim;a.then=()=>{if(!anim)react(pet.sick?'bad':'feed')};
    }else{ // it won't touch it, and is as hungry as before
      refused=dish;pet.anger=clamp(pet.anger+15);pet.fun=clamp(pet.fun-3);
      play('refuse',3.4);anim.dish=dish;flash('refused',5);beep(300,220,160);
    }
    save();
  };
}
function travel(to){
  menu=false;msg=null;tire(3);play('leave',1.3);beep(400,500,600);
  anim.then=()=>{pet.place=to;pet.placeFor=0;play('arrive',1.3);
    pet.friend=!!FRIENDS[to]&&Math.random()<.5;
    if(!to)flash('backHome');
    if(pet.friend)anim.then=()=>{pet.fun=clamp(pet.fun+10);play('meet',2.8);flash('met',5);beep(700,900,700,900,1100)};
    save()};
}
function choose(kind){pet.kind=kind;pet.stage='egg';pet.at=Date.now();msg=null;beep(400,600)}
// Games, drawn on a finer 96x66 grid. Each place has its own; 'rocks' is the one at home.
const RUN={x:18,floor:58},LANES=[23,39,55];
const JUMPS={rocks:{v:117,g:313},moon:{v:92,g:160},skate:{v:117,g:313}};
function startGame(type){
  game={type,pal:pet.friend&&!!pet.place,score:0,over:false,items:[],ground:0,gap:30,
    y:0,vy:0,speed:{rocks:42,moon:36,beach:40,park:0,garden:0,skate:42,bricks:0,laser:0}[type],
    pal3:{lane:0,y:LANES[0],cool:1.5,out:0},bots:[],shots:[],bolts:[],lives:3,safe:0,cool:0,next:.6,
    board:Array.from({length:ROWS},()=>Array(COLS).fill('.')),piece:null,fall:0,laid:0,
    ball:{x:48,y:8,vx:Math.random()<.5?-9:9,vy:0},
    air:false,trick:0,pal2:{y:0,vy:0,air:false,trick:0},
    x:type==='garden'?48:RUN.x,dir:0,target:null,time:25,palX:70,palOff:0,palY:0,palV:0,lane:1,swimY:LANES[1]};
  flash('run_'+type,9999);beep(500,620);
}
function control(k){
  const g=game;
  if(!g)return;
  if(g.over){ // press again to replay, unless the ambulance is on its way
    if(g.hurt||g.type==='bricks')return;
    if(Date.now()-g.ended<500)return;
    if(pet.energy<8||pet.sick){game=null;flash(pet.sick?'tooSick':'tooTired')}else startGame(g.type);
    render();return;
  }
  if(g.type==='bricks'){moveBrick(g,k);return}
  if(k==='fire'){if(g.cool<=0){g.cool=.28;g.shots.push({x:RUN.x+12,y:g.swimY});beep(1200,700)}return}
  if(g.type==='skate'){
    if(k==='jump'&&!g.air){g.vy=JUMPS.skate.v;g.air=true;beep(520)}
    if(k==='trick'&&g.air&&!g.trick){g.trick=TRICK;beep(660,880)}
    return;
  }
  if(k==='jump'&&g.y<=0){g.vy=JUMPS[g.type].v;g.y=.01;beep(520)}
  if(k==='left'||k==='right'){g.dir=k==='left'?-1:1;g.target=null}
  if(k==='up'||k==='down'){g.lane=Math.max(0,Math.min(2,g.lane+(k==='up'?-1:1)));beep(k==='up'?480:400)}
}
const point=n=>{game.score+=n;beep(740)};
const fits=(g,cells,x,y)=>cells.every(([a,b])=>x+a>=0&&x+a<COLS&&y+b<ROWS&&(y+b<0||g.board[y+b][x+a]==='.'));
function moveBrick(g,k){
  const p=g.piece;
  if(!p)return;
  if(k==='left'||k==='right'){const d=k==='left'?-1:1;if(fits(g,p.cells,p.x+d,p.y)){p.x+=d;beep(420)}}
  if(k==='turn'&&p.kind!==1){
    const cells=p.cells.map(([a,b])=>[-b,a]),d=[0,1,-1,2,-2].find(d=>fits(g,cells,p.x+d,p.y));
    if(d!==undefined){p.cells=cells;p.x+=d;beep(560)}
  }
  if(k==='drop'){while(fits(g,p.cells,p.x,p.y+1))p.y++;layBrick(g)}
}
function layBrick(g){
  const p=g.piece;let out=false;
  for(const[a,b]of p.cells){if(p.y+b<0)out=true;else g.board[p.y+b][p.x+a]=p.tone}
  g.piece=null;g.laid++;g.score++;
  const kept=g.board.filter(row=>row.includes('.')),full=ROWS-kept.length;
  if(full){g.board=[...Array.from({length:full},()=>Array(COLS).fill('.')),...kept];g.score+=full*10;beep(600,800,1000)}else beep(240);
  if(out)endGame();
}
function runBricks(g,dt){
  if(!g.piece){
    const kind=Math.floor(Math.random()*PIECES.length);
    g.piece={kind,cells:PIECES[kind],x:3,y:0,tone:TONES[g.laid%3]};g.fall=0;
    if(!fits(g,g.piece.cells,3,0)){g.piece=null;endGame()}
    return;
  }
  g.fall+=dt;
  if(g.fall<Math.max(.14,.65-g.laid*.008))return;
  g.fall=0;
  if(fits(g,g.piece.cells,g.piece.x,g.piece.y+1))g.piece.y++;else layBrick(g);
}
// Laser tag: robots roll in from the right, take aim and fire. Three hits and the round is over.
function runLaser(g,dt){
  const d=LANES[g.lane]-g.swimY;g.swimY+=Math.sign(d)*Math.min(Math.abs(d),120*dt);
  g.cool-=dt;g.safe-=dt;g.next-=dt;
  const most=g.score<4?1:g.score<14?2:3;
  if(g.next<=0&&g.bots.length<most){
    const free=[0,1,2].filter(l=>!g.bots.some(b=>b.lane===l));
    g.bots.push({lane:free[Math.floor(Math.random()*free.length)],x:102,y:null,aim:Math.max(.9,1.7-g.score*.03)});g.next=Math.max(.35,1-g.score*.03);
  }
  for(const b of g.bots){
    if(b.y===null)b.y=LANES[b.lane];
    b.y+=Math.sign(LANES[b.lane]-b.y)*Math.min(Math.abs(LANES[b.lane]-b.y),40*dt);
    if(b.x>82){b.x=Math.max(82,b.x-45*dt);continue}
    if(b.y!==LANES[b.lane])continue;
    b.aim-=dt;
    if(b.aim<=0){
      g.bolts.push({x:b.x-8,y:b.y});b.aim=Math.max(.8,1.7-g.score*.03);beep(500,350);
      // After firing it rolls towards the player, so standing still is never safe.
      const next=b.lane+Math.sign(g.lane-b.lane);
      if(!g.bots.some(o=>o!==b&&o.lane===next))b.lane=next;
    }
  }
  if(g.pal){ // The friend covers another lane. He misses some, and a beam knocks him out for a moment.
    const k=g.pal3;k.out-=dt;k.cool-=dt;
    const prey=g.bots.find(b=>b.lane!==g.lane);
    if(prey)k.lane=prey.lane;else if(k.lane===g.lane)k.lane=(g.lane+1)%3;
    k.y+=Math.sign(LANES[k.lane]-k.y)*Math.min(Math.abs(LANES[k.lane]-k.y),60*dt);
    if(k.out<=0&&k.cool<=0&&prey&&prey.x<92&&k.y===LANES[k.lane]){k.cool=1.8;g.shots.push({x:46,y:k.y,miss:Math.random()<.4});beep(1000,600)}
  }
  for(const o of g.shots){
    o.x+=170*dt;if(o.miss)o.y-=22*dt;
    const b=!o.miss&&g.bots.find(b=>Math.abs(b.y-o.y)<8&&Math.abs(b.x-o.x)<7);
    if(b){g.bots.splice(g.bots.indexOf(b),1);o.x=999;g.boom={x:b.x,y:b.y,t:.35};point(1)}
  }
  if(g.boom&&(g.boom.t-=dt)<=0)g.boom=null;
  const fast=Math.min(95,52+g.score*1.6);
  for(const o of g.bolts){
    o.x-=fast*dt;
    if(g.pal&&g.pal3.out<=0&&Math.abs(o.x-34)<6&&Math.abs(o.y-g.pal3.y)<8){o.x=-99;g.pal3.out=2.5;continue}
    if(g.safe<=0&&Math.abs(o.x-RUN.x)<7&&Math.abs(o.y-g.swimY)<8){o.x=-99;g.lives--;g.safe=1.2;beep(200,150);if(!g.lives){endGame();return}}
  }
  g.shots=g.shots.filter(o=>o.x<100);g.bolts=g.bolts.filter(o=>o.x>-6);
}
function runGame(dt){
  const g=game;
  if(!g||g.over)return;
  const move=g.speed*dt;g.ground+=move;g.gap-=move;
  if(g.type==='bricks')runBricks(g,dt);else if(g.type==='laser')runLaser(g,dt);else if(g.type==='park')runPark(g,dt);else if(g.type==='garden')runGarden(g,dt);else if(g.type==='beach')runBeach(g,dt,move);else if(g.type==='skate')runSkate(g,dt,move);else runJump(g,dt,move);
}
function runJump(g,dt,move){
  const moon=g.type==='moon',{v,g:pull}=JUMPS[g.type];
  if(g.y>0){g.y+=g.vy*dt;g.vy-=pull*dt;if(g.y<=0){g.y=0;g.vy=0}}
  if(g.gap<=0){
    g.items.push({x:98,...(moon?{w:9+Math.floor(Math.random()*9),h:0}:[{w:5,h:6},{w:4,h:9},{w:8,h:5}][Math.floor(Math.random()*3)])});
    g.gap=g.speed*(moon?1.75+Math.random()*.8:1.05+Math.random()*.8);
  }
  // The friend runs ahead and always jumps in time, so he shows when to jump.
  if(g.pal){
    if(g.palY>0){g.palY+=g.palV*dt;g.palV-=pull*dt;if(g.palY<=0){g.palY=0;g.palV=0}}
    else if(g.items.some(o=>o.x>44&&o.x-44<g.speed*.25)){g.palV=v;g.palY=.01}
  }
  const reach=pet.stage==='baby'?4:6;
  for(const o of g.items){
    o.x-=move;
    if(!o.passed&&o.x+o.w<RUN.x-(moon?0:reach)){o.passed=true;g.speed=Math.min(moon?62:85,g.speed+1.6);point(1)}
    if(moon?g.y<=0&&o.x+2<RUN.x&&o.x+o.w-2>RUN.x:o.x<RUN.x+reach&&o.x+o.w>RUN.x-reach&&g.y<o.h-1){endGame();return}
  }
  g.items=g.items.filter(o=>o.x>-20);
}
// Skate park: cones must be cleared, rails can be landed on. A trick in the air
// takes a moment, and landing before it is finished is a fall. Ramps are ridden up
// without jumping and throw the skater high.
const TRICK=.34,over=(o,x,reach)=>o.x<x+reach&&o.x+o.w>x-reach;
function ride(k,x,reach,g,dt){
  const rail=g.items.find(o=>o.rail&&over(o,x,reach)&&k.y>=o.h-2),ramp=g.items.find(o=>o.ramp&&o.x<=x&&o.x+o.w>x);
  const base=ramp?ramp.h*(x-ramp.x)/ramp.w:rail?rail.h:0;
  if(!k.air&&k.ramp&&!ramp){k.air=true;k.vy=120;if(k===g){beep(440,660,880);point(1)}}
  k.ramp=!k.air&&!!ramp;
  if(k.ramp)k.y=base;
  if(k.trick){k.trick=Math.max(0,k.trick-dt);if(!k.trick&&k===g)point(2)}
  if(k.air){
    k.y+=k.vy*dt;k.vy-=JUMPS.skate.g*dt;
    if(k.vy<0&&k.y<=base){
      k.y=base;k.air=false;
      if(k===g){if(k.trick)return false;if(rail&&!rail.ridden){rail.ridden=true;point(2)}}
    }
  }else if(k.y>base){k.air=true;k.vy=0}
  return !g.items.some(o=>!o.ramp&&over(o,x,reach)&&k.y<o.h-2);
}
function runSkate(g,dt,move){
  if(g.gap<=0){
    const d=Math.random(),o=d<.3?{ramp:true,w:18,h:10}:d<.6?{rail:true,w:26+Math.floor(Math.random()*14),h:8}:{w:5,h:7};
    g.items.push({x:98,...o});g.gap=o.w+g.speed*((o.ramp?1.75:1.15)+Math.random()*.8);
  }
  for(const o of g.items){o.x-=move;if(!o.passed&&o.x+o.w<RUN.x-6){o.passed=true;g.speed=Math.min(80,g.speed+1.4);point(1)}}
  if(g.pal){ // The friend skates ahead, always in time, and throws in tricks
    const k=g.pal2;
    if(!k.air&&g.items.some(o=>!o.ramp&&o.x>50&&o.x-50<g.speed*.22)){k.air=true;k.vy=JUMPS.skate.v;if(Math.random()<.5)k.trick=TRICK}
    const flew=k.air;ride(k,46,4,g,dt);
    if(!flew&&k.air&&k.vy>117)k.trick=TRICK;
  }
  if(!ride(g,RUN.x,5,g,dt))endGame();
  g.items=g.items.filter(o=>o.x>-50);
}
const sharkAhead=g=>g.pal&&!g.over?g.items.filter(o=>o.lane===g.lane&&o.x>RUN.x+5).sort((a,b)=>a.x-b.x)[0]:null;
function runBeach(g,dt,move){
  const to=LANES[g.lane],d=to-g.swimY;g.swimY+=Math.sign(d)*Math.min(Math.abs(d),120*dt);
  if(g.gap<=0){
    const free=Math.floor(Math.random()*3),two=g.score>5&&Math.random()<.45;
    const lanes=two?[0,1,2].filter(l=>l!==free):[Math.random()<.5?g.lane:free];
    // With a friend the shark starts a second further away, and he warns of the one
    // heading straight for the player, and only of that one.
    for(const l of lanes)g.items.push({x:98+(g.pal?g.speed:0),lane:l});
    g.gap=g.speed*(1.15+Math.random()*.6);
  }
  for(const o of g.items){
    o.x-=move;
    if(!o.passed&&o.x+17<RUN.x-6){o.passed=true;g.speed=Math.min(82,g.speed+1.3);point(1)}
    if(o.x<RUN.x+5&&o.x+15>RUN.x-5&&Math.abs(LANES[o.lane]-g.swimY)<9){endGame();return}
  }
  g.items=g.items.filter(o=>o.x>-20);
  const near=sharkAhead(g);
  if(near&&!near.told){near.told=true;flash('sharkAhead',9999);beep(900,900);render()}
  if(!near&&msg==='sharkAhead'){flash('run_beach',9999);render()}
}
function walk(g,dt){
  if(g.target!==null){const d=g.target-g.x;g.dir=Math.abs(d)<2?0:Math.sign(d);if(!g.dir)g.target=null}
  g.x=Math.max(10,Math.min(86,g.x+g.dir*56*dt));
}
// Keepy-uppy: stand under the ball and it bounces off the head, a little faster each time.
function runGarden(g,dt){
  walk(g,dt);
  const b=g.ball,pull=60+Math.min(55,g.score*2.5),head=RUN.floor-(pet.stage==='baby'?17:21);
  b.vy+=pull*dt;b.x+=b.vx*dt;b.y+=b.vy*dt;
  if(b.x<4||b.x>92){b.x=Math.max(4,Math.min(92,b.x));b.vx=-b.vx}
  let who=Math.abs(b.x-g.x)<12?g.x:null;
  if(g.pal){ // the friend goes for the ball when it is closer to him
    // Often enough he misjudges it and stops beside the ball, so the player has to be there.
    const d=b.x+g.palOff-g.palX;
    if((Math.abs(b.x-g.palX)<Math.abs(b.x-g.x)||g.palOff)&&Math.abs(d)>2)g.palX=Math.max(8,Math.min(88,g.palX+Math.sign(d)*30*dt));
    if(who===null&&!g.palOff&&Math.abs(d)<9)who=g.palX;
  }
  if(who!==null&&b.vy>0&&b.y>=head&&b.y<head+9){
    b.y=head;b.vy=-Math.sqrt(2*pull*(head-9));
    b.vx=Math.max(-26,Math.min(26,(b.x-who)*1.4+(Math.random()-.5)*34));point(1);
    g.palOff=Math.random()<Math.min(.65,.4+g.score*.01)?(g.palX<b.x?-13:13):0;
  }
  if(b.y>RUN.floor-3)endGame();
}
function runPark(g,dt){
  g.time-=dt;g.gap-=dt*30;
  if(g.time<=0){endGame();return}
  walk(g,dt);
  if(g.gap<=0){g.items.push({at:14+Math.random()*68,x:0,y:4,t:Math.random()*6});g.gap=28+Math.random()*14}
  if(g.pal){ // The friend goes for the lowest butterfly on his side
    const prey=g.items.filter(o=>Math.abs(o.x-g.palX)<Math.abs(o.x-g.x)).sort((a,b)=>b.y-a.y)[0];
    if(prey&&Math.abs(prey.x-g.palX)>2)g.palX+=Math.sign(prey.x-g.palX)*34*dt;
  }
  for(const o of g.items){
    o.t+=dt;o.y+=13*dt;o.x=o.at+Math.sin(o.t*2.4)*8;
    if(o.y>RUN.floor-22&&(Math.abs(o.x-g.x)<11||(g.pal&&Math.abs(o.x-g.palX)<9))){o.caught=true;point(1)}
  }
  g.items=g.items.filter(o=>!o.caught&&o.y<RUN.floor-4);
}
// Falling off the board, a shark or a crater means an ambulance, a doctor and a plaster.
for(const tool of['cast','wash','ice','stitch','plaster','oxygen'])act[tool]=()=>cure(tool);
const RISKY=['skate','beach','moon'];
// The player is the doctor: what hurts depends on where it happened, and each injury has one cure.
const CURES={leg:'cast',scrape:'wash',bump:'ice',bite:'stitch',cut:'plaster',air:'oxygen'};
const INJURIES={skate:['leg','scrape','bump'],beach:['bite','air','cut'],moon:['air','bump','leg']};
function rescue(){
  play('ambulance',3.8);flash('ambulance',3.8);
  for(let i=0;i<7;i++)setTimeout(()=>beep(i%2?600:800),i*480);
  const hurt=[...INJURIES[pet.place]];
  if(Math.random()<.5)hurt.push(hurt.shift());
  anim.then=()=>{pet.place='';pet.friend=false;queued=null;menu=false;pet.ward=hurt;pet.cured=[];pet.wardFor=0;save()};
}
function discharge(){pet.ward=[];pet.cured=[];pet.bandage=2*H;pet.health=clamp(pet.health+15);flash('backHome')}
function cure(tool){
  if(CURES[pet.ward[0]]!==tool){pet.fun=clamp(pet.fun-3);flash('wrongCure');play('no',.9);beep(220,180);return}
  play('cure',1.9);anim.tool=tool;flash('cured',1.9);beep(500,650,800);
  anim.then=()=>{
    pet.cured.push(tool);
    if(pet.ward.length>1){pet.ward.shift();msg=null}
    else{play('treat',2.6);flash('treated',2.6);beep(520,660,780,1040);queued=null;anim.then=()=>{discharge();save()}}
    save();
  };
}
function endGame(){
  const g=game;g.over=true;g.hurt=RISKY.includes(g.type);if(g.hurt)pet.health=Math.max(Math.min(pet.health,30),pet.health-10);g.ended=Date.now();
  if(g.type==='bricks'){
    pet.lego.push({rows:g.board.map(r=>r.join('')).filter(r=>/[^.]/.test(r)),name:Math.floor(Math.random()*BUILT.he.length)});
    pet.legoFor=0;tire(4);
  }
  pet.last=g.score;pet.lastGame=g.type;pet.best[g.type]=Math.max(pet.best[g.type]||0,g.score);
  pet.fun=clamp(pet.fun+Math.min(45,12+g.score*4)+(g.pal?6:0));pet.energy=clamp(pet.energy-4);
  flash('over',5);beep(...(g.type==='park'?[600,800,1000]:[300,220,160]));save();render();
  setTimeout(()=>{if(game===g){game=null;if(g.hurt)rescue();else if(g.type==='bricks'){play('lego',4);flash('built',4);beep(520,660,880)}else{if(g.score>2)play('happy');react(g.score>2?'fun':'bad',4)}render()}},g.hurt?1800:2200);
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
const SIDES={he:['right','left'],en:['left','right']};
let shown='';
function buttons(){
  const p=pet;
  if(p.stage==='gone')return[['fresh']];
  if(p.stage==='choose')return KINDS.map(k=>[k]);
  if(p.stage==='egg')return[['warm']];
  if(game)return({park:SIDES[prefs.lang],garden:SIDES[prefs.lang],beach:['up','down'],laser:['up','fire','down'],bricks:prefs.lang==='he'?['right','turn','left','drop']:['left','turn','right','drop'],skate:['jump','trick']}[game.type]||['jump']).map(k=>[k]);
  if(p.ward.length)return Object.values(CURES).map(k=>[k]);
  if(p.place)return['play','feed','home'].map(k=>[k]);
  if(cook)return(cook.dish?cook.left:Object.keys(DISHES).map(d=>'d_'+d)).concat(anim?.kind==='cook'||anim?.kind==='refuse'?[]:'stay').map(k=>[k]);
  if(menu==='play')return['lego','hop','stay'].map(k=>[k]);
  if(menu)return['park','beach','moon','skate','garden','laser','stay'].map(k=>[k]);
  return[['feed'],['play'],['out'],['clean'],[p.asleep?'wake':'sleep'],['heal'],['toilet'],['tidy']];
}
// The pet says its lines aloud with the phone's own voice, pitched up to sound small.
// Answers are spoken at once; what it mutters by itself only now and then.
const SILENT=['gone','over','choose','egg','warmer','asleep','rested','sadDream','what','where','cookWhat','cookAdd','cooking'];
const tts=window.speechSynthesis;
tts?.getVoices(); // some browsers only start loading the voices when first asked
let lastSpoken=0,lastTouch=-1e6;
addEventListener('pointerdown',()=>{lastTouch=performance.now()},true);
addEventListener('keydown',()=>{lastTouch=performance.now()},true);
// The animal sets the voice, its age and all five traits bend it, and rage speeds it up.
function voiceOf(){
  let pitch={chick:1.75,rabbit:1.45,cat:1.1}[pet.kind]+(pet.stage==='baby'?.15:pet.stage==='adult'?-.15:0),rate=1.05,volume=1;
  for(const k of pet.traits){const[p,r,v]=VOICES[k];pitch+=p;rate*=r;volume*=v}
  if(temper()===2)rate*=1.15;
  return{pitch:Math.max(.5,Math.min(2,pitch)),rate:Math.max(.65,Math.min(1.7,rate)),volume:Math.max(.45,volume)};
}
// The phone's voices for the current language, those that work offline first.
function phoneVoices(){
  const lang=prefs.lang==='he'?/^(he|iw)\b/i:/^en\b/i,all=tts?.getVoices()||[],fit=all.filter(v=>lang.test(v.lang.replace('_','-')));
  return{none:!tts||(all.length>0&&!fit.length),fit:fit.sort((a,b)=>b.localService-a.localService)};
}
// Ways to bend the phone's voice: [pitch, rate, how much the animal and its traits still show].
const BENDS={plain:[1,1,.35],deep:[.55,.88,.2],squirrel:[1.85,1.55,.2],robot:[.7,.9,0]};
// cute: fully shaped by the animal and its traits. more2, more3: its other voices. animal: no words. text: silent.
const voiceModes=()=>['cute',...Object.keys(BENDS),...phoneVoices().fit.slice(1,4).map((_,i)=>'more'+(i+2)),'animal','text'];
const voiceMode=()=>{const v=prefs.voice===false?'text':typeof prefs.voice==='string'?prefs.voice:'cute';return voiceModes().includes(v)?v:'cute'};
const voiceLabel=(t,v=voiceMode())=>{return v.startsWith('more')?t.voice_more(v.slice(4)):t['voice_'+v]};
// A made-up animal language: a syllable for every few letters, sliding like a chirp, a meow or a squeak.
function chirp(line){
  try{
    audio??=new AudioContext();audio.resume();
    const v=voiceOf(),[base,slide,type]={chick:[620,1.7,'triangle'],cat:[330,.62,'sawtooth'],rabbit:[480,1.25,'square']}[pet.kind];
    const n=Math.max(2,Math.min(12,Math.round(line.length/3))),len=(pet.kind==='cat'?.2:.13)/v.rate;
    for(let i=0;i<n;i++){
      const code=line.charCodeAt(i*3%line.length),t=audio.currentTime+.02+i*len,o=audio.createOscillator(),f=audio.createBiquadFilter(),g=audio.createGain();
      const hz=base*v.pitch*(.62+code%7*.07)*(i===n-1&&line.includes('?')?1.35:1);
      o.type=type;o.frequency.setValueAtTime(hz,t);o.frequency.exponentialRampToValueAtTime(hz*slide,t+len*.8);
      f.type='bandpass';f.Q.value=1.2;f.frequency.setValueAtTime(700+code%5*350,t);f.frequency.linearRampToValueAtTime(900+code%3*500,t+len*.8);
      g.gain.setValueAtTime(.0001,t);g.gain.linearRampToValueAtTime(.22*v.volume,t+len*.2);g.gain.linearRampToValueAtTime(.0001,t+len*.9);
      o.connect(f).connect(g).connect(audio.destination);o.start(t);o.stop(t+len);
    }
  }catch{}
}
function speak(line,key){
  const mode=voiceMode();
  if(mode==='text'||document.hidden||(game&&key!=='sharkAhead')||($('traits').open&&key!=='sample')||$('naming').open||SILENT.includes(key)||key.startsWith('run_'))return;
  const gap=msg||key==='sample'?0:key==='idle'||key.startsWith('at_')||key==='together'?60:temper()===2?18:36,now=performance.now();
  if(gap&&(now-lastSpoken<gap*1000||tts?.speaking))return;
  // Only a touch may cut it off mid-word; anything else waits for the sentence to end.
  const talking=!!tts&&(tts.speaking||tts.pending),touched=now-lastTouch<700;
  if(talking&&!touched&&tts.pending)return;
  lastSpoken=now;
  const{none,fit}=phoneVoices();
  if(none||mode==='animal'){tts?.cancel();chirp(line);return}
  const u=new SpeechSynthesisUtterance(line.replace(/[-…]|\.{3}/g,' ')),v=voiceOf();
  u.voice=fit[mode.startsWith('more')?mode.slice(4)-1:0]||null;u.lang=u.voice?.lang||(prefs.lang==='he'?'he-IL':'en-US');
  Object.assign(u,v);
  if(mode!=='cute'){
    const[p,r,k]=BENDS[mode]||BENDS.plain;
    u.pitch=Math.max(.1,Math.min(2,p+(v.pitch-1.4)*k));u.rate=r*(1+(v.rate-1)*k);
    if(mode==='robot'){u.volume=1;u.text=u.text.replace(/[^\p{L}\p{N}׳״’'\s]/gu,' ').trim().split(/\s+/).join('. ')} // word. by. word.
  }
  if(talking&&touched)tts.cancel();
  tts.speak(u);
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
  $('title').textContent=p.name||t.title;for(const b of document.querySelectorAll('.lang')){b.textContent=t.lang;b.lang=prefs.lang==='he'?'en':'he'}
  const app=prefs.lang==='he'?'manifest.webmanifest':'manifest-en.webmanifest',link=document.querySelector('link[rel=manifest]');if(link.getAttribute('href')!==app)link.href=app; // the installed app gets its name from here
  $('voice').textContent=voiceLabel(t);$('sound').textContent=prefs.sound?t.soundOn:t.soundOff;$('note').textContent=t.note;$('install').textContent=t.install;
  const perm=window.Notification?.permission;$('alerts').hidden=perm!=='default';$('alerts').textContent=t.alerts;if(perm==='denied')$('note').textContent+=' '+t.alertsNo+'.';
  $('nameLabel').textContent=t.nameQ;$('nameOk').textContent=t.ok;
  if(performance.now()>msgUntil)msg=null;
  const key=p.stage==='gone'?'gone':msg||(p.stage==='choose'?'choose':p.stage==='egg'?'egg':p.asleep?(p.sadFor>0?'sadDream':p.energy>=100?'rested':'asleep'):cook?(cook.dish?'cookAdd':'cookWhat'):menu==='play'?'what':menu?'where':p.place&&need()==='idle'?(p.friend?'together':'at_'+p.place):need());
  const line=!msg&&key===need()&&(chatter(key,prefs.lang)||rant(key,prefs.lang))||(typeof t[key]==='function'?t[key](p.last,p.best[p.lastGame]||0,p.lastGame):t[key]);
  if($('say').textContent!==line){$('say').textContent=line;speak(line,key)}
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
  if(p.stage!=='choose'&&p.stage!=='gone'&&!(p.traits.length&&p.dish&&p.voiced)&&!anim&&!game&&!$('naming').open){if(!$('traits').open){picked=[];pickedDish='';$('traits').showModal()}}
  if($('traits').open)renderTraits();
}

// Pixel screen
const c=$('lcd').getContext('2d'),INK='#26301c',BG='#c3cfa1',MID='#8f9f70';
const still=matchMedia('(prefers-reduced-motion: reduce)');
const px=(x,y,w=1,h=1,col=INK)=>{c.fillStyle=col;c.fillRect(Math.round(x),Math.round(y),w,h)};
function oval(cx,cy,rx,ry,col){for(let y=-ry;y<=ry;y++){const w=Math.round(rx*Math.sqrt(Math.max(0,1-(y/(ry+.5))**2)));px(cx-w,cy+y,w*2+1,1,col)}}
function sprite(rows,x,y,col=INK){rows.forEach((r,j)=>[...r].forEach((ch,i)=>ch==='#'&&px(x+i,y+j,1,1,col)))}
const POOP=['...#...','..##...','..####.','.##.##.','#######'],Z=['####','..#.','.#..','####'],HEART=['.#.#.','#####','#####','.###.','..#..'];
function body(cx,floor,now,p=pet){
  const size={baby:[7,6],child:[9,8],adult:[10,11]}[p.stage];
  const [rx,ry]=size,t=still.matches?0:now;
  const since=anim?(now-anim.start)/1000:0;
  const hop=p.run?0:anim?.kind==='happy'||(anim?.kind==='heal'&&!anim.bad&&since>2.5)||anim?.kind==='wake'||(['leave','arrive','meet'].includes(anim?.kind)||anim?.kind==='lego')?Math.abs(Math.sin(t/110))*5:p.asleep?Math.floor(t/1400)%2:Math.floor(t/500)%2;
  const cy=Math.round(floor-ry-2-hop);
  const glance=Math.floor(t/900)%11,side=p.run||p.asleep||anim?0:glance===4?1:glance===8?-1:0;
  if(p.kind==='rabbit')for(const s of[-1,1]){const h=p.stage==='baby'?3:5;oval(cx+s*(rx-4),cy-ry-h+3,2,h,INK);oval(cx+s*(rx-4),cy-ry-h+3,1,h-1,BG)}
  if(p.kind==='cat')for(const s of[-1,1])for(let i=0;i<5;i++)px(s<0?cx-rx+1:cx+rx-1-i,cy-ry-3+i,i+1,1);
  if(p.hat==='laser'){px(cx-5,cy-ry-1,11,2);px(cx-3,cy-ry-3,7,2);px(cx-1,cy-ry-2,3,1,BG);px(cx,cy-ry-6,1,3);px(cx-1,cy-ry-7,3,1)} // helmet with a sensor
  if(p.hat==='skate'){px(cx-3,cy-ry-3,7,1);px(cx-4,cy-ry-2,9,3);px(cx-9,cy-ry,5,1)} // cap
  else if(p.hat==='park'){px(cx-3,cy-ry-4,7,1);px(cx-4,cy-ry-3,9,3);px(cx-3,cy-ry-3,7,1,BG);px(cx-8,cy-ry,17,1)} // sun hat
  else if(p.hat==='beach'){px(cx-6,cy-3,13,1);px(cx-6,cy+1,13,1);px(cx+8,cy-ry-3,1,ry+4);px(cx+6,cy-ry-3,2,1)} // mask and snorkel
  else if(p.hat==='moon')for(const q of[-1,1]){px(cx+q*3,cy-ry-1,1,2);px(cx+q*3-(q<0?1:0),cy-ry-3,2,2)} // antennas
  else if(p.kind==='chick'){px(cx,cy-ry-3,1,3);px(cx-2,cy-ry-2,1,2);px(cx+2,cy-ry-2,1,2)}
  const leg=floor-cy-ry,stride=p.run?(p.air?2:Math.floor(now/90)%2+1):0;
  px(cx-5,cy+ry,3,leg-(stride===1?2:0));px(cx+3,cy+ry,3,leg-(stride===2?2:0));
  oval(cx,cy,rx,ry,INK);oval(cx,cy,rx-1,ry-1,BG);
  if(p.kind==='chick')for(const s of[-1,1])px(s<0?cx-rx-2:cx+rx,cy+1,3,3);
  if(p.kind==='cat')for(const s of[-1,1])for(const y of[2,4])px(s<0?cx-rx-1:cx+rx-1,cy+y,3,1);
  if(p.bandage>0){px(cx+1,cy-ry+1,7,4);px(cx+2,cy-ry+2,5,2,BG);px(cx+4,cy-ry+2,1,2,MID)}
  for(const c of p.cured&&(p.ward?.length||anim?.kind==='treat')?p.cured:[]){ // what the doctor has put on so far
    if(c==='cast'){px(cx+1,floor-5,7,5);px(cx+2,floor-4,5,3,BG)}
    if(c==='ice'){px(cx-6,cy-ry-3,7,4);px(cx-5,cy-ry-2,5,2,MID)}
    if(c==='plaster'){px(cx+1,cy-ry+1,7,4);px(cx+2,cy-ry+2,5,2,BG);px(cx+4,cy-ry+2,1,2,MID)}
    if(c==='stitch'){px(cx-rx+2,cy+2,5,1);for(let i=0;i<3;i++)px(cx-rx+2+i*2,cy+1,1,3)}
    if(c==='wash')for(const[a,b]of[[-5,4],[-3,5],[-4,3]])px(cx+a,cy+b,1,1,MID);
  }
  if(p.crown)sprite(['#.#.#','#####'],cx-2,cy-ry-(p.kind==='chick'?5:2));
  const ex=side*3,ey=cy-2,blink=!still.matches&&Math.floor(now/160)%22===0;
  for(const s of[-1,1]){
    const x=cx+s*4+ex-(s<0?1:0);
    if(p.asleep||blink)px(x,ey+1,2,1); else if((p.sick||p.health<45)){px(x,ey);px(x+1,ey+1);px(x,ey+2)} else px(x,ey,2,3);
  }
  if(p.temper){ // slanted brows, and steam when furious
    for(const s of[-1,1]){const x=cx+s*4+ex-(s<0?1:0);px(x+(s<0?-1:1),ey-3,2,1);px(x+(s<0?1:-1),ey-2,2,1)}
    if(p.temper===2)for(const s of[-1,1])for(let i=0;i<2;i++){const f=(t/700+i*.5)%1;px(cx+s*Math.round(rx+2+f*5),Math.round(cy-ry+3-f*7),f<.5?2:3,f<.5?2:3,MID)}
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

const SHARK=['.......#.........','......###.......#','..##########...##','.#.#############.','################.','...#########...##','......##........#'];
const friend=(x,floor,now,extra)=>body(x,floor,now+230,{kind:'chick',stage:'baby',health:100,hat:pet.place==='garden'?'skate':pet.place,happy:true,...extra});
const WINGS=[['##...##','###.###','.#####.','.##.##.'],['.#...#.','.##.##.','..###..','..#.#..']];
const butterfly=(x,y,m)=>sprite(WINGS[Math.floor(m/110)%2],x-3,y);
function bubble(x,floor,b){oval(x,floor-b+1,b+1,b,MID);oval(x,floor-b+1,b,b-1,BG)}
function board(x,y,trick,now){ // y is the ground line under the wheels
  if(trick){ // the deck spins end over end
    const a=now/70,dx=Math.cos(a),dy=Math.sin(a);
    for(let i=-7;i<=7;i++)px(x+dx*i,y-6+dy*i*.7,2,1);
    for(const q of[-4,4])px(x+dx*q-dy*2,y-6+dy*q*.7+dx*2,2,2);
    return;
  }
  px(x-7,y-3,15,1);px(x-8,y-4);px(x+8,y-4);px(x-5,y-2,2,2);px(x+4,y-2,2,2);
}
function drawGame(now){
  const g=game,f=RUN.floor,m=still.matches?0:now;
  const me={...pet,run:true,air:g.y>0||g.over,sick:g.over&&!['park','garden'].includes(g.type),stage:pet.stage==='baby'?'baby':'child'};
  px(0,0,96,66,BG);
  if(g.type==='rocks'){
    const cloud=x=>{px(x+2,12,8,1,MID);px(x,13,13,2,MID)};
    cloud(96-(g.ground*.2)%115);cloud(96-(g.ground*.2+60)%115);
    px(0,f,96,1);for(let i=0;i<9;i++)px(96-(g.ground+i*12)%108,f+3+i%2*2,3,1,MID);
    for(const o of g.items){
      if(o.h===9){px(o.x+1,f-9,2,9);px(o.x-1,f-6,2,1);px(o.x-1,f-8,1,2);px(o.x+3,f-5,2,1);px(o.x+4,f-7,1,2)}
      else{px(o.x+1,f-o.h,o.w-2,o.h);px(o.x,f-o.h+2,o.w,o.h-2);px(o.x+2,f-o.h+1,1,1,BG)}
    }
    body(RUN.x,f-Math.round(g.y),now,me);
  }
  if(g.type==='moon'){
    px(0,0,96,66,INK);
    for(let i=0;i<14;i++)px(96-(g.ground*.12+i*37)%100,4+i*17%44,1,1,Math.floor(m/400+i)%6?BG:MID);
    oval(78,12,7,7,BG);px(74,8,5,3,MID);px(78,13,5,3,MID);
    px(0,f,96,8,BG);for(let i=0;i<7;i++)px(96-(g.ground+i*16)%112,f+3+i%2*2,4,1,MID);
    for(const o of g.items){px(o.x-2,f-1,3,1,BG);px(o.x+o.w-1,f-1,3,1,BG);px(o.x,f,o.w,5,INK);px(o.x+2,f+5,o.w-4,2,INK)}
    if(g.pal){const y=f-Math.round(g.palY);bubble(44,y,9);friend(44,y,now,{run:!g.over,air:g.palY>0})}
    const y=g.over?f+6:f-Math.round(g.y);bubble(RUN.x,y,pet.stage==='baby'?9:12);body(RUN.x,y,now,me);
  }
  if(g.type==='skate'){
    for(let i=0;i<3;i++){const x=Math.round(110-(g.ground*.3+i*62)%186);for(let j=0;j<16;j++)px(x+j,f-1-Math.round(j*j/14),1,Math.round(j*j/14)+1,MID);px(x+16,f-17,12,17,MID)}
    for(let i=0;i<8;i++)px(96-(g.ground*.15+i*14)%112,8,1,10,MID);px(0,8,96,1,MID);px(0,13,96,1,MID);
    px(0,f,96,1);for(let i=0;i<7;i++)px(96-(g.ground+i*16)%112,f+3+i%2*2,5,1,MID);
    for(const o of g.items){
      const x=Math.round(o.x);
      if(o.ramp){for(let j=0;j<o.w;j++){const h=Math.round(o.h*(j+1)/o.w);px(x+j,f-h,1,h,MID);px(x+j,f-h,1,2)}px(x+o.w-1,f-o.h,1,o.h)}
      else if(o.rail){px(x,f-o.h,o.w,2);px(x+2,f-o.h,2,o.h);px(x+o.w-4,f-o.h,2,o.h)}
      else{px(x+2,f-7,1,2);px(x+1,f-5,3,2);px(x,f-3,5,2);px(x-1,f-1,7,1);px(x+1,f-4,3,1,BG)}
    }
    const skater=(k,x,who)=>{
      const y=f-Math.round(k.y);
      who(y-(k.trick?8:4));board(x,y,k.trick,now);
      if(!k.air&&k.y>0&&!k.ramp&&!g.over)for(let i=0;i<4;i++)px(x-9-i*2,y-(Math.floor(now/50)+i*2)%4); // grinding sparks
    };
    if(g.pal)skater(g.pal2,46,y=>friend(46,y,now,{run:true,air:true}));
    if(g.over){body(RUN.x,f,now,me);board(RUN.x+20,f,0,now)}
    else skater(g,RUN.x,y=>body(RUN.x,y,now,{...me,air:true}));
  }
  if(g.type==='beach'){
    px(0,14,96,52,MID);for(let i=0;i<13;i++)px(96-(g.ground+i*8)%104,14+i%2,5,1);
    for(let i=0;i<8;i++)px(96-(g.ground*.8+i*23)%100,22+i*19%40,1,1,BG);
    if(g.pal){friend(76,17,now);px(66,15,21,2)}
    for(const o of g.items){
      const y=LANES[o.lane];
      if(o.x<=96)sprite(SHARK,Math.round(o.x),y-3);
      if(o===sharkAhead(g)&&Math.floor(now/140)%2){ // the warning sits on the shark itself
        const x=Math.min(90,Math.round(o.x)-5);px(x-1,y-6,5,10,BG);sprite(['###','###','###','.#.','.#.','...','.#.','.#.'],x,y-5);
      }
    }
    body(RUN.x,Math.round(g.swimY)+8,now,{...me,stage:'baby',air:g.over});
  }
  if(g.type==='laser'){
    px(0,0,96,66,MID);px(0,0,96,13,INK);
    for(let i=0;i<9;i++)px(i*12+Math.floor(m/300)%2*6,11,6,1,BG);                         // running lights
    for(const y of LANES)for(let x=0;x<96;x+=8)px(x,y+9,4,1,INK);
    for(let i=0;i<g.lives;i++)sprite(HEART,88-i*8,3,BG);
    for(const o of g.shots)px(o.x-4,o.y,9,1,BG);
    for(const o of g.bolts){px(o.x-4,o.y-1,9,3,INK);px(o.x-3,o.y,7,1,BG)}
    for(const b of g.bots){
      const y=Math.round(b.y??LANES[b.lane]),x=Math.round(b.x);
      px(x-5,y-6,11,9);px(x-4,y-5,9,7,BG);px(x-3,y-3,3,2);px(x+2,y-3,2,2);px(x-2,y,5,1);px(x,y-8,1,2);px(x-4,y+3,3,3);px(x+2,y+3,3,3);px(x-9,y,4,2);
      if(b.x<=82&&b.aim<.45&&Math.floor(now/70)%2)px(x-12,y-1,3,4,BG);                      // about to fire
    }
    if(g.boom)for(let i=0;i<8;i++){const a=i*.785,q=(.35-g.boom.t)*34;px(g.boom.x+Math.cos(a)*q,g.boom.y+Math.sin(a)*q,2,2,i%2?BG:INK)}
    if(g.pal&&(g.pal3.out<=0||Math.floor(now/80)%2)){const y=Math.round(g.pal3.y);friend(34,y+8,now,{sick:g.pal3.out>0,happy:g.pal3.out<=0});px(41,y,6,2);px(41,y+2,2,2)}
    if(g.safe<=0||g.over||Math.floor(now/80)%2){
      const y=Math.round(g.swimY);body(RUN.x,y+8,now,{...me,stage:'baby',run:false,air:false,happy:!g.over});
      px(RUN.x+7,y,6,2);px(RUN.x+7,y+2,2,2);px(RUN.x+12,y,1,1,BG);
    }
  }
  if(g.type==='bricks'){
    const X=54,Y=5;
    px(X-2,Y,1,ROWS*4+1);px(X+COLS*4+1,Y,1,ROWS*4+1);px(X-2,Y+ROWS*4+1,COLS*4+4,1);
    for(let j=0;j<ROWS;j++)for(let i=0;i<COLS;i++){const c=g.board[j][i];if(c==='.')px(X+i*4+2,Y+j*4+2,1,1,MID);else brick(X+i*4,Y+j*4,4,c)}
    if(g.piece){
      const p=g.piece;let y=p.y;while(fits(g,p.cells,p.x,y+1))y++;
      for(const[a,b]of p.cells)if(y+b>=0)px(X+(p.x+a)*4+1,Y+(y+b)*4+1,2,2,MID); // where it will land
      for(const[a,b]of p.cells)if(p.y+b>=0)brick(X+(p.x+a)*4,Y+(p.y+b)*4,4,p.tone);
    }
    px(0,Y+ROWS*4+1,X-2,1);
    [[4,'#'],[9,'o'],[38,'+'],[43,'#']].forEach(([x,c])=>brick(x,Y+ROWS*4-3,4,c));
    body(25,Y+ROWS*4+1,now,{...me,run:false,air:false,sick:false,happy:true});
  }
  if(g.type==='garden'){
    for(let i=0;i<12;i++){px(i*8+3,f-13,2,13,MID)}px(0,f-10,96,1,MID);px(0,f-5,96,1,MID); // fence
    drawSlide(66,f);drawBench(4,f);
    px(0,f,96,1);
    const b=g.ball,x=Math.round(b.x),y=Math.round(b.y);
    px(x-3,f+3,7,1,MID); // the shadow shows where the ball will land
    if(g.pal)friend(Math.round(g.palX),f,now,{run:!g.over});
    body(Math.round(g.x),f,now,{...me,run:g.dir!==0&&!g.over,air:false,happy:!g.over});
    oval(x,y,3,3,INK);oval(x,y,2,2,BG);px(x-1,y-1,2,2);
  }
  if(g.type==='park'){
    for(const x of[14,80]){px(x-1,30,3,28);oval(x,20,11,10,INK);oval(x,20,10,9,MID);px(x-4,16,2,1);px(x+3,21,2,1)}
    px(0,f,96,1);for(let i=0;i<12;i++){px(3+i*8,f-2,1,2);px(5+i*8,f-1)}
    if(g.pal)friend(Math.round(g.palX),f,now,{run:!g.over});
    body(Math.round(g.x),f,now,{...me,run:g.dir!==0&&!g.over,happy:true});
    for(const o of g.items)butterfly(Math.round(o.x),Math.round(o.y),m+o.at*20);
    px(24,4,Math.max(0,Math.round(48*g.time/25)),2);
  }
  if(g.over&&!['park','beach','garden','bricks','laser'].includes(g.type)){const y=g.type==='moon'?BG:INK;px(RUN.x+12,f-22,2,2,y);px(RUN.x+16,f-17,1,1,y);px(RUN.x-11,f-21,2,2,y)}
  if(['moon','skate','laser'].includes(g.type))px(2,2,String(g.score).length*4+3,9,BG);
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
// One brick: dark, mid or light, each with an outline so the pile reads as separate bricks.
function brick(x,y,size,tone){
  px(x,y,size,size,tone==='+'?MID:INK);
  if(size>2&&tone!=='#')px(x+1,y+1,size-2,size-2,tone==='+'?INK:BG);
  if(size>2&&tone==='#')px(x+1,y+1,1,1,MID);
  if(size===2&&tone==='o')px(x,y,1,1,BG);
}
function drawBuilt({rows},x,floor,end=floor){rows.forEach((row,j)=>floor-(rows.length-j)*2<end&&[...row].forEach((c,i)=>{if(c!=='.')brick(x+i*2,floor-(rows.length-j)*2,2,c)}))}
function drawLego(kind,s,floor){
  if(kind==='tidy')anim.lego.forEach((l,i)=>{
    const f=Math.max(0,Math.min(1,(s-.3-i*.8)/.9));
    if(f<1)drawBuilt(l,Math.round(SPOTS[i]+(44-SPOTS[i])*f),Math.round(floor-Math.sin(f*Math.PI)*12+f*l.rows.length*2),floor);
  });
  else if(!['eat','heal','clean'].includes(kind))pet.lego.forEach((l,i)=>drawBuilt(l,SPOTS[i],floor));
  if(kind==='lego'){const x=SPOTS[pet.lego.length-1]+8;[[-9,9],[9,14],[0,6]].forEach(([a,b],i)=>spark(x+a,b,(Math.floor(s*8)+i)%2))}
}
function drawSlide(x,f){
  px(x,f-20,2,20);px(x+6,f-20,2,20);for(let i=0;i<4;i++)px(x,f-4-i*4,8,1); // ladder
  px(x-1,f-21,10,2);
  for(let i=0;i<17;i++){px(x+8+i,f-19+i,1,2);px(x+8+i,f-17+i,1,2,MID)}
}
function drawBench(x,f){px(x,f-9,14,2);px(x,f-5,14,2);px(x+1,f-9,1,9);px(x+12,f-9,1,9)}
function drawAmbulance(x,f,now){
  px(x+8,f-19,20,16);px(x+9,f-18,18,14,BG);        // back
  px(x,f-12,9,9);px(x+1,f-11,8,7,BG);px(x+2,f-10,4,3,MID); // cab
  px(x+17,f-15,3,9);px(x+14,f-12,9,3);              // cross
  px(x+8,f-6,20,1,MID);
  for(const w of[4,22]){oval(x+w,f-3,3,3,INK);px(x+w,f-3,1,1,BG)}
  px(x+11,f-21,5,2,Math.floor(now/140)%2?INK:MID);
  if(Math.floor(now/140)%2){px(x+8,f-23,2,1);px(x+17,f-23,2,1);px(x+13,f-24,1,2)}
}
function drawHospital(f){
  px(0,24,64,1,MID);
  px(4,4,11,11);px(5,5,9,9,BG);px(9,6,1,7);px(8,6,3,7);px(6,8,7,3);  // sign
  px(22,5,12,10,MID);px(23,6,10,8,BG);px(27,6,1,8,MID);px(23,9,10,1,MID); // window
  px(59,8,1,30);px(56,8,4,1);px(55,9,4,7);px(56,10,2,3,BG);           // drip
}
function drawBed(f){px(28,f-7,29,4);px(29,f-6,27,2,BG);px(56,f-13,2,13);px(28,f-3,2,3);px(48,f-6,8,1,MID)}
// The doctor's hand brings the tool in from the left.
function drawTool(tool,x,y,s){
  px(x-14,y-1,9,5);px(x-14,y,8,3,BG);px(x-6,y-2,4,7);px(x-5,y-1,2,5,BG); // glove
  if(tool==='cast'){px(x-2,y-2,8,6);px(x-1,y-1,6,4,BG);px(x+1,y-1,1,4,MID);px(x+3,y-1,1,4,MID)}
  if(tool==='wash'){px(x-2,y-3,5,8);px(x-1,y-1,3,5,MID);px(x-1,y-5,4,2);if(Math.floor(s*8)%2)for(const[a,b]of[[4,-5],[6,-3],[6,-7]])px(x+a,y+b)}
  if(tool==='ice'){px(x-2,y-2,7,7);px(x-1,y-1,5,5,BG);px(x,y);px(x+2,y+2);px(x+2,y,1,1,MID)}
  if(tool==='stitch'){px(x-2,y+1,8,1);px(x+5,y);const w=Math.floor(s*6)%2;for(let i=0;i<4;i++)px(x-2-i,y+3+(i+w)%2,1,1)}
  if(tool==='plaster'){px(x-2,y-1,9,5);px(x-1,y,7,3,BG);px(x+1,y,3,3,MID)}
  if(tool==='oxygen'){px(x-2,y-2,6,7);px(x-1,y-1,4,5,BG);px(x+4,y,1,3);if(Math.floor(s*5)%2)for(const b of[-1,1,3])px(x+6,y+b,2,1,MID)}
}
// A blinking arrow and mark show where it hurts now.
const SORE={leg:[4,-3],scrape:[-5,-5],bump:[-4,-19],bite:[-9,-9],cut:[5,-16],air:[0,-6]};
// The rooms at home are drawn in the mid tone, so whatever happens in front stays clear.
const frame=(x,y,w,h,fill=BG)=>{px(x,y,w,h,MID);px(x+1,y+1,w-2,h-2,fill)};
function drawLiving(f,m){
  frame(5,5,15,11);for(let i=0;i<4;i++)px(8+i,13-i,9-i*2,1,MID);px(15,7,2,2,MID);       // picture
  frame(27,4,9,9);px(31,6,1,3,MID);px(31,8,3,1,MID);px(31,14,1,Math.floor(m/500)%2?4:3,MID);px(30,17,3,2,MID); // clock
  px(50,13,9,1,MID);for(let i=0;i<5;i++)px(50-(i>2?1:0),8+i,9+(i>2?2:0),1,MID);px(54,14,1,f-14,MID);px(51,f-1,7,1,MID); // lamp
  frame(12,22,34,11);px(28,23,1,9,MID);frame(9,26,6,11);frame(43,26,6,11);frame(14,31,30,5);px(10,f-1,3,1,MID);px(45,f-1,3,1,MID); // sofa
  px(18,f+2,28,1,MID);px(16,f+4,32,1,MID);                                              // rug
}
function drawKitchen(f,m){
  frame(3,9,13,29);px(3,19,13,1,MID);px(13,13,1,4,MID);px(13,22,1,5,MID);px(6,12,2,2,MID);      // fridge
  frame(19,5,20,9);px(29,5,1,9,MID);px(27,9,1,2,MID);px(31,9,1,2,MID);                          // cupboard
  px(18,25,44,2,MID);frame(19,26,22,12);px(30,27,1,10,MID);px(28,30,1,3,MID);px(32,30,1,3,MID); // counter
  frame(41,26,20,12);frame(44,30,14,6);for(let i=0;i<4;i++)px(44+i*4,28,2,1,MID);               // oven
  frame(46,19,10,6);px(44,20,2,1,MID);px(56,20,2,1,MID);px(46,18,10,1,MID);                     // pot
  for(let i=0;i<3;i++){const u=(m/900+i/3)%1;px(48+i*3+Math.round(Math.sin(u*6)),16-u*9,1,2,MID)}
  px(23,20,1,5,MID);px(21,20,2,1,MID);px(21,21,1,1,MID);                                         // tap
}
function drawBath(f){
  for(let y=20;y<f;y+=6)px(0,y,64,1,MID);for(let y=20,k=0;y<f;y+=6,k++)for(let x=k%2*5;x<64;x+=10)px(x,y,1,Math.min(6,f-y),MID);
  frame(8,4,13,13);px(11,7,1,4,MID);px(13,6,1,3,MID);                                            // mirror
}
// Bedtime: it hops on the bed, lies down, puts out the lamp and pulls up the blanket.
function drawBedroom(f,dark,m){
  px(3,3,18,14);px(4,4,16,12,dark?INK:BG);oval(11,10,4,4,BG);oval(13,9,3,4,dark?INK:BG);                  // window
  if(dark)[[6,6],[17,6],[17,13]].forEach(([x,y],i)=>{if(Math.floor(m/700)%3!==i)px(x,y,1,1,BG)});else{oval(11,10,4,4,MID)}
  px(10,31,45,5);px(11,32,43,3,BG);px(10,36,2,2);px(53,36,2,2);px(54,22,2,16);                              // bed
  px(45,28,9,3);px(46,28,7,2,BG);                                                                            // pillow
  px(57,31,7,7);px(58,32,5,5,MID);px(60,34,1,1);px(60,27,1,4);px(57,22,7,5);if(!dark)px(58,23,5,3,BG);       // lamp
  if(!dark)for(const[x,y]of[[60,18],[55,19],[60,16]])px(x,y,1,1,INK);
}
function drawSleeper(s,now,asleep){ // s runs 0 to 4.2, then stays there
  const p=pet,[rx,ry]={baby:[7,6],child:[9,8],adult:[10,11]}[p.stage],X=35,Y=31-rx;
  if(s<1.1){const f=ease(s/.6),h=ease((s-.6)/.4);body(Math.round(22+13*Math.max(f*.4,h)),Math.round(38-7*h-Math.sin(h*Math.PI)*8),now,{...p,asleep:false});return}
  c.save();c.translate(X,Y);c.rotate(Math.PI/2);body(0,ry+2,now,{...p,asleep:asleep||s>2.6});c.restore();
  const pull=ease((s-2.4)/1.1),end=Math.round(12+(X-5-12)*pull);
  if(pull>0)for(let x=12;x<=end;x++){
    const d=(x-X)/(ry+3),top=d*d<1?Math.round(Math.min(28,Y-(rx+1)*Math.sqrt(1-d*d))):28;
    px(x,top,1,1);px(x,top+1,1,34-top,x%6<2?MID:BG);if(x===end||x===12)px(x,top,1,35-top);
  }
}
function drawPlace(place,m){
  const f=38;
  if(place==='moon'){
    px(0,0,64,44,INK);
    [[5,6],[14,15],[24,4],[38,9],[59,20],[8,26],[47,3],[60,5]].forEach(([x,y],i)=>px(x,y,1,1,Math.floor(m/500+i)%5?BG:MID));
    oval(50,11,5,5,BG);px(47,9,4,2,MID);px(50,12,4,2,MID);
    px(0,f-1,64,8,BG);[[4,41,6],[24,42,8],[48,41,9]].forEach(([x,y,w])=>px(x,y,w,1,MID));
    return;
  }
  if(place==='laser'){
    px(0,0,64,f,MID);px(0,0,64,5);for(let i=0;i<7;i++)px(i*10+Math.floor(m/300)%2*5,3,4,1,BG);
    const k=Math.floor(m/260)%4;for(let i=0;i<30;i++)px(k<2?4+i:58-i,8+(k%2?Math.round(i*.5):Math.round(18-i*.5)),1,1,BG); // sweeping beams
    px(1,f-15,11,15);px(2,f-14,9,13,BG);px(2,f-8,9,1);                                   // barriers
    px(53,f-11,10,11);px(54,f-10,8,9,BG);px(54,f-6,8,1);
    oval(48,14,5,5,INK);oval(48,14,3,3,BG);px(47,13,3,3);                                 // target
    return;
  }
  if(place==='garden'){
    oval(8,8,4,4,INK);oval(8,8,3,3,BG);
    for(let x=1;x<64;x+=6)px(x,f-12,2,12,MID);px(0,f-9,64,1,MID);px(0,f-4,64,1,MID);
    drawSlide(38,f);drawBench(2,f);
    return;
  }
  if(place==='skate'){
    for(let x=2;x<64;x+=9)px(x,5,1,12,MID);px(0,5,64,1,MID);px(0,11,64,1,MID);
    for(let j=0;j<18;j++){const h=Math.round(j*j/17);px(46+j,f-1-h,1,h+1,MID);px(46+j,f-1-h)}
    px(2,f-8,18,2);px(4,f-8,2,8);px(16,f-8,2,8);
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
let lastDraw=0;
function draw(now){
  requestAnimationFrame(draw); // first, so one bad frame cannot freeze the pet
  const dt=Math.min(.04,Math.max(0,(now-lastDraw)/1000));lastDraw=now;
  if(anim&&now>anim.until){const a=anim;anim=null;a.then?.();render();if(queued&&!busy()){const k=queued;queued=null;press(k)}}
  runGame(dt);
  const lcd=$('lcd'),wide=game?96:64;
  if(lcd.width!==wide){lcd.width=wide;lcd.height=game?66:44}
  if(game){drawGame(now);return}
  const p=pet,floor=38,m=still.matches?0:now,kind=anim?.kind,s=anim?(now-anim.start)/1000:0;
  px(0,0,64,44,BG);
  const bedded=p.asleep&&kind!=='heal',dark=p.asleep&&!(kind==='bed'&&s<2);
  if(bedded&&alive())drawBedroom(floor,dark,m);
  // Hungry, it waits in the kitchen.
  const home=!p.place&&!p.ward.length&&kind!=='treat'&&!bedded&&!['choose','gone'].includes(p.stage);
  const kitchen=home&&alive()&&(cook||kind==='eat'||kind==='refuse'||((!kind||kind==='no')&&need()==='hungry'));
  if(home)kind==='toilet'?drawBath(floor):kitchen?drawKitchen(floor,m):drawLiving(floor,m);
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
    // A small stone with a flower, and the pet floating above with a halo.
    px(7,27,13,11);px(8,25,11,2);px(9,24,9,1);px(8,27,11,10,BG);px(9,25,9,2,BG);sprite(HEART,11,28);
    px(24,35,1,3);px(25,36);sprite(['##.##','#...#','.#.#.','##.##'],22,31);
    const y=(p.was==='adult'?37:34)+Math.round(Math.sin(m/700)*2),size={baby:6,child:8,adult:11}[p.was]||8;
    for(const q of[-1,1])for(let i=0;i<4;i++)px(q<0?44-size-6+i:44+size+3-i,y-size-6+i,4,2,MID);
    body(44,y,now,{...p,stage:p.was||'child',sick:false,health:100,asleep:true});
    const top=y-size*2-(p.kind==='rabbit'?10:9);px(40,top,9,1);px(39,top+1,1,1);px(49,top+1,1,1);px(40,top+2,9,1);
  }else{
    const ward=p.ward.length>0||kind==='treat';
    if(ward)drawHospital(floor);
    else if(p.place)drawPlace(p.place,m);
    else if(kind==='clean'&&s<1.7)drawDirt(anim.dirt,-4+76*ease(s/1.7));
    else drawDirt(p.dirt);
    if(!p.place&&kind!=='toilet'&&!ward&&!bedded&&!kitchen)drawLego(kind,s,floor);
    const ill=kind==='heal'?(anim.bad?s>1:s<2.2):kind==='ambulance'||(ward&&kind!=='treat')||p.sick;
    let x=game||p.asleep||anim?32:32+Math.round(Math.sin(m/2600)*9);
    if(kind==='heal'){x=22;if(s>1&&s<1.5)x+=Math.floor(m/45)%2?1:-1}
    else if(ill&&!p.asleep&&Math.floor(m/1000)%3===0)x+=Math.floor(m/80)%2;
    if(kind==='no'&&!p.asleep)x+=Math.round(Math.sin(s*22)*3);
    if(kind==='tidy')x=22;
    if(cook)x=27;
    if(kind==='refuse')x=40+(s<2?Math.round(Math.sin(s*20)*3):0);
    let ground=floor;
    if(kind==='toilet'){
      const on=ease((s-.3)/.6)-ease((s-2.9)/.6);
      x=14+Math.round(28*on);ground=floor-Math.round(on===1?8:on>.05?8*on+5*Math.sin(on*Math.PI):0);
      if(s>1.3&&s<2.2)x+=Math.floor(m/60)%2;
      px(53,15,8,17);px(54,16,6,15,BG);px(55,18,2,1);px(52,14,10,2); // tank
    }
    if(kind==='leave')x=32+Math.round(48*ease(s/1.3));
    if(kind==='arrive')x=-16+Math.round(48*ease(s/1.3));
    const deck=p.place==='skate';if(deck)ground=floor-4;
    const pal=p.friend&&kind!=='arrive';
    let hidden=false;
    if(kind==='ambulance'){x=14+Math.round(24*ease((s-1.3)/.7));hidden=s>2}
    if(ward){x=43+(kind==='no'?Math.round(Math.sin(s*22)*3):0);ground=floor-7;drawBed(floor)}
    if(pal){
      if(!kind||kind==='happy'||kind==='no')x=20+Math.round(Math.sin(m/1300)*2);
      if(kind==='meet')x=20;
      if(kind==='eat')x=30;
      let mx=47;const my=deck?floor-4:floor;
      if(kind==='meet')mx=74-Math.round(27*ease(s/1.2));
      if(kind==='eat')mx=54;
      if(p.place==='moon'){oval(mx,my-9,11,10,MID);oval(mx,my-9,10,9,BG)}
      friend(mx,my,now);if(deck)board(mx,floor,0,now);
      if(kind==='meet'&&s>1.2)for(let i=0;i<2;i++)sprite(HEART,31+i*3,16-((s*.6+i*.5)%1)*14,p.place==='moon'?BG:INK);
    }
    if(deck&&kind!=='ambulance')board(x,floor,0,now);
    if(p.place==='moon'&&!hidden){const b={baby:9,child:12,adult:15}[p.stage];oval(x,ground-b+1,b+1,b,MID);oval(x,ground-b+1,b,b-1,BG)}
    const mad=!ill&&(!kind||kind==='no')?temper():kind==='refuse'?2:0;
    if(bedded)drawSleeper(kind==='bed'?s:9,now,kind!=='bed');
    else if(!hidden&&(kind!=='grow'||Math.floor(s*8)%2||s>1.4))body(x+(mad===2?Math.floor(m/70)%2:0),ground,now,{...p,temper:mad,sick:ill,happy:kind==='treat',cured:kind==='cure'&&s>1.1?[...p.cured,anim.tool]:p.cured});
    if(kind==='ambulance')drawAmbulance(Math.round(s<2.2?66-38*ease(s/1.2):28-64*ease((s-2.2)/1.4)),floor,now);
    if(ward&&kind!=='treat'&&p.ward.length&&Math.floor(m/350)%2&&!(kind==='cure'&&s>1.1)){const[a,b]=SORE[p.ward[0]],k={baby:.75,child:1,adult:1.25}[p.stage],y=Math.round(ground+b*k);px(18,y,6,2);for(let i=0;i<4;i++)px(24+i,y-3+i,1,8-i*2);spark(Math.round(43+a*k),y,true)}
    if(kind==='cure'){const[a,b]=SORE[p.ward[0]],reach=ease(s/.7)-ease((s-1.3)/.5);drawTool(anim.tool,Math.round(-10+(43+a-8+10)*reach),Math.round(ground+b),s)}
    if(kind==='treat')for(let i=0;i<3;i++)sprite(HEART,[8,20,30][i],24-((s*.6+i*.33)%1)*16);
    if(kind==='tidy'){ // the toy box stands in front
      px(42,floor-10,21,10);px(43,floor-9,19,8,MID);px(41,floor-11,23,2);px(50,floor-7,5,2);
      if(s>2.6)[[40,20],[52,18],[62,22]].forEach(([a,b],i)=>spark(a,b,(Math.floor(s*8)+i)%2));
    }
    if(kind==='toilet'){ // the bowl hides the pet's feet
      px(33,30,21,2);px(35,32,17,3);px(36,32,15,2,BG);px(38,35,11,3);px(39,34,9,3,BG);
      if(s>2.6&&s<3.6)for(let i=0;i<6;i++){const a=s*9+i*1.05;px(43+Math.cos(a)*8,27+Math.sin(a)*2-(s-2.6)*3,2,1,MID)}
      if(s>3.4)[[5,18],[24,14],[27,26],[4,28]].forEach(([a,b],i)=>spark(a,b,(Math.floor(m/130)+i)%2));
    }
    if(!p.place&&!ward)for(let i=0;i<p.poop;i++)sprite(POOP,[2,55,10,47][i],floor-5);
    if(bedded&&!(kind==='bed'&&s<3.4)){const k=Math.floor(m/600)%3;for(let i=0;i<=k;i++)sprite(Z,46+i*6,13-i*5)}
    if(cook){ // ingredients fall into the pot, then it boils
      const f=(now-cook.at)/450;
      if(cook.used&&f<1){const y=Math.round(1+f*f*15);px(49,y,4,4);px(50,y+1,2,2,BG)}
      if(cook.used)px(47,20,8,2,INK);
      if(kind==='cook'){
        const j=Math.floor(m/90)%2;px(46,17-j,10,1);px(50,16-j,2,1);
        for(let i=0;i<4;i++){const u=(s*1.4+i/4)%1;px(46+i*3+Math.round(Math.sin(u*7)*1.5),14-u*12,2,2,i%2?INK:MID)}
        for(let i=0;i<4;i++)px(46+i*3,25-(Math.floor(m/110)+i)%2,1,2);
      }
    }
    if(kind==='refuse'){ // the plate is pushed away
      const art=DISHES[anim.dish].art,away=ease((s-1.9)/.8);sprite(art,Math.round(11-30*away),floor-art.length);
      if(s<1.9&&Math.floor(s*4)%2===0)for(let i=0;i<9;i++){px(12+i,floor-19+i,2,1);px(20-i,floor-19+i,2,1)}
    }
    if(kind==='eat'){
      const drop=Math.min(1,s/.5),bites=Math.max(0,Math.floor((s-.6)/.2)),food=DISHES[anim.dish||p.dish||'pizza'].art;
      sprite(food.slice(bites),9,2+drop*drop*(floor-2-food.length)+bites);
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
  if(dark&&p.stage!=='gone'){c.fillStyle='rgba(38,48,28,.38)';c.fillRect(0,0,64,44)}
}

$('actions').addEventListener('click',e=>{if(!(game&&e.detail))press(e.target.closest('button')?.dataset.act)});
// Games react on press, not release: the buttons, the screen, or the arrow keys.
$('actions').addEventListener('pointerdown',e=>{const k=e.target.closest('button')?.dataset.act;if(game&&k)control(k)});
$('lcd').addEventListener('pointerdown',e=>{
  if(!game){poke();return}
  const b=$('lcd').getBoundingClientRect(),x=(e.clientX-b.left)/b.width*96,y=(e.clientY-b.top)/b.height*66;
  if(game.type==='bricks')control('turn');
  else if(game.type==='laser')control(x>46||game.over?'fire':y<game.swimY?'up':'down');
  else if(game.over||!['park','beach','garden'].includes(game.type))control(game.type==='skate'&&game.air?'trick':'jump');
  else if(game.type!=='beach')game.target=x;
  else control(y<game.swimY?'up':'down');
});
addEventListener('keydown',e=>{
  if(!game||(e.repeat&&!(game.type==='bricks'&&['ArrowLeft','ArrowRight'].includes(e.code))))return;
  const jumping=['rocks','moon','skate'].includes(game.type),j=game.type==='skate'&&game.air&&!game.over?'trick':'jump';
  const k=game.type==='laser'?{ArrowUp:'up',ArrowDown:'down',Space:'fire',ArrowRight:'fire'}[e.code]:game.type==='bricks'?{ArrowLeft:'left',ArrowRight:'right',ArrowUp:'turn',ArrowDown:'drop',Space:'drop'}[e.code]:jumping?{Space:j,ArrowUp:'jump',ArrowDown:'trick'}[e.code]:{ArrowLeft:'left',ArrowRight:'right',ArrowUp:'up',ArrowDown:'down'}[e.code];
  if(k&&buttons().some(([b])=>b===k)){e.preventDefault();control(k)}
});
for(const b of document.querySelectorAll('.lang'))b.onclick=()=>{prefs.lang=prefs.lang==='he'?'en':'he';save();render()};
$('voice').onclick=()=>{ // each press moves to the next voice and lets you hear it
  const all=voiceModes();prefs.voice=all[(all.indexOf(voiceMode())+1)%all.length];tts?.cancel();
  if(voiceMode()!=='text'&&alive()&&!pet.asleep&&!game){flash('sample',2.5);$('say').textContent=''}
  save();render();
};
$('sound').onclick=()=>{prefs.sound=!prefs.sound;beep(600,800);save();render()};
// The new pet is made in three steps: five traits, a favourite dish and a voice.
let picked=[],pickedDish='';
const makeStep=()=>!pet.traits.length?'traits':!pet.dish?'dish':'voice';
function renderTraits(){
  const t=T[prefs.lang],box=$('traitList'),at=makeStep(),keys=at==='traits'?Object.keys(TRAITS):at==='dish'?Object.keys(DISHES):voiceModes();
  $('traitsQ').textContent=at==='traits'?t.pick(picked.length):at==='dish'?t.pickDish:t.pickVoice;$('traitsAny').textContent=t.surprise;
  $('traitsOk').textContent=at==='traits'?(picked.length<PICKS?t.more(PICKS-picked.length):t.traitsOk):at==='dish'?(pickedDish?t.dishOk:t.pickOne):t.voiceOk;
  if(box.dataset.keys!==keys.join()){box.dataset.keys=keys.join();box.replaceChildren(...keys.map(k=>{const b=document.createElement('button');b.type='button';b.dataset.pick=k;return b}))}
  for(const b of box.children){
    const k=b.dataset.pick;
    b.textContent=at==='traits'?TRAITS[k][prefs.lang][0]:at==='dish'?dishName(k,prefs.lang):voiceLabel(t,k);
    b.setAttribute('aria-pressed',at==='traits'?picked.includes(k):k===(at==='dish'?pickedDish:voiceMode()));
  }
}
function tryVoice(k){prefs.voice=k;tts?.cancel();speak(T[prefs.lang].sample,'sample');save()}
$('traits').addEventListener('cancel',e=>e.preventDefault());
$('traitList').addEventListener('click',e=>{ // a sixth trait replaces the first
  const k=e.target.closest('button')?.dataset.pick,at=makeStep();if(!k)return;
  if(at==='voice')tryVoice(k);
  else{
    if(at==='dish')pickedDish=k;
    else if(picked.includes(k))picked=picked.filter(x=>x!==k);
    else{picked.push(k);if(picked.length>PICKS)picked.shift()}
    beep(620);
  }
  render();renderTraits();
});
$('traitsAny').addEventListener('click',()=>{
  const mix=a=>a.map(k=>[Math.random(),k]).sort((a,b)=>a[0]-b[0]).map(x=>x[1]),at=makeStep();
  if(at==='voice')tryVoice(mix(voiceModes().filter(k=>k!=='text'&&k!==voiceMode()))[0]);
  else{if(at==='dish')pickedDish=mix(Object.keys(DISHES))[0];else picked=mix(Object.keys(TRAITS)).slice(0,PICKS);beep(500,700,900)}
  render();renderTraits();
});
$('traitsOk').addEventListener('click',()=>{
  const at=makeStep();
  if(at==='traits'?picked.length<PICKS:at==='dish'&&!pickedDish){beep(220,180);return}
  if(at==='traits')pet.traits=[...picked];
  else if(at==='dish')pet.dish=pickedDish;
  else{prefs.voice=voiceMode();pet.voiced=true;$('traits').close();if(alive())react('idle',5)}
  beep(520,780);save();render();
});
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
  const n=alive()&&!pet.asleep&&!game&&!busy()&&!cook?need():'idle';
  if(n==='idle'){if(!game&&!busy())lastNeed=n;return}
  if(n===lastNeed&&Date.now()-lastCall<REMIND)return;
  lastNeed=n;lastCall=Date.now();
  if(!document.hidden){beep(...(temper()===2?[400,0,400,0,300]:[880,0,880]));navigator.vibrate?.([120,80,120]);return}
  if(window.Notification?.permission==='granted')navigator.serviceWorker?.ready.then(r=>r.showNotification(pet.name||T[prefs.lang].title,{body:rant(n,prefs.lang)||(typeof T[prefs.lang][n]==='function'?T[prefs.lang][n]():T[prefs.lang][n]),icon:'icon-192.png',tag:'need',renotify:true,vibrate:[120,80,120],lang:prefs.lang,dir:prefs.lang==='he'?'rtl':'ltr'})).catch(()=>{});
}
$('alerts').onclick=async()=>{await Notification.requestPermission();render()};
// A hidden page keeps time but does not save, so it never overwrites the open one.
const tick=()=>{advance();announce();if(document.hidden)return;save();render()};
document.addEventListener('visibilitychange',()=>{if(!document.hidden){load();tick()}});
load();
// ?lang=en (the English link) or ?lang=he picks the language once; after that the button decides.
const asked=new URLSearchParams(location.search).get('lang');
if(Object.hasOwn(T,asked??'')){prefs.lang=asked;const u=new URL(location.href);u.searchParams.delete('lang');history.replaceState(null,'',u)}
advance();save();render();setInterval(tick,1000);requestAnimationFrame(draw);
