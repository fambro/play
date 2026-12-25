#include "save.h"
#include "dialogue.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <errno.h>
#include <stdlib.h>
#include <inttypes.h>

// Store only decisions. Replaying a maximum of forty moves rebuilds hands,
// scores and public memory without relying on struct layout or AI behaviour.
static void encode(const Piazza *p, char data[SAVE_SIZE], int version)
{
    int n=version==1 ? snprintf(data,SAVE_SIZE,"PLAY1 ") : snprintf(data,SAVE_SIZE,"PLAY%d %d ",version,(int)p->stage);
    n+=snprintf(data+n,SAVE_SIZE-n,"%.9g %.9g %d %d %d %u %d",p->x,p->y,
                   p->cameraX,p->cameraY,p->facing,p->wins,p->page);
    const Table *t=&p->table;
    if (version>=5) n+=snprintf(data+n,SAVE_SIZE-n," %u",t->hintsSeen);
    if (t->mode==SELECT_OPPONENT) return;
    const Briscola *g=&t->game;
    if (version>=6)
        n+=snprintf(data+n,SAVE_SIZE-n," %d %d",t->fatherAt,t->trumpAt);
    if (version>=5)
        n+=snprintf(data+n,SAVE_SIZE-n," %d %d",t->eliaAt,t->mode==CONFIRM_EXIT ? AT_TABLE : t->mode);
    if (version>=4)
        n+=snprintf(data+n,SAVE_SIZE-n," %d %d %d",t->classic,t->changedAt,t->blockedAt);
    snprintf(data+n,SAVE_SIZE-n," %d %" PRIu32 " %d %d %d .%s!",
             (int)t->opponent,g->dealSeed,g->starter,g->tricks,t->selected,g->moves);
}

void encodeGame(const Piazza *p, char data[SAVE_SIZE])
{
    encode(p,data,6);
}

bool decodeGame(Piazza *out, const char *data)
{
    Piazza p=newPiazza();
    if (strncmp(data,"PLAY",4) || data[4]<'1' || data[4]>'6' || data[5]!=' ') return false;
    int version=data[4]-'0';
    bool legacy=version==1;
    int page, used=0, prefix=6, stage=SEARCH;
    if (!legacy && (sscanf(data+6,"%1d %n",&stage,&prefix)!=1 || stage>FINISHED)) return false;
    if (!legacy) prefix+=6;
    p.stage=stage;
    if (sscanf(data+prefix,"%16f %16f %4d %4d %2d %2u %2d%n",&p.x,&p.y,
               &p.cameraX,&p.cameraY,&p.facing,&p.wins,&page,&used)!=7) return false;
    used+=prefix;
    // Versions 1 and 2 placed Elia where the bicycle is now.
    bool oldElia=version<3 && hypotf(p.x-bicycle.x,p.y-bicycle.y)<=22;
    bool oldBike=version<3 && fabsf(p.x-people[ELIA].x)<=22 && fabsf(p.y-people[ELIA].y)<=15;
    if (!isfinite(p.x) || !isfinite(p.y) || (!validPosition(p.x,p.y) && !oldElia && !oldBike) ||
        (p.facing!=LEFT && p.facing!=RIGHT && p.facing!=UP && p.facing!=DOWN) ||
        p.wins>7 || page<0) return false;
    locatePlayer(&p);
    if (oldElia) p.nearby=ELIA;
    else if (oldBike) p.nearby=BIKE;
    if (legacy && ((p.wins & (1u<<DOG)) || (p.nearby==DOG && data[used]))) p.stage=READY;
    if (legacy && p.nearby<0 && page) return false;
    if (p.stage==INTRO) {
        if (page<HOME_SHOT || page>SQUARE_SHOT) return false;
    } else if (page && !storyLine(&p,page)) return false;
    if (p.stage==ENDING && !page) return false;
    if (p.stage>=ENDING && p.nearby!=BAR) return false;
    if (p.stage==FINISHED && page) return false;
    if ((p.stage>=CARRYING && !(p.wins & (1u<<DOG))) ||
        (p.stage<READY && (p.wins & (1u<<DOG)))) return false;
    p.page=page;
    if (version>=5) {
        int length=0;
        if (sscanf(data+used," %1u%n",&p.table.hintsSeen,&length)!=1 ||
            (p.table.hintsSeen & ~(p.wins & BOTH))) return false;
        used+=length;
    }
    if (data[used]) {
        int npc, starter, tricks, selected, offset=0;
        uint64_t seed;
        const char *rest=data+used;
        int father=0, trump=0;
        if (version>=6) {
            int length=0;
            if (sscanf(rest," %2d %2d%n",&father,&trump,&length)!=2 ||
                father<0 || father>20 || trump<0 || trump>20) return false;
            rest+=length;
        }
        int elia=0, mode=0;
        if (version>=5) {
            int length=0;
            if (sscanf(rest," %2d %2d%n",&elia,&mode,&length)!=2 || elia<0 || elia>20 ||
                (version==5 && mode>RULES)) return false;
            rest+=length;
        }
        int classic=1, change=0, block=0, extra=0;
        if (version>=4) {
            if (sscanf(rest," %1d %2d %2d%n",&classic,&change,&block,&extra)!=3 ||
                classic>1 || change<0 || block<0 || change>20 || block>20) return false;
            rest+=extra;
        }
        if (page || sscanf(rest," %2d %10" SCNu64 " %2d %2d %2d .%n",
            &npc,&seed,&starter,&tricks,&selected,&offset)!=5 || !offset ||
            npc!=p.nearby || npc<0 || npc>DOG || (npc==DOG && p.stage<READY) || seed>UINT32_MAX || starter<0 || starter>1 ||
            tricks<0 || tricks>20 || selected<0 || selected>2) return false;
        const char *moves=rest+offset;
        int n=(int)strlen(moves)-1;
        if (n<0 || moves[n]!='!') return false;
        if (n>40 || n<2*tricks || n>2*tricks+2) return false;
        Table *t=&p.table;
        t->opponent=npc;
        t->mode=AT_TABLE;
        t->powers=p.wins & BOTH;
        t->classic=classic;
        t->delay=.7f;
        Briscola *g=&t->game;
        *g=dealBriscola((uint32_t)seed,starter);
        for (int i=0;i<n;i++) {
            int index=moves[i]-'0';
            if (g->played==1 && elia==g->tricks+1) {
                if (!eliaChangeSuit(t,index)) return false;
            } else if (g->played==1 && change==g->tricks+1) {
                t->selected=index;
                if (!changeSuit(t)) return false;
            } else if (!playCard(g,g->leader ^ g->played,index)) return false;
            if (g->played==2) {
                if (father==g->tricks+1 && !blockTrump(t,1)) return false;
                if (trump==g->tricks+1 && !blockTrump(t,0)) return false;
                if (block==g->tricks+1 && !blockBite(t)) return false;
                if (g->tricks<tricks && !takeTrick(t)) return false;
            }
        }
        if (t->fatherAt!=father || t->trumpAt!=trump) return false;
        if (t->eliaAt!=elia || t->changedAt!=change || t->blockedAt!=block) return false;
        t->mode=tricks==20 ? RESULT : AT_TABLE;
        if (version>=5 && mode!=(int)t->mode) {
            if (mode==CHALLENGE) {
                if (n || npc==DOG || (p.wins & (1u<<npc))) return false;
            } else if (mode==ELIA_DEMO) {
                if (g->played!=2 || elia!=tricks+1) return false;
            } else if (mode==FATHER_DEMO) {
                if (g->played!=2 || father!=tricks+1) return false;
            } else if (mode==CHOOSE_TRUMP || mode==CHOOSE_BITE) {
                if (blockOptions(t)!=(STOP_TRUMP|STOP_BITE)) return false;
            } else if (mode==THANKS || mode==UNLOCK || mode==RULES) {
                if (npc==DOG || !(p.wins & (1u<<npc)) || tableResult(t)!=0) return false;
            } else return false;
            t->mode=mode;
        }
        t->selected=selected;
        if (g->played<2 && tricks<20 && selected>=g->count[0] &&
            (g->leader ^ g->played)==0) return false;
        tableSignals(t);
    }
    // Reject malformed, truncated or noncanonical fields before committing.
    char check[SAVE_SIZE];
    encode(&p,check,version);
    if (strcmp(data,check)) return false;
    if (oldElia || oldBike) {
        if (page || data[used] || !validPosition(p.x,p.y)) {
            Spot target=oldElia ? people[ELIA] : bicycle;
            p.x=target.x;
            p.y=target.y+12;
        }
        locatePlayer(&p);
    }
    if (legacy && !p.wins && !page && !data[used] && p.x==MONUMENT_X && p.y==MONUMENT_Y+33)
        p=newPiazza();
    if (version<6) p.table.hintsSeen &= ~NON_VALE;
    *out=p;
    return true;
}

#ifdef PLATFORM_WEB
#include <emscripten/emscripten.h>
EM_JS(int, readSave, (const char *path, char *data, int size), {
    try {
        const s=localStorage.getItem(UTF8ToString(path));
        if (s===null) return 0;
        if (!s || lengthBytesUTF8(s)>=size) return -1;
        stringToUTF8(s,data,size);
        return 1;
    } catch (e) { return -1; }
});
EM_JS(int, writeSave, (const char *path, const char *data), {
    try {
        localStorage.setItem(UTF8ToString(path),UTF8ToString(data));
        return 1;
    } catch (e) { return 0; }
});
#else
static int readSave(const char *path,char *data,int size)
{
    FILE *f=fopen(path,"rb");
    if (!f) return errno==ENOENT ? 0 : -1;
    size_t n=fread(data,1,size,f);
    bool ok=n>0 && n<(size_t)size && !ferror(f) && !memchr(data,0,n);
    fclose(f);
    if (!ok) return -1;
    data[n]=0;
    return 1;
}

static bool writeSave(const char *path,const char *data)
{
    char tmp[1024];
    if (snprintf(tmp,sizeof tmp,"%s.tmp",path)>=(int)sizeof tmp) return false;
    FILE *f=fopen(tmp,"wb");
    if (!f) return false;
    bool ok=fputs(data,f)>=0;
    if (fclose(f)!=0) ok=false;
    if (ok && rename(tmp,path)==0) return true;
    remove(tmp);
    return false;
}
#endif

void loadGame(Save *save,Piazza *p,const char *path)
{
    *p=newPiazza();
    *save=(Save){0};
    int status=readSave(path,save->last,SAVE_SIZE);
    if (status<0 || (status==1 && !decodeGame(p,save->last))) {
        save->last[0]=0;
        save->unreadable=true;
    }
}

void autosave(Save *save,const Piazza *p,const char *path,float dt,bool force)
{
    // A bad or newer save must survive until an explicit restart.
    if (save->unreadable) return;
    save->elapsed+=dt;
    if (!force && save->failed && save->elapsed<2) return;
#ifndef PLATFORM_WEB
    // Limit disk writes while walking. Stopping or interacting flushes immediately.
    if (!force && p->walk && !p->page && p->table.mode==SELECT_OPPONENT &&
        save->elapsed<.5f) return;
#endif
    char data[SAVE_SIZE];
    encodeGame(p,data);
    if (!strcmp(data,save->last)) { save->failed=false; return; }
    save->elapsed=0;
    save->failed=!writeSave(path,data);
    if (!save->failed) strcpy(save->last,data);
}
