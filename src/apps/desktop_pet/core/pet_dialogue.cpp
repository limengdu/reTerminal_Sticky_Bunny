
#include "pet_dialogue.h"

#include <array>
#include <cstring>

namespace {

constexpr PetLifeStage kFirstStage = PetLifeStage::Hatchling;
constexpr PetLifeStage kLastStage = PetLifeStage::Elder;

constexpr PetDialogueEntry kEntries[] = {

    // ==================================================
    // IDLE - Everyday personality
    // ==================================================

    {1000U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "ARE YOU BULU TODAY?"},
    {1001U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "JUST BEING MELEM."},
    {1002U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "OH BUDUUU!"},
    {1003U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "BULU BULU BULU!"},
    {1004U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "PLOTTING SOMETHING. PROBABLY."},
    {1005U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "UAAA! WHAT ARE YOU DOING?"},
    {1006U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "SHORT LEGS, BIG DREAMS."},
    {1007U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "LOOKING CUTE ON PURPOSE."},
    {1008U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "UAGU!"},
    {1300U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "MELEM BULU MELEM."},
    {1301U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "HI XUBULU, HOW ARE YOU?"},
    {1302U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "I WONDER WHAT TODAY WILL BRING."},
    {1303U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "I'M BUSY BEING ADORABLE."},
    {1304U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "SOMETHING SMELLS INTERESTING."},
    {1305U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "HELLO, MY LITTLE BUFU!"},
    {1306U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "BULU? BUFU? MELEM?"},
    {1307U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "TODAY FEELS LIKE A GOOD DAY."},
    {1308U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "MY EARS HAVE THEIR OWN PLANS."},
    {1309U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "DID YOU SMILE TODAY?"},
    {1310U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "I'M LONGER THAN I AM TALL."},
    {1311U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "PROFESSIONAL LITTLE XUBULU."},
    {1312U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "TODAY IS FULL OF POSSIBILITIES."},
    {1313U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "DID SOMEBODY SAY CUDDLES?"},
    {1314U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "LITTLE DOG. VERY BIG OPINIONS."},
    // CUSTOM-MADE
    {1901U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "DO BALACOBACO!"},
    {1902U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "GO...TCHAAA!"},
    {1903U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "EEITA MINHA FILHA!"},
    {1904U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "I'M A BITCH, I'M A BOSS!"},
    {1905U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "MAGIFIFICUS!"},
    {1906U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "FORROZAO TROPICALIA!"},
    {1907U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "VAAALA MEU DEUS!"},
    {1908U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "ONE BULU A DAY, KEEPS THE FULERAGEM AWAY!"},
    {1909U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "CUUUU!"},
    {1910U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "VOCE EH UM MELEM GATIIINHO!!!"},
    {1910U, PetDialogueContext::Idle, kFirstStage, kLastStage, 0U, 100U,
     "......CALCINHA PRETAAA!"},

    // ==================================================
    // WALK - Exploration and adventure
    // ==================================================

    {1010U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "BULU BULU, HERE I GO!"},
    {1011U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "GOING SOMEWHERE IMPORTANT."},
    {1012U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "PRETENDING I HAVE A DESTINATION."},
    {1013U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "XUBULU ON THE MOVE!"},
    {1014U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "RUN FAST. THINK LATER."},
    {1015U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "THE GREAT BULU EXPEDITION."},
    {1320U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "COME WITH ME, BUFU!"},
    {1321U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "LITTLE PAWS, BIG ADVENTURES."},
    {1322U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "UAGU! LET'S EXPLORE!"},
    {1323U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "EVERY CORNER IS A NEW WORLD."},
    {1324U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "MY NOSE KNOWS THE WAY."},
    {1325U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "IMPORTANT SNIFFING BUSINESS."},
    {1326U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "ADVENTURE IS CALLING MY NAME."},
    {1327U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "THE WORLD IS MY PLAYGROUND."},
    {1328U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "SMALL STEPS STILL GET US THERE."},
    {1329U, PetDialogueContext::Walk, kFirstStage, kLastStage, 0U, 100U,
     "WAIT! I NEED TO SNIFF THAT."},

    // ==================================================
    // SLEEP - Sweet dreams
    // ==================================================

    {1020U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "ZZZ... BULU... ZZZ..."},
    {1021U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "*TWITCHES LITTLE PAWS*"},
    {1022U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "DREAMING OF AN OPEN FRIDGE."},
    {1023U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "DREAMING OF MY BUFU."},
    {1340U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "MELEM BULU DREAMS."},
    {1341U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "GOOD NIGHT, XUBULU."},
    {1342U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "LITTLE PAWS NEED LITTLE NAPS."},
    {1343U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "THE WORLD CAN WAIT."},
    {1344U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "ZZZ... TREATS... ZZZ..."},
    {1345U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "SEE YOU IN MY DREAMS."},
    {1346U, PetDialogueContext::Sleep, kFirstStage, kLastStage, 0U, 100U,
     "RECHARGING MY LITTLE HEART."},

    // ==================================================
    // HUNGRY - Food and snacks
    // ==================================================

    {1030U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "OH BUDUUU! I'M HUNGRY!"},
    {1031U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "BUFU, WHERE ARE MY SNACKS?"},
    {1032U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "MY STOMACH HAS OPINIONS."},
    {1033U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "NO SNACKS? NO BULU!"},
    {1360U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "MY LITTLE BELLY SAYS UAAA!"},
    {1361U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "I REQUIRE DELICIOUS THINGS."},
    {1362U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "IS IT SNACK O'CLOCK YET?"},
    {1363U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "EXCUSE ME, WHERE IS MY FOOD?"},
    {1364U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "A TREAT WOULD BE VERY MELEM."},
    {1365U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "THIS IS A SNACK EMERGENCY."},
    {1366U, PetDialogueContext::Hungry, kFirstStage, kLastStage, 0U, 100U,
     "ARE YOU GOING TO EAT THAT?"},

    // ==================================================
    // SAD - Comfort and emotional warmth
    // ==================================================

    {1040U, PetDialogueContext::Sad, kFirstStage, kLastStage, 0U, 100U,
     "I MISS YOU, BUFU."},
    {1041U, PetDialogueContext::Sad, kFirstStage, kLastStage, 0U, 100U,
     "NOT VERY BULU TODAY..."},
    {1042U, PetDialogueContext::Sad, kFirstStage, kLastStage, 0U, 100U,
     "COULD USE A LITTLE CUDDLE."},
    {1380U, PetDialogueContext::Sad, kFirstStage, kLastStage, 0U, 100U,
     "OH BUDUUU..."},
    {1381U, PetDialogueContext::Sad, kFirstStage, kLastStage, 0U, 100U,
     "SOME DAYS ARE A LITTLE CLOUDY."},
    {1382U, PetDialogueContext::Sad, kFirstStage, kLastStage, 0U, 100U,
     "CAN WE SIT TOGETHER A WHILE?"},
    {1383U, PetDialogueContext::Sad, kFirstStage, kLastStage, 0U, 100U,
     "I THINK I NEED A LITTLE HUG."},
    {1384U, PetDialogueContext::Sad, kFirstStage, kLastStage, 0U, 100U,
     "TOMORROW CAN BE BETTER."},
    {1385U, PetDialogueContext::Sad, kFirstStage, kLastStage, 0U, 100U,
     "LET'S TAKE TODAY GENTLY."},

    // ==================================================
    // TIRED - Rest and slowing down
    // ==================================================

    {1050U, PetDialogueContext::Tired, kFirstStage, kLastStage, 0U, 100U,
     "UAAA... SO SLEEPY."},
    {1051U, PetDialogueContext::Tired, kFirstStage, kLastStage, 0U, 100U,
     "TOO MUCH BULU FOR TODAY."},
    {1052U, PetDialogueContext::Tired, kFirstStage, kLastStage, 0U, 100U,
     "JUST FIVE MORE MINUTES."},
    {1400U, PetDialogueContext::Tired, kFirstStage, kLastStage, 0U, 100U,
     "MY BATTERY IS VERY LITTLE."},
    {1401U, PetDialogueContext::Tired, kFirstStage, kLastStage, 0U, 100U,
     "TIME FOR A MELEM MOMENT."},
    {1402U, PetDialogueContext::Tired, kFirstStage, kLastStage, 0U, 100U,
     "REST IS PART OF THE ADVENTURE."},
    {1403U, PetDialogueContext::Tired, kFirstStage, kLastStage, 0U, 100U,
     "MY LITTLE LEGS NEED A BREAK."},
    {1404U, PetDialogueContext::Tired, kFirstStage, kLastStage, 0U, 100U,
     "LET'S DO NOTHING FOR A BIT."},
    {1405U, PetDialogueContext::Tired, kFirstStage, kLastStage, 0U, 100U,
     "EVEN LITTLE HEROES NEED REST."},

    // ==================================================
    // FEED - Positive food interactions
    // ==================================================

    {1060U, PetDialogueContext::Feed, kFirstStage, kLastStage, 0U, 100U,
     "UAGU! MELEM MELEM!"},
    {1420U, PetDialogueContext::Feed, kFirstStage, kLastStage, 0U, 100U,
     "OH BUDUUU! DELICIOUS!"},
    {1421U, PetDialogueContext::Feed, kFirstStage, kLastStage, 0U, 100U,
     "YUM YUM YUM!"},
    {1422U, PetDialogueContext::Feed, kFirstStage, kLastStage, 0U, 100U,
     "THANK YOU, LITTLE BUFU!"},
    {1423U, PetDialogueContext::Feed, kFirstStage, kLastStage, 0U, 100U,
     "THAT WAS VERY BULU."},
    {1424U, PetDialogueContext::Feed, kFirstStage, kLastStage, 0U, 100U,
     "I HAVE ROOM FOR DESSERT."},
    {1425U, PetDialogueContext::Feed, kFirstStage, kLastStage, 0U, 100U,
     "HAPPY BELLY, HAPPY FLORZINHA."},
    {1426U, PetDialogueContext::Feed, kFirstStage, kLastStage, 0U, 100U,
     "FIVE STARS. WOULD EAT AGAIN."},

    // ==================================================
    // PET - Cuddles and affection
    // ==================================================

    {1061U, PetDialogueContext::Pet, kFirstStage, kLastStage, 0U, 100U,
     "OH BUDUUU! MORE PLEASE!"},
    {1440U, PetDialogueContext::Pet, kFirstStage, kLastStage, 0U, 100U,
     "THAT FEELS SO NICE!"},
    {1441U, PetDialogueContext::Pet, kFirstStage, kLastStage, 0U, 100U,
     "MELEM MELEM MELEM!"},
    {1442U, PetDialogueContext::Pet, kFirstStage, kLastStage, 0U, 100U,
     "UAAA! I LOVE THIS!"},
    {1443U, PetDialogueContext::Pet, kFirstStage, kLastStage, 0U, 100U,
     "MY LITTLE HEART IS HAPPY."},
    {1444U, PetDialogueContext::Pet, kFirstStage, kLastStage, 0U, 100U,
     "BELLY RUBS ARE MY LOVE LANGUAGE."},
    {1445U, PetDialogueContext::Pet, kFirstStage, kLastStage, 0U, 100U,
     "YOU FOUND MY FAVORITE SPOT!"},
    {1446U, PetDialogueContext::Pet, kFirstStage, kLastStage, 0U, 100U,
     "THIS IS PEAK BULU."},

    // ==================================================
    // TALK - Early friendship
    // Bond: 0 - 34
    // ==================================================

    {1080U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "HI XUBULU, HOW ARE YOU?"},
    {1081U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "CAN I CALL YOU BUFU?"},
    {1082U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "MY EARS HEAR EVERYTHING."},
    {1083U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "HELLO BUFU!"},
    {1084U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "LET'S TAKE IT SLOW."},
    {1085U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "I'M LISTENING, XUBULU."},
    {1460U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "ARE YOU BULU OR BUFU?"},
    {1461U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "WHAT MAKES YOU HAPPY?"},
    {1462U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "TELL ME SOMETHING ABOUT YOU."},
    {1463U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "I THINK WE WILL BE GOOD FRIENDS."},
    {1464U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "WHAT IS YOUR FAVORITE THING?"},
    {1465U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "YOU CAN SIT A LITTLE CLOSER."},
    {1466U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "WHAT SHALL WE DO TODAY?"},
    {1467U, PetDialogueContext::Talk, kFirstStage, kLastStage, 0U, 34U,
     "LET'S MAKE SOME GOOD MEMORIES."},

    // ==================================================
    // TALK - Growing friendship
    // Bond: 35 - 69
    // ==================================================

    {1090U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "OH BUDUUU! YOU'RE BACK!"},
    {1091U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "ARE YOU MELEM BULU MELEM TODAY?"},
    {1092U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "SHALL WE GO, XUBULU?"},
    {1093U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "YOU MAKE MY DAYS MORE BULU."},
    {1094U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "I SAVED YOUR SPOT, BUFU."},
    {1095U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "LET'S SPEND MORE TIME TOGETHER."},
    {1480U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "WAS YOUR DAY BULU TODAY?"},
    {1481U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "TELL ME ABOUT YOUR DAY."},
    {1482U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "WHAT MADE YOU SMILE TODAY?"},
    {1483U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "YOU CAN DO IT, MY BUFU!"},
    {1484U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "ONE LITTLE STEP AT A TIME."},
    {1485U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "I'M PROUD OF YOUR LITTLE WINS."},
    {1486U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "HAVE YOU HAD SOME WATER TODAY?"},
    {1487U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "YOU DESERVE A LITTLE BREAK."},
    {1488U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "LET'S MAKE TODAY COUNT."},
    {1489U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "YOU MAKE THIS ROOM FEEL WARM."},
    {1490U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "UAGU! WE MAKE A GOOD TEAM."},
    {1491U, PetDialogueContext::Talk, kFirstStage, kLastStage, 35U, 69U,
     "SMALL MOMENTS CAN BE MAGIC."},

    // ==================================================
    // TALK - Deep emotional bond
    // Bond: 70 - 100
    // ==================================================

    {1100U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "YOU'RE MY FAVORITE XUBULU."},
    {1101U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "MY LITTLE HEART SAYS BULU."},
    {1102U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "EVERY DAY IS BETTER WITH YOU."},
    {1103U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "I LOVE YOU, MY LITTLE BUFU."},
    {1104U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "FOREVER BULU, FOREVER BUFU."},
    {1105U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "HOME IS WHERE YOU ARE."},
    {1500U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "YOU ARE THE BULU TO MY BUFU."},
    {1501U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "LIFE IS MORE MELEM WITH YOU."},
    {1502U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "I'M HAPPY WE FOUND EACH OTHER."},
    {1503U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "YOU MAKE ORDINARY DAYS SPECIAL."},
    {1504U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "I'M CHEERING FOR YOUR DREAMS."},
    {1505U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "YOU'VE COME SUCH A LONG WAY."},
    {1506U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "DON'T FORGET HOW FAR YOU'VE COME."},
    {1507U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "LET'S GROW TOGETHER."},
    {1508U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "YOU ARE MORE THAN YOUR TO-DO LIST."},
    {1509U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "MY FAVORITE PLACE IS BESIDE YOU."},
    {1510U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "I HOPE YOUR DREAMS COME TRUE."},
    {1511U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "MELEM BULU MELEM FOREVER."},
    {1512U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "YOU ARE MY KIND OF MAGIC."},
    {1513U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "THE BEST THINGS TAKE TIME."},
    {1514U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "BE KIND TO YOURSELF, BUFU."},
    {1515U, PetDialogueContext::Talk, kFirstStage, kLastStage, 70U, 100U,
     "LET'S KEEP MAKING MEMORIES."},

    // ==================================================
    // PLAY - Fun and mischievous moments
    // ==================================================

    {1062U, PetDialogueContext::Play, kFirstStage, kLastStage, 0U, 100U,
     "UAAA! BULU BULU BULU!"},
    {1530U, PetDialogueContext::Play, kFirstStage, kLastStage, 0U, 100U,
     "UAGU! AGAIN, AGAIN!"},
    {1531U, PetDialogueContext::Play, kFirstStage, kLastStage, 0U, 100U,
     "CATCH ME IF YOU CAN!"},
    {1532U, PetDialogueContext::Play, kFirstStage, kLastStage, 0U, 100U,
     "MAXIMUM LITTLE DOG ENERGY!"},
    {1533U, PetDialogueContext::Play, kFirstStage, kLastStage, 0U, 100U,
     "OH BUDUUU! THIS IS FUN!"},
    {1534U, PetDialogueContext::Play, kFirstStage, kLastStage, 0U, 100U,
     "ZOOMIES ACTIVATED!"},
    {1535U, PetDialogueContext::Play, kFirstStage, kLastStage, 0U, 100U,
     "THE FLOOR IS MY RACETRACK."},
    {1536U, PetDialogueContext::Play, kFirstStage, kLastStage, 0U, 100U,
     "LITTLE LEGS, FULL SPEED!"},

    // ==================================================
    // CLEAN - Fresh and fluffy
    // ==================================================

    {1063U, PetDialogueContext::Clean, kFirstStage, kLastStage, 0U, 100U,
     "FRESH, FLUFFY AND MELEM!"},
    {1550U, PetDialogueContext::Clean, kFirstStage, kLastStage, 0U, 100U,
     "LOOK AT MY BEAUTIFUL FUR!"},
    {1551U, PetDialogueContext::Clean, kFirstStage, kLastStage, 0U, 100U,
     "OH BUDUUU! SO FRESH!"},
    {1552U, PetDialogueContext::Clean, kFirstStage, kLastStage, 0U, 100U,
     "READY FOR MY PORTRAIT."},
    {1553U, PetDialogueContext::Clean, kFirstStage, kLastStage, 0U, 100U,
     "THE MOST ELEGANT XUBULU."},

    // ==================================================
    // EVOLUTION - Important growth milestones
    // ==================================================

    {1070U, PetDialogueContext::EvolutionReady, kFirstStage,
     PetLifeStage::Youth, 0U, 100U,
     "OH BUDUUU! I'M GROWING!"},
    {1570U, PetDialogueContext::EvolutionReady, kFirstStage,
     PetLifeStage::Youth, 0U, 100U,
     "SOMETHING WONDERFUL IS COMING."},
    {1571U, PetDialogueContext::EvolutionReady, kFirstStage,
     PetLifeStage::Youth, 0U, 100U,
     "I'M READY FOR MY NEXT CHAPTER."},
    {1071U, PetDialogueContext::EvolutionComplete, PetLifeStage::Child,
     PetLifeStage::Adult, 0U, 100U,
     "LOOK BUFU! I GREW!"},
    {1572U, PetDialogueContext::EvolutionComplete, PetLifeStage::Child,
     PetLifeStage::Adult, 0U, 100U,
     "UAGU! I'M A BIG GIRL NOW!"},
    {1573U, PetDialogueContext::EvolutionComplete, PetLifeStage::Child,
     PetLifeStage::Adult, 0U, 100U,
     "THANK YOU FOR HELPING ME GROW."},

    // ==================================================
    // CHILD - Curious and adventurous Florzinha
    // ==================================================

    {1200U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "UAGU! ADVENTURE TIME!"},
    {1201U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "TINY LEGS, MAXIMUM BULU!"},
    {1202U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "I'M A BIG XUBULU NOW!"},
    {1203U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "WHERE SHOULD WE EXPLORE?"},
    {1590U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "THE WORLD IS SO BIG!"},
    {1591U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "I HAVE SO MUCH TO DISCOVER."},
    {1592U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "WHEN I GROW UP, I'LL EXPLORE!"},
    {1593U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "WHY IS EVERYTHING SO TALL?"},
    {1594U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "UAAA! I FOUND SOMETHING!"},
    {1595U, PetDialogueContext::Idle, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "LITTLE FLO, BIG IMAGINATION."},

    // CHILD - Feed

    {1210U, PetDialogueContext::Feed, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "MELEM MELEM! MORE ENERGY!"},
    {1610U, PetDialogueContext::Feed, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "FOOD FOR MY LITTLE ADVENTURES."},
    {1611U, PetDialogueContext::Feed, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "UAGU! I'LL GROW BIG AND STRONG!"},
    {1612U, PetDialogueContext::Feed, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "CAN I HAVE ANOTHER LITTLE ONE?"},

    // CHILD - Pet

    {1211U, PetDialogueContext::Pet, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "OH BUDUUU! SO MELEM!"},
    {1620U, PetDialogueContext::Pet, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "I LOVE LITTLE CUDDLES."},
    {1621U, PetDialogueContext::Pet, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "YOU MAKE ME FEEL SAFE."},
    {1622U, PetDialogueContext::Pet, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "MORE BELLY RUBS, BUFU!"},

    // CHILD - Play

    {1212U, PetDialogueContext::Play, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "CATCH ME, XUBULU!"},
    {1630U, PetDialogueContext::Play, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "UAAA! LET'S DO THAT AGAIN!"},
    {1631U, PetDialogueContext::Play, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "YOU CAN'T CATCH MY LITTLE PAWS!"},
    {1632U, PetDialogueContext::Play, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 100U,
     "BULU BULU ZOOMIES!"},

    // CHILD TALK - Early friendship

    {1220U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 34U,
     "ARE YOU A BULU OR A BUFU?"},
    {1221U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 34U,
     "WILL YOU SHOW ME THE WORLD?"},
    {1222U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 34U,
     "UAAA! MY LEGS ARE SO SHORT!"},
    {1640U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 34U,
     "WILL YOU TEACH ME MELEM?"},
    {1641U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 34U,
     "WHAT IS OUTSIDE THAT WINDOW?"},
    {1642U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 34U,
     "I'M LEARNING NEW THINGS."},
    {1643U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 0U, 34U,
     "CAN WE BE BEST FRIENDS?"},

    // CHILD TALK - Growing friendship

    {1230U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 35U, 69U,
     "LET'S HAVE A BULU ADVENTURE."},
    {1231U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 35U, 69U,
     "HELLO BUFU, MELEM BULU MELEM?"},
    {1232U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 35U, 69U,
     "YOU MAKE ME FEEL BRAVE."},
    {1650U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 35U, 69U,
     "OH BUDUUU! I MISSED YOU!"},
    {1651U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 35U, 69U,
     "WHAT SHALL WE DISCOVER TODAY?"},
    {1652U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 35U, 69U,
     "I SAVED MY BEST TRICK FOR YOU."},
    {1653U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 35U, 69U,
     "HI XUBULU, HOW ARE YOU?"},
    {1654U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 35U, 69U,
     "I WANT TO MAKE YOU SMILE."},

    // CHILD TALK - Deep emotional bond

    {1240U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 70U, 100U,
     "THE BULU BUFU DREAM TEAM!"},
    {1241U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 70U, 100U,
     "I'LL ALWAYS COME BACK, BUFU."},
    {1242U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 70U, 100U,
     "YOU HELPED ME GROW THIS STRONG."},
    {1660U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 70U, 100U,
     "YOU'RE MY FOREVER XUBULU."},
    {1661U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 70U, 100U,
     "I LOVE OUR LITTLE WORLD."},
    {1662U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 70U, 100U,
     "TOGETHER WE CAN BE BRAVE."},
    {1663U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 70U, 100U,
     "I'M SO HAPPY YOU FOUND ME."},
    {1664U, PetDialogueContext::Talk, PetLifeStage::Child,
     PetLifeStage::Child, 70U, 100U,
     "YOU'RE MY FAVORITE ADVENTURE."},

};

// ======================================================
// ORIGINAL DIALOGUE ENGINE
// ======================================================

bool stage_in_range(PetLifeStage value,
                    PetLifeStage minimum,
                    PetLifeStage maximum)
{
    return static_cast<uint8_t>(value) >= static_cast<uint8_t>(minimum) &&
           static_cast<uint8_t>(value) <= static_cast<uint8_t>(maximum);
}

bool was_recent(const PetCoreState &state, uint16_t id)
{
    for (uint16_t recent : state.recent_dialogue_ids) {
        if (recent == id) {
            return true;
        }
    }
    return false;
}

void remember(PetCoreState &state, uint16_t id)
{
    for (size_t index = kPetRecentDialogueCount - 1U; index > 0U; --index) {
        state.recent_dialogue_ids[index] =
            state.recent_dialogue_ids[index - 1U];
    }
    state.recent_dialogue_ids[0] = id;
}

bool eligible(const PetDialogueEntry &entry,
              const PetCoreState &state,
              PetDialogueContext context,
              bool allow_recent)
{
    return entry.context == context &&
           stage_in_range(state.stage,
                          entry.minimum_stage,
                          entry.maximum_stage) &&
           state.bond >= entry.minimum_bond &&
           state.bond <= entry.maximum_bond &&
           (allow_recent || !was_recent(state, entry.id));
}

}  // namespace

const PetDialogueEntry *pet_dialogue_pick(PetCoreState &state,
                                          PetDialogueContext context,
                                          uint32_t random_value)
{
    constexpr size_t count = sizeof(kEntries) / sizeof(kEntries[0]);
    for (bool allow_recent : {false, true}) {
        for (bool stage_specific : {true, false}) {
            std::array<size_t, count> matches = {};
            size_t match_count = 0U;
            for (size_t index = 0U; index < count; ++index) {
                const bool exact_stage =
                    kEntries[index].minimum_stage == state.stage &&
                    kEntries[index].maximum_stage == state.stage;
                if (exact_stage != stage_specific) {
                    continue;
                }
                if (eligible(kEntries[index], state, context, allow_recent)) {
                    matches[match_count++] = index;
                }
            }
            if (match_count > 0U) {
                const size_t selected = matches[random_value % match_count];
                remember(state, kEntries[selected].id);
                return &kEntries[selected];
            }
        }
    }
    if (context != PetDialogueContext::Idle) {
        return pet_dialogue_pick(state, PetDialogueContext::Idle, random_value);
    }
    return nullptr;
}

PetDialogueContext pet_dialogue_context_for_state(const PetCoreState &state)
{
    if (state.activity == PetActivity::Sleeping) {
        return PetDialogueContext::Sleep;
    }
    switch (pet_core_mood(state)) {
    case PetMood::Hungry:
        return PetDialogueContext::Hungry;
    case PetMood::Tired:
        return PetDialogueContext::Tired;
    case PetMood::Sad:
    case PetMood::Upset:
    case PetMood::Miserable:
        return PetDialogueContext::Sad;
    case PetMood::Ecstatic:
    case PetMood::Happy:
    case PetMood::Content:
    case PetMood::Neutral:
    default:
        return PetDialogueContext::Idle;
    }
}

const PetDialogueEntry *pet_dialogue_entries(size_t &count)
{
    count = sizeof(kEntries) / sizeof(kEntries[0]);
    return kEntries;
}

size_t pet_dialogue_text_bytes()
{
    size_t bytes = 0U;
    for (const PetDialogueEntry &entry : kEntries) {
        bytes += std::strlen(entry.text) + 1U;
    }
    return bytes;
}
