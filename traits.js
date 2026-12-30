'use strict';
// Fifteen traits; the player picks five. Each says something of its own in these situations:
// wait (a wish goes unanswered), fun, bad (sad, ill or lost), idle. What it says after being fed,
// cleaned up for or healed is in THANKS, so the words fit what was really done.
const TRAITS={
  short:{he:['קצר רוח',{wait:'נו! אני סופר עד שלוש!',fun:'יאללה, עוד סיבוב! מהר!',bad:'אוף! עצבים!',idle:'מה עכשיו? מה עכשיו? מה עכשיו?'}],
    en:['Short-tempered',{wait:'Come on! I’m counting to three!',fun:'Again! Quickly!',bad:'Argh! So annoying!',idle:'What now? What now? What now?'}]},
  funny:{he:['מצחיק',{wait:'דפקתי בדלת. מי שם? אף אחד, כי שכחת ממני.',fun:'חחח! נפלתי מצחוק ואין לי ידיים!',bad:'זה היה מצחיק, רק בלי הצחוק.',idle:'למה הפיקסל חצה את המסך? כי הוא היה בקצה.'}],
    en:['Funny',{wait:'Knock knock. Who’s there? Not you, apparently.',fun:'Haha! I fell over laughing!',bad:'That was funny, minus the funny.',idle:'Why did the pixel cross the screen? It was on edge.'}]},
  drama:{he:['דרמטי',{wait:'זהו. ככה זה נגמר. לבד. בחושך.',fun:'זה הרגע הכי גדול בתולדות העולם!',bad:'סוף העולם הגיע!',idle:'השקט הזה... הוא הורג אותי.'}],
    en:['Dramatic',{wait:'So this is how it ends. Alone. In the dark.',fun:'This is the greatest moment in history!',bad:'It’s the end of the world!',idle:'This silence... it’s killing me.'}]},
  greedy:{he:['רעבתן',{wait:'ובינתיים, אולי איזה חטיף?',fun:'כיף! זה פותח את התיאבון!',bad:'רק עוגה תעזור לי עכשיו.',idle:'אני לא רעב. אבל אני יכול לאכול.'}],
    en:['Greedy',{wait:'And meanwhile, maybe a snack?',fun:'So fun! It works up an appetite!',bad:'Only cake can help me now.',idle:'I’m not hungry. But I could eat.'}]},
  lazy:{he:['עצלן',{wait:'הייתי מתעצבן, אבל אין לי כוח.',fun:'כיף! אפשר לשחק בשכיבה?',bad:'ידעתי שלא היה כדאי לקום.',idle:'אני לא עושה כלום, וזה הולך לי מצוין.'}],
    en:['Lazy',{wait:'I’d get angry, but I can’t be bothered.',fun:'Fun! Can we play lying down?',bad:'I knew I shouldn’t have got up.',idle:'I’m doing nothing, and doing it well.'}]},
  curious:{he:['סקרן',{wait:'מעניין כמה זמן אפשר לחכות. בוא לא נבדוק.',fun:'מה זה? ומה זה? ומה זה שם?',bad:'מעניין... למה זה כואב?',idle:'מה יש מאחורי המסך?'}],
    en:['Curious',{wait:'I wonder how long I can wait. Let’s not find out.',fun:'What’s this? And this? And that?',bad:'Interesting... why does that hurt?',idle:'What’s behind the screen?'}]},
  shy:{he:['ביישן',{wait:'אמ... סליחה... אם זה לא מפריע...',fun:'כיף לי. רק אל תסתכל עליי.',bad:'אפשר להתחבא רגע?',idle:'אה... שלום.'}],
    en:['Shy',{wait:'Um... sorry... if it’s no bother...',fun:'I’m having fun. Just don’t look at me.',bad:'Can I hide for a moment?',idle:'Oh... hello.'}]},
  cheeky:{he:['חצוף',{wait:'הטלפון ביד שלך, ועדיין לא עשית כלום.',fun:'ראית את זה? תלמד ממני.',bad:'זה באשמתך, שתדע.',idle:'אתה תמיד מסתכל ככה על אנשים?'}],
    en:['Cheeky',{wait:'The phone is in your hand and still nothing.',fun:'Did you see that? Learn from me.',bad:'This is your fault, just so you know.',idle:'Do you always stare at people like that?'}]},
  loving:{he:['אוהב',{wait:'אני יודע שתבוא. אני מחכה לך.',fun:'הכי כיף לי כשאנחנו ביחד!',bad:'אפשר חיבוק?',idle:'טוב לי שאתה פה.'}],
    en:['Loving',{wait:'I know you’ll come. I’m waiting for you.',fun:'It’s the most fun when we’re together!',bad:'Can I have a hug?',idle:'I’m glad you’re here.'}]},
  scared:{he:['פחדן',{wait:'אתה עדיין שם? נכון שאתה שם?!',fun:'כיף! מפחיד! כיף! מפחיד!',bad:'אמא!!!',idle:'שמעת את זה? מה זה היה?'}],
    en:['Scared',{wait:'Are you still there? You are, right?!',fun:'Fun! Scary! Fun! Scary!',bad:'Mummy!!!',idle:'Did you hear that? What was that?'}]},
  brave:{he:['אמיץ',{wait:'אני אחזיק מעמד. אבל לא לנצח.',fun:'עוד! יותר גבוה! יותר מהר!',bad:'זו רק שריטה. קמים וממשיכים.',idle:'איפה פה הדרקונים?'}],
    en:['Brave',{wait:'I’ll hold on. But not forever.',fun:'More! Higher! Faster!',bad:'Just a scratch. Up we get.',idle:'Where are the dragons?'}]},
  spoiled:{he:['מפונק',{wait:'במלון זה לא היה קורה.',fun:'סוף סוף משהו ברמה שלי.',bad:'אני רוצה לדבר עם המנהל!',idle:'אפשר מסאז׳ קטן?'}],
    en:['Spoiled',{wait:'This would never happen at a hotel.',fun:'Finally, something at my level.',bad:'I want to speak to the manager!',idle:'A little massage, perhaps?'}]},
  wise:{he:['פילוסוף',{wait:'מהו זמן, אם לא חיכיון ארוך אליך?',fun:'האושר הוא משחק קצר ביום ארוך.',bad:'גם הכאב הוא מורה. מורה גרוע.',idle:'אם אף אחד לא מסתכל, אני עדיין פיקסלים?'}],
    en:['Philosopher',{wait:'What is time, if not one long wait for you?',fun:'Happiness is a short game on a long day.',bad:'Pain is a teacher too. A bad one.',idle:'If nobody is looking, am I still pixels?'}]},
  hyper:{he:['היפראקטיבי',{wait:'אני-לא-יכול-לחכות-אני-לא-יכול-לחכות!',fun:'וווווווהוווווו!!!',bad:'אאאאאה! טוב, עבר. מה הלאה?',idle:'רצתי מסביב לחדר בלי לעצור!'}],
    en:['Hyperactive',{wait:'I-can’t-wait-I-can’t-wait!',fun:'Wooooohoooooo!!!',bad:'Aaaah! OK, over it. What’s next?',idle:'I ran around the room without stopping!'}]},
  polite:{he:['מנומס',{wait:'סליחה על ההטרדה. כשיהיה לך נוח, כמובן.',fun:'איזה תענוג. תודה על ההזמנה!',bad:'סליחה שאני מתלונן, אבל אאוץ׳.',idle:'שלום וברכה. מה שלומך היום?'}],
    en:['Polite',{wait:'Sorry to bother you. Whenever suits you, of course.',fun:'What a pleasure. Thanks for having me!',bad:'Sorry to complain, but ouch.',idle:'Good day to you. How are you today?'}]}
};
const PICKS=5;
// How each trait bends the voice: [pitch added, rate multiplied, loudness multiplied].
const VOICES={
  short:[-.08,1.18,1],funny:[.12,1.06,1],drama:[-.1,.88,1],greedy:[-.1,.97,1],lazy:[-.15,.78,.9],
  curious:[.12,1.06,1],shy:[.1,.9,.6],cheeky:[-.04,1.08,1],loving:[.08,.92,.9],scared:[.18,1.14,.8],
  brave:[-.16,1,1],spoiled:[.1,.9,1],wise:[-.18,.82,.95],hyper:[.14,1.28,1],polite:[0,.94,.85]
};
// What it can eat. One dish is its favourite, and it refuses every other one.
const DISHES={
  pizza:{he:['פיצה','בצק','רוטב','גבינה'],en:['Pizza','Dough','Sauce','Cheese'],
    art:['###########','#.#.#.#.#.#','.#########.','.#..##..#..','..#.....#..','..#..##.#..','...#...#...','....#.#....','.....#.....']},
  falafel:{he:['פלאפל','פיתה','כדורים','טחינה'],en:['Falafel','Pita','Balls','Tahini'],
    art:['...##.##...','..########.','.##.##.##..','###########','#.........#','#.........#','.#.......#.','..#######..']},
  sushi:{he:['סושי','אורז','דג','אצה'],en:['Sushi','Rice','Fish','Seaweed'],
    art:['.#########.','#.........#','#.#######.#','###.....###','#.#######.#','#..#.#.#..#','#...#.#...#','.#########.']},
  pancake:{he:['פנקייק','קמח','ביצה','סירופ'],en:['Pancakes','Flour','Egg','Syrup'],
    art:['....###....','..#######..','.#..###..#.','.####.####.','.#.......#.','.#########.','.#.......#.','.#########.','###########']},
  soup:{he:['מרק','מים','גזר','אטריות'],en:['Soup','Water','Carrot','Noodles'],
    art:['...#..#....','..#..#..#..','...#..#....','...........','###########','#.#.#.#.#.#','#.........#','.#.......#.','..#######..']},
  salad:{he:['סלט','עגבנייה','מלפפון','שמן זית'],en:['Salad','Tomato','Cucumber','Olive oil'],
    art:['...##.#....','.##.##.##..','#.##.#.##.#','###########','#.........#','.#.......#.','..#.....#..','...#####...']}
};
const THANKS={
  he:{
    short:['טוב, אכלתי. הלאה.','יופי, נקי. הלאה.','כואב פחות. הלאה.'],
    funny:['הבטן שלי מוחאת כפיים.','כל כך נקי שהחלקתי.','הזריקה הזאת הייתה ממש דוקרנית.'],
    drama:['הביס הזה... שירה!','הרצפה נוצצת כמו במה!','הייתי אמיץ. כולם ראו?'],
    greedy:['מה יש לקינוח?','נקי. אפשר לאכול מהרצפה?','לתרופה הזאת יש טעם של תות?'],
    lazy:['עכשיו שנ״צ.','טוב שאתה ניקית ולא אני.','אני צריך לנוח. הרבה.'],
    curious:['מה שמת בזה?','לאן הולך כל הלכלוך?','איך תרופה יודעת איפה כואב?'],
    shy:['היה טעים... תודה.','נעים פה עכשיו.','לא בכיתי. כמעט.'],
    cheeky:['לא רע. בשבילך.','פספסת פינה. סתם.','קראת בכלל את ההוראות?'],
    loving:['טעים, כי אתה הכנת.','כיף לי בבית שלנו.','תודה שאתה דואג לי.'],
    scared:['זה לא היה חריף, נכון?','אין יותר מפלצות אבק?','זה נגמר? אפשר לפתוח עיניים?'],
    brave:['אכלתי הכול עד הסוף!','ניצחנו את הלכלוך!','אפילו לא הרגשתי.'],
    spoiled:['בסדר. קצת מלח היה עוזר.','סוף סוף סטנדרט.','ואיפה המדבקה שלי?'],
    wise:['בטן מלאה, ראש שקט.','סדר בחדר, סדר בראש.','הזמן מרפא. והתרופה עוזרת לו.'],
    hyper:['יש לי אנרגיה! לאן רצים?','נקי! אפשר לרוץ פה!','אני בריא! אני בריא! אני בריא!'],
    polite:['תודה, היה טעים מאוד.','תודה שניקית.','תודה, דוקטור.']},
  en:{
    short:['Right, eaten. Next.','Good, clean. Next.','Hurts less. Next.'],
    funny:['My tummy is clapping.','So clean I slipped.','That jab had a point.'],
    drama:['That bite... poetry!','The floor shines like a stage!','I was so brave. Did everyone see?'],
    greedy:['What’s for dessert?','Clean. Can I eat off the floor?','Does that medicine come in strawberry?'],
    lazy:['Nap time now.','Glad you cleaned and not me.','I need to rest. A lot.'],
    curious:['What did you put in it?','Where does all the dirt go?','How does medicine know where it hurts?'],
    shy:['That was tasty... thanks.','It’s nice in here now.','I didn’t cry. Almost.'],
    cheeky:['Not bad. For you.','You missed a spot. Kidding.','Did you even read the instructions?'],
    loving:['Tasty, because you made it.','I love our home.','Thanks for caring about me.'],
    scared:['That wasn’t spicy, was it?','No more dust monsters?','Is it over? Can I look?'],
    brave:['I ate every last bit!','We beat the dirt!','Didn’t feel a thing.'],
    spoiled:['Fine. A little salt would help.','Finally, some standards.','And where’s my sticker?'],
    wise:['Full tummy, quiet mind.','Tidy room, tidy mind.','Time heals. Medicine helps it along.'],
    hyper:['I’ve got energy! Where do we run?','Clean! I can run in here!','I’m well! I’m well! I’m well!'],
    polite:['Thank you, that was delicious.','Thank you for cleaning.','Thank you, doctor.']}
};
