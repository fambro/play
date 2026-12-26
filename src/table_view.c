#include "ui.h"
#include "colors.h"

static const Color deep = RGB(0x102e32), felt = RGB(0x206451), mint = RGB(0x95d6a5),
                   gold = RGB(0xffcf61), red = RGB(0xba3646), wood = RGB(0x984326);
static const char *names[] = {"Elia","Padre","Cane"};
static const char *suits[] = {"Denari","Coppe","Spade","Bastoni"};
static const char *ranks[] = {"2","4","5","6","7","Fante","Cavallo","Re","3","Asso"};

static void label(const char *text, int x, int y, Color color)
{
    DrawText(text,x-MeasureText(text,10)/2,y,10,color);
}

static void field(void)
{
    ClearBackground(felt);
    for (int y=0; y<144; y+=6)
        for (int x=(y%12); x<160; x+=12) DrawPixel(x,y,RGB(0x368064));
    DrawRectangleLines(3,3,154,138,RGB(0x398568));
}

static void portrait(int x, int y, int scale, Strategy who, const Table *t)
{
    static const char *faces[3][12] = {
        {"  rrrrrr  "," rrrrrrrr "," rrwwrrrr ","kkkkkkkkkk"," kksssssk "," ksksksks ",
          " ssksskss"," ssssssss ","  sskkss  ","   ssss   ","  bbwwbb  "," bbbbbbbb "},
        {"   kkkk   "," kkkkkkkk "," kksssskk "," kksssssk "," kkkkkkkk "," swkwwkws ",
         " ssssssss ","  skkkks  ","  kkkkkk  ","   ssss   ","  wwbbww  "," wwwbbwww "},
        {"kk      kk","kkooooookk","kkoowwookk"," koowwook "," okowwoko "," okowwoko ",
         " owwkkwwo "," owwkkwwo ","  wwkkww  ","   wrrw   ","  rrrrrr  ","  oowwoo  "}
    };
    DrawRectangle(x-scale,y,12*scale,12*scale,RGB(0x39716a));
    Color colors[] = {RGB(0x201c2b),red,ivory,RGB(0xf7b585),RGB(0x6498ba),RGB(0xe38b42)};
    const char *keys = "krwsbo";
    for (int j=0; j<12; j++) for (int i=0; i<10; i++) {
        char c = faces[who][j][i];
        for (int k=0; k<6; k++) if (c == keys[k])
            DrawRectangle(x+i*scale,y+j*scale,scale,scale,colors[k]);
    }
    if (who != DOG || t->mode != AT_TABLE) return;
    bool scratch = t->scratch && (!t->wag || (int)t->time%2);
    int dy = ((int)(t->time*8)%2)*3;
    if (scratch) {
        DrawRectangle(x+17,y+10+dy,4,8,wood);
        DrawRectangle(x+16,y+8+dy,6,5,gold);
    } else if (t->wag) {
        DrawRectangle(x+19,y+18,5,4,colors[5]);
        DrawRectangle(x+23,y+13+dy,4,8,colors[5]);
        DrawRectangle(x+23,y+10+dy,4,4,ivory);
    }
}

static void emblem(Suit s, int x, int y)
{
    if (s == DENARI) {
        DrawCircle(x,y,7,wood);
        DrawCircle(x,y,6,gold);
        DrawCircle(x,y,4,wood);
        DrawRectangle(x-2,y-2,4,4,gold);
    } else if (s == COPPE) {
        DrawRectangle(x-2,y,4,6,red);
        DrawRectangle(x-5,y+5,10,2,red);
        for (int i=0; i<5; i++) DrawRectangle(x-6+i,y-5+i*2,12-2*i,2,red);
        DrawRectangle(x-7,y-6,14,2,wood);
        DrawRectangle(x-4,y-3,2,3,gold);
    } else if (s == SPADE) {
        DrawRectangle(x-1,y-7,3,16,ink);
        DrawRectangle(x-2,y-5,5,9,ink);
        DrawRectangle(x-1,y-5,2,8,RGB(0x82adc6));
        DrawRectangle(x-5,y+3,11,2,wood);
        DrawRectangle(x-2,y+7,5,2,wood);
    } else {
        for (int i=0; i<14; i++) {
            DrawRectangle(x+3-i/2,y-7+i,i<7 ? 5 : 4,2,wood);
            DrawPixel(x+4-i/2,y-7+i,gold);
        }
        DrawRectangle(x-4,y-4,4,3,felt);
        DrawRectangle(x-2,y-2,4,2,felt);
        DrawRectangle(x+3,y+1,4,3,felt);
    }
}

// 27 x 35 logical pixels.
static void card(Card c, int x, int y, bool selected)
{
    if (selected) DrawRectangle(x-2,y-2,31,40,gold);
    DrawRectangle(x,y+2,27,35,deep);
    DrawRectangle(x,y+1,27,33,ivory);
    DrawRectangle(x+1,y,25,35,ivory);
    Color color = c.suit == COPPE || c.suit == DENARI ? red : deep;
    const char *rank = TextFormat("%c","24567FCR3A"[c.rank]);
    DrawText(rank,x+2,y+1,10,color);
    DrawText(rank,x+18,y+24,10,color);
    emblem(c.suit,x+13,y+17);
}

static void menu(const Table *t)
{
    static const char *levels[] = {"Facile","Medio","Difficile"};
    label("T R E G N A G O",80,9,mint);
    DrawText("BRISCOLA",80-MeasureText("BRISCOLA",20)/2,21,20,ivory);
    label("Chi sfidi?",80,44,gold);
    for (int i=0; i<3; i++) {
        int x = 31+i*49, y = 63;
        bool active = (int)t->opponent == i;
        if (active) DrawRectangle(x-23,y-5,46,47,gold);
        DrawRectangle(x-21,y-3,42,43,deep);
        portrait(x-10,y,2,i,t);
        label(names[i],x,y+27,active ? gold : ivory);
    }
    label(levels[t->opponent],80,109,ivory);
    DrawRectangle(0,127,160,17,deep);
    label("< > Scegli     Z Gioca",80,130,gold);
}

static void lesson(const Table *t)
{
    bool elia=t->opponent==ELIA;
    const char *power=elia ? "C   Cambio seme" : "N   Non vale!";
    DrawRectangle(7,7,146,130,deep);
    DrawRectangleLines(9,9,142,126,mint);
    if (t->mode==CHOOSE_TRUMP || t->mode==CHOOSE_BITE) {
        bool trump=t->mode==CHOOSE_TRUMP;
        label("NON VALE!",80,17,gold);
        label("Cosa annulli?",80,31,ivory);
        DrawRectangle(17,trump ? 48 : 68,126,17,mint);
        label("<  Briscola  >",80,51,trump ? deep : ivory);
        label("<  Morso  >",80,71,trump ? ivory : deep);
        int points=previewTrick(t).points;
        label(trump ? TextFormat("Prendi tu %d punti.",points) :
                      TextFormat("Il cane prende %d.",points),80,91,gold);
        label(trump ? "Può mordere più avanti." : "Niente bonus di 14.",80,103,ivory);
        label("Z Conferma   X Esci",80,120,mint);
        return;
    }
    if (t->mode==FATHER_DEMO) {
        const Briscola *g=&t->game;
        label("Padre",80,15,mint);
        label("NON VALE!",80,29,gold);
        card(g->table[0],36,46,true);
        Card stopped=g->table[1];
        stopped.suit=g->deck[0].suit;
        card(stopped,97,46,false);
        DrawLine(98,78,122,48,red);
        DrawLine(99,78,123,48,red);
        label(t->changedAt==g->tricks+1 ? "Cambio seme annullato!" :
              "Briscola annullata!",80,90,ivory);
        int points=previewTrick(t).points;
        label(points ? TextFormat("Prendo io %d punti!",points) : "Tocca di nuovo a me!",80,103,gold);
    } else if (t->mode==ELIA_DEMO) {
        Card original=t->game.table[1], changed=original;
        changed.suit=t->game.deck[0].suit;
        label("Elia usa Cambio seme!",80,17,gold);
        card(original,30,37,false);
        label(">>",80,49,mint);
        int slide=t->time<.3f ? 18-(int)(60*t->time) : 0;
        card(changed,103-slide,37,true);
        label(suits[original.suit],44,78,ivory);
        label(suits[changed.suit],116,78,gold);
        label("Ora vince con briscola!",80,96,ivory);
    } else if (t->mode==CHALLENGE || t->mode==THANKS) {
        portrait(70,16,2,t->opponent,t);
        label(names[t->opponent],80,43,gold);
        if (t->mode==CHALLENGE) {
            label(elia ? "Cambio seme!" : "Non vale!",80,57,gold);
            label(elia ? "Una volta a partita" : "Al primo taglio",80,70,ivory);
            label(elia ? "rendo una carta briscola." : "annullo la tua briscola!",80,82,ivory);
            if (!elia) label("Una volta a partita.",80,94,ivory);
            label("Battimi e ti insegno!",80,107,mint);
        } else {
            label(elia ? "Mi hai battuto!" : "Bella partita!",80,60,ivory);
            label(elia ? "Guarda la coda del cane." : "Se si gratta l'orecchio",80,75,ivory);
            label(elia ? "Scodinzola? Ha briscola!" : "ha un asso o un tre.",80,87,ivory);
            label("E ora il mio trucco...",80,102,mint);
        }
    } else if (t->mode==UNLOCK) {
        label("ABILITÀ SBLOCCATA",80,19,gold);
        label(power,80,40,mint);
        label(elia ? "La carta che giochi" : "Annulla una briscola",80,60,ivory);
        label(elia ? "diventa briscola." : "o il bonus di un morso.",80,73,ivory);
        label("Una volta a partita.",80,96,gold);
    } else {
        label(power,80,18,gold);
        if (elia) {
            label("Se rispondi a una carta",80,37,ivory);
            label("che non è briscola,",80,49,ivory);
            label("scegli una carta che",80,61,ivory);
            label("perderebbe la presa.",80,73,ivory);
            label("Anche con zero punti!",80,91,mint);
            label("Premi C invece di Z.",80,103,mint);
        } else {
            label("Premi N prima di Z.",80,33,mint);
            label("Fermi chi ti taglia,",80,48,ivory);
            label("anche con Cambio seme.",80,60,ivory);
            label("Oppure blocchi il +14",80,75,ivory);
            label("e gli lasci la presa.",80,87,ivory);
            label("Anche C para un morso.",80,103,mint);
        }
    }
    label(t->mode==CHALLENGE ? "Z Gioca     X Esci" : "Z Avanti",80,120,gold);
}

static void match(const Table *t)
{
    const Briscola *g = &t->game;
    Card trump = g->deck[0];
    DrawRectangle(0,0,160,28,deep);
    portrait(5,2,2,t->opponent,t);
    DrawText(names[t->opponent],35,3,10,ivory);
    DrawText(TextFormat("%d pt",g->score[1]+biteBonus(t,t->bites)),35,15,10,gold);
    label("Tu",138,3,ivory);
    label(TextFormat("%d pt",g->score[0]),138,15,gold);
    label("Briscola",96,3,mint);
    label(suits[trump.suit],96,15,ivory);

    if (g->remaining) {
        DrawRectangle(5,34,27,36,deep);
        DrawRectangle(6,35,25,33,ivory);
        DrawRectangle(7,36,23,31,red);
        for (int i=0; i<4; i++) DrawRectangle(9,39+i*7,3,3,gold);
        card(trump,14,33,false);
    }
    bool boss=t->opponent==DOG && !t->classic;
    if (boss) {
        int scored=biteBonus(t,t->bites)/BITE_POINTS;
        for (int i=0;i<MAX_BITES;i++) {
            int x=125+i*13;
            Color c=i>=t->bites ? ivory : i<scored ? gold : deep;
            DrawRectangle(x-3,35,7,3,c);
            for (int j=-1;j<=1;j+=2) {
                DrawRectangle(x+3*j-1,33,3,7,c);
                DrawPixel(x+5*j,34,c);
                DrawPixel(x+5*j,38,c);
            }
            if (i>=scored && i<t->bites) DrawLine(x-4,40,x+4,32,mint);
        }
        label(TextFormat("+%d",biteBonus(t,t->bites)),139,42,gold);
    }
    label("Mazzo",139,boss ? 53 : 40,mint);
    label(TextFormat("%d",g->remaining),139,boss ? 63 : 52,ivory);
    for (int i=0; i<2; i++) {
        // Opponent always on the left, player on the right.
        int x = (g->leader ^ i) ? 54 : 88;
        if (i<g->played) {
            Card shown=g->table[i];
            bool stopped=i==1 && (t->trumpAt==g->tricks+1 || t->fatherAt==g->tricks+1);
            if (!stopped && i==1 && (t->changedAt==g->tricks+1 || t->eliaAt==g->tricks+1)) shown.suit=trump.suit;
            card(shown,x,33,false);
            if (stopped && shown.suit==trump.suit) DrawLine(x+2,65,x+24,36,red);
        }
        else DrawRectangleLines(x,33,27,35,RGB(0x488d71));
    }

    unsigned hint=activePowers(t) & ~t->hintsSeen;
    bool turn = g->played<2 && (g->leader ^ g->played)==0;
    DrawRectangle(0,74,160,14,deep);
    if (g->played==2) {
        Trick trick=previewTrick(t);
        const char *who=trick.winner ? names[t->opponent] : "Tu";
        if (trick.bite) {
            bool stopped=t->blockedAt==g->tricks+1 ||
                         biteBonus(t,t->bites+1)==biteBonus(t,t->bites);
            label(TextFormat("Cane +%d   %s",trick.points,
                  stopped ? "Morso parato" : "Morso +14"),80,76,gold);
        } else label(TextFormat("%s +%d    Z Raccogli",who,trick.points),80,76,gold);
    } else if (turn) {
        if (hint==CHANGE_SUIT) label("C per fare briscola",80,76,gold);
        else if (activePowers(t)&CHANGE_SUIT) label("C Cambio seme",80,76,mint);
        else label(g->played ? "Rispondi" : "Apri tu",80,76,ivory);
    }
    else label(t->growl ? "GRR!" : TextFormat("%s pensa...",names[t->opponent]),80,76,gold);

    int n = g->count[0];
    for (int i=0; i<n; i++) {
        bool selected = turn && i==t->selected;
        card(g->hand[0][i],67+39*i-39*(n-1)/2,selected ? 92 : 96,selected);
    }
    DrawRectangle(0,133,160,11,deep);
    if (turn) {
        Card c = g->hand[0][t->selected];
        label(TextFormat("%s di %s   Z Gioca",ranks[c.rank],suits[c.suit]),80,133,ivory);
    } else if (hint==NON_VALE) {
        unsigned options=blockOptions(t);
        label(options==STOP_TRUMP ? "N Annulla la briscola" :
              options==STOP_BITE ? "N Para il morso +14" : "N Briscola o morso?",80,133,gold);
    } else if (activePowers(t)&NON_VALE) label("N Non vale!   Z Prendi",80,133,gold);
    else if (t->fatherAt==g->tricks+1) label("Padre usa Non vale!",80,133,mint);
    else if (t->trumpAt==g->tricks+1) label("Briscola annullata!",80,133,mint);
    else if (t->eliaAt==g->tricks+1) label("Elia usa Cambio seme",80,133,mint);
    else if (t->changedAt==g->tricks+1)
        label(t->powers==BOTH && boss ? "Cambio + scudo" : "Cambio seme",80,133,mint);
    else if (previewTrick(t).bite) label("Z Raccogli",80,133,mint);
    else label(TextFormat("Presa %d/20    X Esci",g->tricks+1),80,133,mint);
}

void drawTable(RenderTexture2D lcd, const Table *t)
{
    BeginTextureMode(lcd);
    field();
    if (t->mode == SELECT_OPPONENT) menu(t);
    else if (t->mode == AT_TABLE) match(t);
    else if (t->mode >= CHALLENGE) lesson(t);
    else {
        const Briscola *g = &t->game;
        bool quit = t->mode == CONFIRM_EXIT;
        int result = tableResult(t);
        portrait(65,13,3,t->opponent,t);
        label(quit ? "Lasci la partita?" : result == 0 ? "Hai vinto!" :
              result == 1 ? "Hai perso!" : "Pareggio",80,59,gold);
        label(TextFormat("Tu %d   %s %d",g->score[0],names[t->opponent],
                         g->score[1]+biteBonus(t,t->bites)),80,73,ivory);
        if (!quit && t->opponent==DOG && !t->classic)
            label(TextFormat("Morsi inclusi: +%d",biteBonus(t,t->bites)),80,85,mint);
        DrawRectangle(13,98,134,33,deep);
        label(quit ? "Z Esci" : "Z Rivincita",80,102,ivory);
        label(quit ? "X Continua" : "X Torna alla mappa",80,116,mint);
    }
    EndTextureMode();
}

static void mechMini(int cx, int y, bool blue)
{
    // One sculpt in two paint schemes, facing the other player.
    static const char *rows[]={
        "       #    #   ",
        "      #HH#  #   ",
        "  ####APPH####  ",
        " #HHHA#VV#HHHA# ",
        " #PPPPA##APPPP# ",
        " #AAS#HHHP#SAA# ",
        "  #S#APVVPA#S#  ",
        " #HP#APPPA#HH###",
        " #PA##SAS##SSSS#",
        "  ##AH###HA#### ",
        "    #S# #S#     ",
        "   #HP# #PH#    ",
        "   #PA# #AP#    ",
        "  #SSH# #HSS#   "
    };
    Color paint=blue ? RGB(0x49bbdf) : RGB(0xf15338);
    Color shade=blue ? RGB(0x356197) : RGB(0xa32e45);
    Color light=blue ? RGB(0xc1faff) : RGB(0xffac62);
    Color visor=blue ? gold : RGB(0x81ffea);
    DrawEllipse(cx,y+29,17,4,deep);
    DrawEllipse(cx,y+28,15,4,ink);
    DrawEllipse(cx,y+26,15,4,rim);
    DrawEllipse(cx,y+26,13,3,RGB(0x606078));
    for (int j=0;j<14;j++) for (int i=0;i<16;i++) {
        char c=rows[j][i];
        if (c==' ') continue;
        Color color=c=='P' ? paint : c=='A' ? shade : c=='H' ? light :
                    c=='V' ? visor : c=='S' ? RGB(0x77758d) : ink;
        DrawRectangle(cx-16+2*(blue ? 15-i : i),y+2*j,2,2,color);
    }
}

static void boardGameBox(void)
{
    Color steel=RGB(0x474563), sunset=RGB(0xf35c39);
    DrawRectangle(45,15,70,31,deep);
    // Perspective edges of the lid and the recessed lower tray.
    for (int i=4;i>=0;i--) {
        DrawRectangle(45+i,14-i,63,30,ink);
        DrawRectangle(46+i,15-i,61,27,steel);
        DrawRectangle(46+i,15-i,61,1,ivory);
        DrawRectangle(46+i,37-i,61,2,ink);
    }
    DrawRectangle(46,15,61,22,sunset);
    DrawCircle(93,26,10,gold);
    for (int i=0;i<7;i++) {
        int x=46+9*i;
        int h=3+(i*7)%6;
        DrawRectangle(x,37-h,7,h,red);
        DrawRectangle(x+2,35-h,2,2,red);
    }
    // A walker silhouetted against the setting sun.
    DrawRectangle(90,20,5,4,ink);
    DrawRectangle(91,21,3,1,ivory);
    DrawRectangle(86,23,13,4,ink);
    DrawRectangle(89,27,7,3,ink);
    DrawRectangle(83,25,5,2,ink);
    DrawRectangle(97,26,3,5,ink);
    for (int i=0;i<7;i++) {
        DrawRectangle(89-i/2,30+i,4,1,ink);
        DrawRectangle(93+i/2,30+i,4,1,ink);
    }
    DrawRectangle(49,19,32,12,ink);
    DrawText("MECH",51,20,10,ivory);
    for (int i=0;i<6;i++) DrawRectangle(57+i*4,40,2,2,gold);
    mechMini(37,18,false);
    mechMini(123,18,true);
    // Loose die in front of the box.
    DrawRectangle(83,35,14,15,ink);
    DrawRectangle(84,36,12,12,ivory);
    for (int i=0;i<5;i++)
        DrawRectangle(i==4 ? 89 : 86+(i%2)*6,i==4 ? 41 : 38+(i/2)*6,2,2,ink);
}

void drawTitle(RenderTexture2D lcd, bool resume, bool available, bool confirm, bool unreadable)
{
    BeginTextureMode(lcd);
    field();
    boardGameBox();
    DrawText("v0.4.0",9,8,10,mint);
#ifdef PLAY_BUILD
    DrawText(PLAY_BUILD,WIDTH-9-MeasureText(PLAY_BUILD,10),8,10,mint);
#endif
    for (int x=13;x<160;x+=134) {
        DrawRectangle(x-3,27,7,1,gold);
        DrawRectangle(x,24,1,7,gold);
        DrawRectangle(x-1,26,3,3,gold);
    }
    const char *title="La Partita:";
    int x=(WIDTH-MeasureText(title,20))/2;
    DrawText(title,x,54,20,deep);
    DrawText(title,x,52,20,ivory);
    DrawRectangle(30,78,30,1,gold);
    DrawRectangle(100,78,30,1,gold);
    label("2026",80,73,gold);
    if (confirm) {
        DrawRectangle(8,90,144,44,deep);
        label("Sostituire la partita?",80,98,ivory);
        label("Z Si     X Annulla",80,115,gold);
    } else {
        DrawRectangle(23,resume ? 108 : 89,114,17,gold);
        label("Nuova Partita",80,92,resume ? ivory : deep);
        label("Continua",80,111,!available ? RGB(0x7aab94) : resume ? deep : ivory);
        DrawText(">",29,resume ? 111 : 92,10,deep);
        label(unreadable ? "Dati illeggibili" : "Z Conferma",80,128,unreadable ? gold : mint);
    }
    EndTextureMode();
}

void drawOff(RenderTexture2D lcd)
{
    BeginTextureMode(lcd);
    ClearBackground(RGB(0x171929));
    DrawRing((Vector2){80,54},10,12,-60,240,36,rim);
    DrawRectangle(79,40,2,13,rim);
    label("Premi per accendere",80,78,ivory);
    label("P",80,96,rim);
    EndTextureMode();
}
