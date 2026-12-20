#include "art.h"

static void frond(int x,int y,int dir,int len,int tilt) {
  for (int i=0;i<len;i++) {
    int dy=tilt*i/len + i*i/19 - i/2;
    int h=i<3?2:(i>len-4?2:5);
    if (i%3==0) h--;
    box(x+dir*i,y+dy,1,h+1,DEEP);
    box(x+dir*i,y+dy,1,h/2+1,C(00AA55,Black));
  }
}

static void palm(int x,int y,int dir,int h) {
  for (int i=0;i<h;i++) {
    int off=dir*i*i/(h*5);
    box(x+off-1,y-i,4,1,RUST);
    if (i%5!=0) box(x+off,y-i,2,1,WOOD);
  }
  x+=dir*h/5;
  y-=h;
  for (int d=-1;d<2;d+=2) {
    frond(x,y,d,14,1);
    frond(x,y,d,11,-6+sway(frame,18,2));
    frond(x,y,d,8,8);
    disc(x+d*2,y+3,2,RUST);
  }
}

static void island(int x,int y,bool treasure,int seed) {
  for (int i=0;i<13;i++) {
    int dx=i<8?i*2:16-(i-8)*4;
    box(x-21-dx,y-9+i,46+2*dx,1,i<8?PAPER:PEACH);
  }
  box(x-29,y+4,57,2,LIGHT);
  palm(x+7,y-8,1,34+seed%6);
  palm(x+3,y-8,-1,24+seed%5);
  if (!treasure) {
    box(x-16,y-31,2,24,INK);
    box(x-14,y-30,13,9,RED);
    line(x-11,y-28,x-6,y-24,INK);
    line(x-11,y-24,x-6,y-28,INK);
    return;
  }
  // Open chest and a fountain of coins.
  x-=7;
  box(x-10,y-19,20,17,INK);
  box(x-9,y-21,18,3,INK);
  box(x-8,y-19,16,16,WOOD);
  box(x-7,y-18,14,6,RUST);
  box(x-10,y-12,20,2,GOLD);
  for (int i=-1;i<=1;i++) box(x+7*i-1,y-12,3,10,PAPER);
  box(x-2,y-10,5,4,INK);
  dot(x,y-9,PAPER);
  for (int i=0;i<7;i++) {
    int age=(frame+i*3)%24;
    int cy=y-13-age*(24-age)/6;
    int cx=x+(i-3)*age/4;
    disc(cx,cy,2,RUST);
    box(cx-1,cy-1,3,3,PAPER);
    dot(cx,cy,WOOD);
  }
}

static void enemy(int x,int y) {
  box(x-1,y-45,2,39,INK);
  line(x,y-39,x-21,y-8,INK);
  line(x,y-39,x+20,y-8,INK);
  box(x,y-45,13,6,RED);
  box(x-12,y-33,25,2,INK);
  box(x-10,y-31,21,17,INK);
  box(x-9,y-31,19,16,PAPER);
  // Crown insignia on the navy's square sail.
  box(x-9,y-31,19,16,PBL_IF_COLOR_ELSE(RED,INK));
  for (int i=-1;i<=1;i++) box(x+5*i-1,y-26,3,6,PAPER);
  box(x-6,y-23,13,5,PAPER);
  box(x-4,y-21,9,1,RUST);
  disc(x,y-28,1,GOLD);
  for (int i=0;i<10;i++) {
    box(x-22+i,y-10+i,44-2*i,1,i==2?GOLD:INK);
  }
  for (int i=0;i<4;i++) box(x-12+i*7,y-6,3,2,LIGHT);
  box(x-18,y-1,39,2,LIGHT);
}

static void battle(int sx,int sy,int x,int y) {
  enemy(x,y);
  int age=frame%20;
  int from=sx+32, to=x-14;
  if (frame%40>=20) {
    from=x-18;
    to=sx+31;
  }
  if (age<12) {
    int cx=from+(to-from)*age/12;
    int cy=y-11-(age*(12-age))/4;
    disc(cx,cy,3,LIGHT);
    disc(cx,cy,2,INK);
  }
  int burst=age>=12?to:from;
  int t=age>=12?age-12:age;
  if (t<7) {
    for (int i=0;i<9;i++) {
      int dx=sway(i,9,3+t);
      int dy=sway(i+2,9,3+t)-t;
      disc(burst+dx,y-11+dy,2+i%3,t<4?RED:C(AAAAAA,Black));
    }
    disc(burst,y-11-t,5,t<4?GOLD:LIGHT);
    disc(burst,y-11-t,3,LIGHT);
  }
}

static void kraken(int x,int y) {
  GColor purple=C(AA0055,Black), pink=C(FF55AA,White);
  int rise=sway(frame,28,4);
  for (int d=-1;d<=1;d+=2) {
    for (int i=0;i<26;i++) {
      int dx=17+i/5+sway(i+frame*d,22,4);
      int u=x+d*dx,v=y-2*i;
      int r=5-(i/6);
      disc(u,v,r+1,INK);
      disc(u,v,r,purple);
      if (i%3==0) disc(u-d*(r-1),v,1,pink);
    }
  }
  y+=rise;
  disc(x,y-20,17,INK);
  disc(x,y-20,16,purple);
  box(x-16,y-19,33,16,purple);
  box(x-11,y-32,6,2,pink);
  for (int d=-1;d<=1;d+=2) {
    int eye=x+d*7;
    disc(eye,y-20,6,INK);
    disc(eye,y-20,5,PAPER);
    disc(eye-1,y-20,3,INK);
    line(x+d*2,y-22,x+d*14,y-28,INK);
    line(x+d*2,y-23,x+d*14,y-29,INK);
  }
  box(x-8,y-11,17,6,INK);
  for (int i=-1;i<=1;i++) {
    box(x+5*i-1,y-11,3,3,PAPER);
    box(x+5*i,y-8,1,1,PAPER);
  }
  for (int i=0;i<12;i++) box(x-25+4*i,y-4+i%3,6,2,FOAM);
}

void paint_encounter(Encounter scene,int x,int y,int seed) {
  int target=W-PBL_IF_ROUND_ELSE(33,31);
  switch (scene) {
    case BATTLE: battle(x,y,target,SEA-3+sway(frame+3,19,2)); break;
    case KRAKEN: kraken(target,SEA); break;
    case ISLAND: case TREASURE: island(target,SEA-3,scene==TREASURE,seed); break;
    default: break;
  }
}
