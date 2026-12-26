#include "../src/save.h"
#include "../src/dialogue.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void tap(Piazza *p,int key)
{
    updatePiazza(p,key,0,42);
    updatePiazza(p,0,0,42);
}

static void resume(Piazza *p)
{
    char data[SAVE_SIZE];
    encodeGame(p,data);
    Piazza restored;
    assert(decodeGame(&restored,data));
    if (p->table.mode!=SELECT_OPPONENT) {
        data[strlen(data)-1]=0;
        assert(!decodeGame(&restored,data));
    }
    assert(p->stage==restored.stage && p->wins==restored.wins && p->page==restored.page);
    assert(p->x==restored.x && p->y==restored.y);
    Table *a=&p->table, *b=&restored.table;
    assert(usedPowers(a)==usedPowers(b));
    assert(a->mode==b->mode && a->hintsSeen==b->hintsSeen);
    if (a->mode!=SELECT_OPPONENT) {
        assert(a->opponent==b->opponent && a->selected==b->selected);
        assert(a->wag==b->wag && a->growl==b->growl && a->scratch==b->scratch);
        assert(a->fatherAt==b->fatherAt && a->trumpAt==b->trumpAt);
        assert(a->eliaAt==b->eliaAt && a->changedAt==b->changedAt && a->blockedAt==b->blockedAt);
        assert(a->bites==b->bites && a->classic==b->classic);
        assert(activePowers(a)==activePowers(b) && tableResult(a)==tableResult(b));
        assert(a->game.leader==b->game.leader);
        assert(a->game.remaining==b->game.remaining);
        for (int i=0;i<2;i++) {
            assert(a->game.score[i]==b->game.score[i]);
            assert(a->game.count[i]==b->game.count[i]);
            for (int j=0;j<a->game.count[i];j++) {
                Card c=a->game.hand[i][j], d=b->game.hand[i][j];
                assert(c.rank==d.rank && c.suit==d.suit);
            }
        }
        assert(!memcmp(a->game.taken,b->game.taken,sizeof a->game.taken));
    }
    *p=restored;
}

static Piazza visit(int npc)
{
    Piazza p=newPiazza();
    p.page=0;
    p.stage=READY;
    p.x=people[npc].x-16;
    p.y=people[npc].y;
    tap(&p,BUTTON_Z);
    assert(p.nearby==npc && p.page==1);
    return p;
}

static void conversations(void)
{
    for (int i=0;i<3;i++) {
        Piazza p=visit(i);
        const Line *before=dialogueLine(i,0,1);
        assert(before && before!=dialogueLine(i,1u<<i,1));
        for (int won=0;won<2;won++) {
            p.wins=won<<i;
            if (!p.page) tap(&p,BUTTON_Z);
            int pages=won && i!=DOG ? 4 : 3;
            for (int n=1;n<=pages;n++) {
                assert(p.page==n && dialogueLine(i,p.wins,n));
                resume(&p);
                tap(&p,BUTTON_Z);
            }
            assert(!p.page);
        }
        tap(&p,BUTTON_Z);
        tap(&p,BUTTON_X);
        assert(!p.page && p.table.mode==SELECT_OPPONENT);
    }
}

static void games(void)
{
    for (int i=0;i<3;i++) {
        Piazza p=visit(i);
        tap(&p,BUTTON_X);
        tap(&p,BUTTON_X);
        if (i!=DOG) {
            assert(p.table.mode==CHALLENGE);
            resume(&p);
            tap(&p,BUTTON_Z);
        }
        unsigned wins=0;
        for (int round=0;round<2;round++) {
            Briscola *g=&p.table.game;
            for (int trick=0;trick<20;trick++) {
                for (int k=0;k<2;k++) {
                    if ((g->leader ^ g->played)==1) updatePiazza(&p,0,1,1);
                    else {
                        tap(&p,LEFT);
                        resume(&p);
                        tap(&p,BUTTON_Z);
                    }
                    assert(g->played==k+1);
                    resume(&p);
                }
                if (p.table.mode==ELIA_DEMO || p.table.mode==FATHER_DEMO) tap(&p,BUTTON_Z);
                tap(&p,BUTTON_Z);
                resume(&p);
            }
            if (p.table.mode==THANKS) {
                assert(!wins && i!=DOG);
                for (int n=0;n<3;n++) tap(&p,BUTTON_Z);
            }
            assert(p.table.mode==RESULT);
            if (tableResult(&p.table)==0) wins |= 1u<<i;
            assert(p.wins==wins);
            tap(&p,round ? BUTTON_X : BUTTON_Z);
            resume(&p);
        }
        assert(p.table.mode==SELECT_OPPONENT);
    }
}

static void walk(Piazza *p,int key,int frames)
{
    for (int i=0;i<frames;i++) updatePiazza(p,key,1.0f/60,0);
    tap(p,0);
}

static void adventure(void)
{
    Piazza p=newPiazza();
    for (int i=1;i<=3;i++) {
        assert(p.stage==INTRO && p.page==i);
        resume(&p);
        while (p.stage==INTRO && p.page==i) updatePiazza(&p,0,1.0f/60,0);
    }
    walk(&p,LEFT,46);
    assert(p.nearby==ELIA);
    walk(&p,RIGHT,46);
    walk(&p,RIGHT,180);
    walk(&p,UP,60);
    assert(p.nearby==BAR);
    tap(&p,BUTTON_Z);
    assert(p.stage==SEARCH && p.page==1);
    tap(&p,BUTTON_X);
    walk(&p,DOWN,55);
    walk(&p,LEFT,145);
    assert(p.nearby==DOG);
    tap(&p,BUTTON_X);
    assert(p.page && p.table.mode==SELECT_OPPONENT);
    tap(&p,BUTTON_X);
    walk(&p,LEFT,81);
    assert(p.nearby==ELIA);
    tap(&p,BUTTON_Z);
    assert(!strcmp(storyLine(&p,p.page)->speaker,"Elia"));
    tap(&p,BUTTON_X);
    walk(&p,RIGHT,14);
    walk(&p,UP,36);
    walk(&p,LEFT,18);
    assert(p.nearby==BIKE);
    walk(&p,BUTTON_Z,60);
    assert(p.stage==FIRST_RING && p.page==1);
    resume(&p);
    tap(&p,BUTTON_Z);

    assert(p.stage==READY);
    resume(&p);
    tap(&p,BUTTON_X);
    walk(&p,RIGHT,18);
    walk(&p,DOWN,36);
    walk(&p,RIGHT,67);
    assert(p.nearby==DOG);
    // Play full matches through the input layer, using the dog's policy on both sides.
    for (unsigned seed=1;seed<=128 && !bagAvailable(&p);seed++) {
        updatePiazza(&p,BUTTON_X,0,seed);
        tap(&p,0);
        assert(p.table.mode==AT_TABLE);
        for (int i=0;i<20;i++) {
            Briscola *g=&p.table.game;
            for (int j=0;j<2;j++) {
                if (g->leader ^ g->played) updatePiazza(&p,0,1,seed);
                else {
                    int choice=chooseCard(g,DOG);
                    for (int k=0;k<choice;k++) tap(&p,RIGHT);
                    tap(&p,BUTTON_Z);
                }
            }
            tap(&p,BUTTON_Z);
        }
        assert(p.table.mode==RESULT);
        assert(bagAvailable(&p)==(p.table.game.score[0]>p.table.game.score[1]+biteBonus(&p.table,p.table.bites)));
        tap(&p,BUTTON_X);
    }
    assert(bagAvailable(&p));
    resume(&p);
    tap(&p,BUTTON_Z);
    assert(p.stage==CARRYING && !bagAvailable(&p));
    resume(&p);
    tap(&p,BUTTON_X);
    walk(&p,RIGHT,145);
    walk(&p,UP,55);
    assert(p.nearby==BAR);
    tap(&p,BUTTON_Z);
    for (int i=1;i<=7;i++) {
        assert(p.stage==ENDING && p.page==i);
        resume(&p);
        tap(&p,BUTTON_Z);
    }
    assert(p.stage==FINISHED);
    resume(&p);
    tap(&p,BUTTON_Z);
    assert(p.stage==ENDING);
    tap(&p,BUTTON_X);
    tap(&p,BUTTON_X);
    assert(p.stage==FINISHED && p.wins);
    tap(&p,BUTTON_Z);
    assert(p.stage==ENDING);
    assert(decodeGame(&p,"PLAY1 148 225 68 112 8 0 0") && p.stage==INTRO);
    assert(decodeGame(&p,"PLAY1 148 225 68 112 8 4 0") && bagAvailable(&p));
    assert(decodeGame(&p,"PLAY1 181 225 68 112 2 0 0 2 1529093356 0 0 0 .01!"));
    assert(p.stage==READY && p.table.game.played==2);
    resume(&p);
    assert(decodeGame(&p,"PLAY2 2 103 225 61 112 1 0 1"));
    assert(p.nearby==BIKE && p.stage==FIRST_RING);
    resume(&p);
    assert(decodeGame(&p,"PLAY2 1 82 178 40 112 1 0 2"));
    assert(p.nearby==ELIA && p.page==2);
    resume(&p);
    assert(decodeGame(&p,"PLAY2 1 75 178 33 112 1 0 0 0 42 0 0 0 .!"));
    assert(p.nearby==ELIA && p.table.mode==AT_TABLE);
    resume(&p);
    puts("OK: introduction, bell, dog challenge, pickup, bar, ending, replay and PLAY1 saves");
}

static void abilityReplay(void)
{
    bool after=false, before=false;
    for (unsigned seed=1;seed<100 && !(after && before);seed++) {
        Piazza p=visit(DOG);
        p.wins=BOTH;
        tap(&p,BUTTON_X);
        updatePiazza(&p,BUTTON_X,0,seed);
        tap(&p,0);
        Table *t=&p.table;
        while (t->mode==AT_TABLE) {
            Briscola *g=&t->game;
            if (activePowers(t)==NON_VALE) {
                tap(&p,BUTTON_N);
                if (t->mode==CHOOSE_TRUMP) {
                    resume(&p);
                    tap(&p,RIGHT);
                    resume(&p);
                    tap(&p,BUTTON_Z);
                }
                assert(t->hintsSeen & NON_VALE);
                resume(&p);
            } else if (activePowers(t)==CHANGE_SUIT) {
                tap(&p,BUTTON_C);
                assert(t->hintsSeen & CHANGE_SUIT);
                if (t->blockedAt || t->trumpAt) after=true;
                else before=true;
                resume(&p);
            } else if (g->played==2) {
                tap(&p,BUTTON_Z);
                resume(&p);
            } else if (g->leader ^ g->played) updatePiazza(&p,0,1,0);
            else tap(&p,BUTTON_Z);
        }
        assert(t->mode==RESULT);
        tap(&p,BUTTON_Z);
        assert(!t->blockedAt && !t->trumpAt && !t->changedAt && !t->bites);
    }
    assert(after && before);
    Piazza p;
    assert(decodeGame(&p,"PLAY3 3 181 225 68 112 2 3 0 2 1529093356 0 0 0 .01!"));
    assert(p.table.classic && !activePowers(&p.table));
    resume(&p);
    puts("OK: both power orders, effects before and after collection, classic saves");
}

static void lessons(void)
{
    for (int npc=ELIA;npc<=FATHER;npc++) {
        Piazza p=visit(npc);
        tap(&p,BUTTON_X);
        int wins=0, demos=0;
        for (unsigned seed=1;seed<100 && wins<2;seed++) {
            updatePiazza(&p,BUTTON_X,0,seed);
            tap(&p,0);
            if (!wins) {
                assert(p.table.mode==CHALLENGE);
                tap(&p,BUTTON_Z);
            }
            Table *t=&p.table;
            Briscola *g=&t->game;
            assert(t->mode==AT_TABLE);
            while (t->mode==AT_TABLE) {
                if (g->played==2) tap(&p,BUTTON_Z);
                else if (g->leader^g->played) updatePiazza(&p,0,1,0);
                else {
                    t->selected=chooseCard(g,FATHER);
                    tap(&p,activePowers(t)==CHANGE_SUIT ? BUTTON_C : BUTTON_Z);
                }
                if (t->mode==ELIA_DEMO || t->mode==FATHER_DEMO) {
                    demos++;
                    resume(&p);
                    tap(&p,BUTTON_Z);
                }
            }
            if (tableResult(t)==0 && !wins++) {
                assert(p.wins==(1u<<npc));
                TableMode pages[]={THANKS,UNLOCK,RULES};
                for (int i=0;i<3;i++) {
                    assert(t->mode==pages[i]);
                    resume(&p);
                    tap(&p,BUTTON_Z);
                }
            }
            assert(t->mode==RESULT);
            resume(&p);
            tap(&p,BUTTON_X);
            resume(&p);
        }
        assert(wins==2 && demos);
    }
    Piazza p;
    assert(decodeGame(&p,"PLAY4 3 181 225 68 112 2 3 0 0 0 0 2 1529093356 0 0 0 .01!"));
    assert(!p.table.hintsSeen);
    resume(&p);
    assert(decodeGame(&p,"PLAY5 3 181 225 68 112 2 3 0 3 0 1 0 0 0 2 1529093356 0 0 0 .01!"));
    assert(p.table.hintsSeen==CHANGE_SUIT && p.wins==BOTH);
    resume(&p);
    p=visit(DOG);
    assert(!storyLine(&p,4));
    p.wins=NON_VALE;
    assert(strstr(storyLine(&p,4)->first,"Non vale!"));
    p.page=4;
    resume(&p);
    puts("OK: challenge, demo, first unlock only, saved lessons and PLAY4/5 migration");
}

int main(void)
{
    lessons();
    abilityReplay();
    Piazza intro=newPiazza();
    for (int shot=HOME_SHOT;shot<=SQUARE_SHOT;shot++) {
        assert(intro.page==shot && intro.stage==INTRO);
        resume(&intro);
        int frames=0;
        const int expected[]={0,540,210,438};
        while (intro.page==shot && frames<600) {
            int keys=LEFT | (frames%2 ? BUTTON_X : BUTTON_Z);
            updatePiazza(&intro,keys,1.0f/60,0);
            frames++;
        }
        assert(frames>=expected[shot] && frames<=expected[shot]+1);
        assert(intro.x==MONUMENT_X && intro.y==MONUMENT_Y+33);
    }
    assert(intro.stage==SEARCH && intro.page==0);
    assert(!decodeGame(&intro,"PLAY3 0 148 225 68 112 8 0 4"));
    adventure();
    conversations();
    games();
    const char *path="build/story-test.save";
    Save save;
    Piazza p=visit(DOG), q;
    p.wins=3;
    tap(&p,BUTTON_Z);
    save=(Save){0};
    autosave(&save,&p,path,0,false);
    assert(!save.failed);
    loadGame(&save,&q,path);
    assert(!save.failed && q.page==2 && q.wins==3 && q.nearby==DOG);
    tap(&q,BUTTON_X);
    updatePiazza(&q,LEFT,.25f,0);
    tap(&q,BUTTON_X);
    tap(&q,BUTTON_Z);
    assert(q.wins==3 && q.stage==READY && !q.page);
    autosave(&save,&q,path,0,true);
    loadGame(&save,&p,path);
    assert(!save.failed && p.wins==3 && p.stage==READY);
    assert(!decodeGame(&p,"PLAY1 nan 0 0 0 8 0 0"));
    assert(!decodeGame(&p,"PLAY2 invalid"));
    assert(!decodeGame(&p,"PLAY1 148 225 68 112 8 0 3"));
    FILE *f=fopen(path,"wb");
    assert(f && fputs("PLAY2 unknown",f)>=0 && fclose(f)==0);
    loadGame(&save,&p,path);
    assert(save.unreadable);
    autosave(&save,&p,path,3,true);
    loadGame(&save,&q,path);
    assert(save.unreadable);
    // Only the confirmed New Game action replaces an unreadable slot.
    q=newPiazza();
    save=(Save){0};
    autosave(&save,&q,path,0,false);
    loadGame(&save,&q,path);
    assert(!save.unreadable && !save.failed && q.wins==0);
    assert(remove(path)==0);
    loadGame(&save,&p,path);
    assert(!save.failed && p.x==MONUMENT_X);
    autosave(&save,&p,"build/story-test.save/missing",0,false);
    assert(save.failed);
    puts("OK: dialogue branches, replay, rematches, autosave, reset, invalid data and I/O errors");
}
