'use strict';
// Fifteen traits; the player picks five. Each says something of its own in five situations:
// wait (a wish goes unanswered), done (looked after), fun, bad (sad, ill or lost), idle.
const TRAITS={
  short:{he:['קצר רוח',{wait:'נו! אני סופר עד שלוש!',done:'סוף סוף. לקח לך נצח.',fun:'יאללה, עוד פעם! מהר!',bad:'אוף! עצבים!',idle:'מה עכשיו? מה עכשיו? מה עכשיו?'}],
    en:['Short-tempered',{wait:'Come on! I’m counting to three!',done:'Finally. That took forever.',fun:'Again! Quickly!',bad:'Argh! So annoying!',idle:'What now? What now? What now?'}]},
  funny:{he:['מצחיק',{wait:'דפקתי בדלת. מי שם? אף אחד, כי שכחת ממני.',done:'אם הייתי יותר מרוצה, הייתי שניים.',fun:'חחח! נפלתי מצחוק ואין לי ידיים!',bad:'זה היה מצחיק, רק בלי הצחוק.',idle:'למה הפיקסל חצה את המסך? כי הוא היה בקצה.'}],
    en:['Funny',{wait:'Knock knock. Who’s there? Not you, apparently.',done:'Any happier and there’d be two of me.',fun:'Haha! I fell over laughing!',bad:'That was funny, minus the funny.',idle:'Why did the pixel cross the screen? It was on edge.'}]},
  drama:{he:['דרמטי',{wait:'זהו. ככה זה נגמר. לבד. בחושך.',done:'הצלת את חיי! אספר על זה לנכדים!',fun:'זה הרגע הכי גדול בתולדות העולם!',bad:'סוף העולם הגיע!',idle:'השקט הזה... הוא הורג אותי.'}],
    en:['Dramatic',{wait:'So this is how it ends. Alone. In the dark.',done:'You saved my life! I’ll tell my grandchildren!',fun:'This is the greatest moment in history!',bad:'It’s the end of the world!',idle:'This silence... it’s killing me.'}]},
  greedy:{he:['רעבתן',{wait:'ובינתיים, אולי איזה חטיף?',done:'תודה! ומה יש לקינוח?',fun:'כיף! זה פותח את התיאבון!',bad:'רק עוגה תעזור לי עכשיו.',idle:'אני לא רעב. אבל אני יכול לאכול.'}],
    en:['Greedy',{wait:'And meanwhile, maybe a snack?',done:'Thanks! What’s for dessert?',fun:'So fun! It works up an appetite!',bad:'Only cake can help me now.',idle:'I’m not hungry. But I could eat.'}]},
  lazy:{he:['עצלן',{wait:'הייתי מתעצבן, אבל אין לי כוח.',done:'יופי. עכשיו אפשר לנוח.',fun:'כיף! אפשר לשחק בשכיבה?',bad:'ידעתי שלא היה כדאי לקום.',idle:'אני לא עושה כלום, וזה הולך לי מצוין.'}],
    en:['Lazy',{wait:'I’d get angry, but I can’t be bothered.',done:'Great. Now we can rest.',fun:'Fun! Can we play lying down?',bad:'I knew I shouldn’t have got up.',idle:'I’m doing nothing, and doing it well.'}]},
  curious:{he:['סקרן',{wait:'מעניין כמה זמן אפשר לחכות. בוא לא נבדוק.',done:'איך עשית את זה? תראה לי שוב!',fun:'מה זה? ומה זה? ומה זה שם?',bad:'מעניין... למה זה כואב?',idle:'מה יש מאחורי המסך?'}],
    en:['Curious',{wait:'I wonder how long I can wait. Let’s not find out.',done:'How did you do that? Show me again!',fun:'What’s this? And this? And that?',bad:'Interesting... why does that hurt?',idle:'What’s behind the screen?'}]},
  shy:{he:['ביישן',{wait:'אמ... סליחה... אם זה לא מפריע...',done:'תודה... הסמקתי.',fun:'כיף לי. רק אל תסתכל עליי.',bad:'אפשר להתחבא רגע?',idle:'אה... שלום.'}],
    en:['Shy',{wait:'Um... sorry... if it’s no bother...',done:'Thank you... I’m blushing.',fun:'I’m having fun. Just don’t look at me.',bad:'Can I hide for a moment?',idle:'Oh... hello.'}]},
  cheeky:{he:['חצוף',{wait:'הטלפון ביד שלך, ועדיין לא עשית כלום.',done:'לא רע. בשבילך.',fun:'ראית את זה? תלמד ממני.',bad:'זה באשמתך, שתדע.',idle:'אתה תמיד מסתכל ככה על אנשים?'}],
    en:['Cheeky',{wait:'The phone is in your hand and still nothing.',done:'Not bad. For you.',fun:'Did you see that? Learn from me.',bad:'This is your fault, just so you know.',idle:'Do you always stare at people like that?'}]},
  loving:{he:['אוהב',{wait:'אני יודע שתבוא. אני מחכה לך.',done:'אני אוהב אותך!',fun:'הכי כיף לי כשאנחנו ביחד!',bad:'אפשר חיבוק?',idle:'טוב לי שאתה פה.'}],
    en:['Loving',{wait:'I know you’ll come. I’m waiting for you.',done:'I love you!',fun:'It’s the most fun when we’re together!',bad:'Can I have a hug?',idle:'I’m glad you’re here.'}]},
  scared:{he:['פחדן',{wait:'אתה עדיין שם? נכון שאתה שם?!',done:'פיו. כבר פחדתי ששכחת אותי.',fun:'כיף! מפחיד! כיף! מפחיד!',bad:'אמא!!!',idle:'שמעת את זה? מה זה היה?'}],
    en:['Scared',{wait:'Are you still there? You are, right?!',done:'Phew. I was afraid you forgot me.',fun:'Fun! Scary! Fun! Scary!',bad:'Mummy!!!',idle:'Did you hear that? What was that?'}]},
  brave:{he:['אמיץ',{wait:'אני אחזיק מעמד. אבל לא לנצח.',done:'עכשיו אני מוכן לכל דבר!',fun:'עוד! יותר גבוה! יותר מהר!',bad:'זו רק שריטה. קמים וממשיכים.',idle:'איפה פה הדרקונים?'}],
    en:['Brave',{wait:'I’ll hold on. But not forever.',done:'Now I’m ready for anything!',fun:'More! Higher! Faster!',bad:'Just a scratch. Up we get.',idle:'Where are the dragons?'}]},
  spoiled:{he:['מפונק',{wait:'במלון זה לא היה קורה.',done:'נחמד. בפעם הבאה עם כרית.',fun:'סוף סוף משהו ברמה שלי.',bad:'אני רוצה לדבר עם המנהל!',idle:'אפשר מסאז׳ קטן?'}],
    en:['Spoiled',{wait:'This would never happen at a hotel.',done:'Nice. Next time with a pillow.',fun:'Finally, something at my level.',bad:'I want to speak to the manager!',idle:'A little massage, perhaps?'}]},
  wise:{he:['פילוסוף',{wait:'מהו זמן, אם לא חיכיון ארוך אליך?',done:'טיפלת בי, משמע אני קיים.',fun:'האושר הוא משחק קצר ביום ארוך.',bad:'גם הכאב הוא מורה. מורה גרוע.',idle:'אם אף אחד לא מסתכל, אני עדיין פיקסלים?'}],
    en:['Philosopher',{wait:'What is time, if not one long wait for you?',done:'You care for me, therefore I am.',fun:'Happiness is a short game on a long day.',bad:'Pain is a teacher too. A bad one.',idle:'If nobody is looking, am I still pixels?'}]},
  hyper:{he:['היפראקטיבי',{wait:'אני-לא-יכול-לחכות-אני-לא-יכול-לחכות!',done:'יש! יש! יש! מה הלאה?!',fun:'וווווווהוווווו!!!',bad:'אאאאאה! טוב, עבר. מה הלאה?',idle:'רצתי מסביב לחדר ארבעים פעם!'}],
    en:['Hyperactive',{wait:'I-can’t-wait-I-can’t-wait!',done:'Yes! Yes! Yes! What’s next?!',fun:'Wooooohoooooo!!!',bad:'Aaaah! OK, over it. What’s next?',idle:'I ran around the room forty times!'}]},
  polite:{he:['מנומס',{wait:'סליחה על ההטרדה. כשיהיה לך נוח, כמובן.',done:'תודה רבה, זה היה אדיב מאוד מצדך.',fun:'איזה תענוג. תודה על ההזמנה!',bad:'סליחה שאני מתלונן, אבל אאוץ׳.',idle:'שלום וברכה. מה שלומך היום?'}],
    en:['Polite',{wait:'Sorry to bother you. Whenever suits you, of course.',done:'Thank you, that was very kind of you.',fun:'What a pleasure. Thanks for having me!',bad:'Sorry to complain, but ouch.',idle:'Good day to you. How are you today?'}]}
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
