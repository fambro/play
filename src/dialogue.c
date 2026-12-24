#include "dialogue.h"
#include <stddef.h>

const Line *dialogueLine(int npc, unsigned wins, int page)
{
    static const Line scripts[3][2][4] = {
        [BOY] = {
            {{"Ragazzo","Cerchi il tuo cane?","Sta difendendo il titolo."},
             {"Ragazzo","Due squilli di bici e","si siede per giocare."},
             {"Ragazzo","Briscola. Se mi batti,","ti svelo un suo tic."}},
            {{"Ragazzo","Due squilli per giocare.","Poi guarda la coda."},
             {"Ragazzo","Se scodinzola, ha una","briscola in mano."},
             {"Tu","E io che pensavo fosse","felice di vedermi."}}
        },
        [FATHER] = {
            {{"Padre","Gli ho insegnato io","a giocare."},
             {"Tu","Al ragazzo?", ""},
             {"Padre","Al cane. Battimi e ti","dico come si tradisce."}},
            {{"Padre","Se si gratta un orecchio,","ha un asso o un tre."},
             {"Tu","E il collare antipulci?", ""},
             {"Padre","Dodici euro buttati.", ""}}
        },
        [DOG] = {
            {{"Tu","Ridammi il sacchetto!","Mi aspettano al bar."},
             {"Cane","Grrr...", ""},
             {"Tu","Va bene, una partita.","Ma stavolta mescolo io."}},
            {{"Tu","Preso il sacchetto!","Corro al Bar Gigi."},
             {"Cane","Bau!", ""},
             {"Tu","No, niente rivincita.","Mi aspettano al bar!"}}
        }
    };
    if (npc<BOY || npc>DOG || page<1 || page>4) return NULL;
    const Line *line=&scripts[npc][(wins>>npc)&1][page-1];
    return line->speaker ? line : NULL;
}

const Line *storyLine(const Piazza *p, int page)
{
    static const Line intro[]={
        {"Tregnago","Ore 20:59. Cinque amici","ti aspettano al Bar Gigi."},
        {"Tu","Il gioco in scatola","lo porto io. Facile."},
        {"Tu","Un momento... il cane","ha il mio sacchetto!"}
    };
    static const Line locked[]={
        {"Tu","Molla il sacchetto!","Ti do un biscotto."},
        {"Cane","Grrr...",""},
        {"Tu","Perché guardi la bici","di quel ragazzo?"}
    };
    static const Line ring={"DRIN!","Il cane alza un orecchio.","Ti guarda. Aspetta."};
    static const Line ready={"DRIN!","Si siede sul sacchetto.","Vuole una briscola!"};
    static const Line later={"DRIN!","Un piccione si gira.","Il cane ti ignora."};
    static const Line early={"Bar Gigi","Siamo già in cinque!","Hai portato il gioco?"};
    static const Line finale[]={
        {"Tu","Scusate il ritardo!","Ho portato il gioco."},
        {"Amico","Tranquillo. Abbiamo","già cominciato."},
        {"Tu","A cosa giocate?",""},
        {"Amico","Briscola.",""},
        {"Tu","Ma siete in cinque!",""},
        {"Amico","Sei.",""},
        {"Cane","Bau!",""}
    };
    if (page<1) return NULL;
    if (p->stage==INTRO) return page<=3 ? &intro[page-1] : NULL;
    if (p->stage==ENDING) return page<=7 ? &finale[page-1] : NULL;
    if (p->nearby==DOG && p->stage<READY) return page<=3 ? &locked[page-1] : NULL;
    if (p->nearby==BAR) return page==1 ? &early : NULL;
    if (p->nearby==BIKE) {
        if (page!=1) return NULL;
        if (p->stage==FIRST_RING) return &ring;
        return p->stage==READY && !bagAvailable(p) ? &ready : &later;
    }
    return dialogueLine(p->nearby,p->wins,page);
}
