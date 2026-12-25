#include "dialogue.h"
#include <stddef.h>

const Line *dialogueLine(int npc, unsigned wins, int page)
{
    static const Line scripts[3][2][4] = {
        [ELIA] = {
            {{"Elia","Cerchi il tuo cane?","Sta difendendo il titolo."},
             {"Elia","Due squilli di bici e","si siede per giocare."},
             {"Elia","Briscola. Se mi batti,","ti svelo un suo tic."}},
            {{"Elia","Due squilli per giocare.","Poi guarda la coda."},
             {"Elia","Se scodinzola, ha una","briscola in mano."},
             {"Elia","Cambio seme, una volta.","Se apre senza briscola,"},
             {"Elia","e perderesti 10 punti","o più, C fa briscola!"}}
        },
        [FATHER] = {
            {{"Padre","Gli ho insegnato io","a giocare."},
             {"Tu","A Elia?", ""},
             {"Padre","Al cane. Battimi e ti","insegno Non vale!"}},
            {{"Padre","Se si gratta un orecchio,","ha un asso o un tre."},
             {"Padre","Non vale! Premi N prima","di raccogliere le carte."},
             {"Padre","Fermi chi ti taglia,","anche con Cambio seme!"},
             {"Padre","Oppure fermi un morso.","Una volta a partita!"}}
        },
        [DOG] = {
            {{"Tu","Ridammi il sacchetto!","Mi aspettano al bar."},
             {"Cane","Grrr...", ""},
             {"Tu","Tre morsi da 14 punti","su prese da 4 o più?!"}},
            {{"Tu","Preso il sacchetto!","Corro al Bar Gigi."},
             {"Cane","Bau!", ""},
             {"Tu","No, niente rivincita.","Mi aspettano al bar!"}}
        }
    };
    if (npc<ELIA || npc>DOG || page<1 || page>4) return NULL;
    const Line *line=&scripts[npc][(wins>>npc)&1][page-1];
    return line->speaker ? line : NULL;
}

const Line *storyLine(const Piazza *p, int page)
{
    static const Line locked[]={
        {"Tu","Molla il sacchetto!","Ti do un biscotto."},
        {"Cane","Grrr...",""},
        {"Tu","Perché guardi la bici","di Elia?"}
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
    if (p->stage==INTRO) return NULL;
    if (p->stage==ENDING) return page<=7 ? &finale[page-1] : NULL;
    if (p->nearby==DOG && p->stage<READY) return page<=3 ? &locked[page-1] : NULL;
    if (p->nearby==BAR) return page==1 ? &early : NULL;
    if (p->nearby==BIKE) {
        if (page!=1) return NULL;
        if (p->stage==FIRST_RING) return &ring;
        return p->stage==READY && !bagAvailable(p) ? &ready : &later;
    }
    if (p->nearby==DOG && page==4 && !(p->wins & (1u<<DOG)) && (p->wins & NON_VALE)) {
        static const Line plan={"Tu","Non vale! Con N fermo","un taglio o un morso."};
        return &plan;
    }
    return dialogueLine(p->nearby,p->wins,page);
}
