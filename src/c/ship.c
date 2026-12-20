#include "art.h"

// Skull with two crossed bones embroidered on the mainsail.
static void jolly_roger(int x,int y) {
  box(x-5,y-3,11,7,LIGHT);
  box(x-4,y-4,9,9,LIGHT);
  box(x-3,y-5,7,11,LIGHT);
  box(x-4,y-1,3,3,INK);
  box(x+2,y-1,3,3,INK);
  dot(x,y+2,INK);
  dot(x-1,y+5,INK);
  dot(x+1,y+5,INK);
  for (int d=-1;d<=1;d+=2) {
    line(x-7*d,y+7,x+7*d,y+11,LIGHT);
    box(x-8*d-1,y+6,3,2,LIGHT);
    box(x+8*d-1,y+10,3,2,LIGHT);
  }
}

static void flag(int x,int y) {
  for (int i=0;i<19;i++) {
    int top=y+sway(i-frame,17,2);
    int inset=i>12 && i<17?1:0;
    box(x-i,top+inset,1,6-inset*2,RUST);
    box(x-i,top+1+inset,1,4-inset*2,RED);
  }
}

// Curved square sails, dark leech, gold stitching and shaded folds.
static void sail(int x,int y,int half,int height,bool black) {
  int push=(frame/3)%4==0?1:2;
  for (int j=0;j<height;j++) {
    int bend=(4*push*j*(height-j))/(height*height);
    int radius=half+j/7;
    int left=x-radius+bend;
    box(left-1,y+j,2*radius+2,1,INK);
    box(left,y+j,2*radius,1,black?INK:PAPER);
    box(left,y+j,2,1,black?NAVY:WOOD);
    box(left+2*radius-2,y+j,2,1,black?RUST:PEACH);
    if (j==1 || j==height-2)
      box(left,y+j,2*radius,1,black?GOLD:PEACH);
    if (!black && j>1 && j<height-2) box(left+3,y+j,2,1,LIGHT);
  }
  box(x-half-3,y-2,2*half+7,2,INK);
  box(x-half-2,y-1,2*half+5,1,RUST);
}

void paint_ship(int x,int y) {
  int mast=x-4;
  // Fore and aft stays and ratlines.
  line(x-33,y-17,mast,y-65,INK);
  line(mast,y-65,x+40,y-20,INK);
  line(mast,y-65,x+20,y-50,INK);
  line(x+20,y-50,x+38,y-17,INK);
  line(x-24,y-47,mast,y-64,INK);
  for (int i=-1;i<2;i++) {
    box(mast+24*i,y-49,2,38,INK);
  }
  box(mast,y-71,2,59,INK);
  flag(mast-1,y-71);
  disc(mast+1,y-72,1,GOLD);
  sail(x-27,y-42,6,10,false);
  sail(x-27,y-29,7,10,false);
  sail(x+20,y-45,6,11,false);
  sail(x+20,y-31,8,14,false);
  sail(mast,y-59,10,12,false);
  sail(mast,y-44,12,25,true);
  jolly_roger(mast+1,y-35);

  // Rope ladders and a long bowsprit.
  for (int i=0;i<3;i++) {
    line(mast-5+i*5,y-19,mast-10+i*10,y-11,INK);
    line(mast-10,y-18+i*3,mast+10,y-18+i*3,INK);
  }
  line(x+20,y-11,x+43,y-21,INK);
  line(x+20,y-10,x+43,y-20,INK);
  line(x+33,y-7,x+43,y-21,INK);
  box(x-36,y-21,14,10,INK);
  box(x-35,y-20,12,6,RUST);
  box(x-37,y-22,16,2,INK);
  box(x-36,y-21,14,1,GOLD);
  for (int i=0;i<3;i++) box(x-34+4*i,y-18,2,3,PAPER);
  // Lantern hanging off the stern.
  line(x-36,y-21,x-39,y-24,INK);
  box(x-40,y-24,3,7,INK);
  box(x-39,y-22,1,3,PAPER);

  // Stepped gunwale, dark lower hull, brass gun ports.
  box(x-35,y-15,18,6,INK);
  box(x+22,y-15,16,6,INK);
  for (int j=0;j<13;j++) {
    int left=x-35+j/2;
    int right=x+37-(j*j/11);
    box(left,y-13+j,right-left,1,INK);
    if (j==1 || j==8) box(left+1,y-13+j,right-left-2,1,GOLD);
    if (j>=2 && j<8) box(left+1,y-13+j,right-left-2,1,RUST);
    if (j==10) box(left+1,y-13+j,right-left-2,1,WOOD);
  }
  for (int j=0;j<7;j++) {
    int gun=x-28+j*9;
    box(gun,y-10,6,4,WOOD);
    box(gun+1,y-10,4,3,INK);
    box(gun+1,y-7,4,1,PEACH);
  }
  box(x+30,y-15,6,3,GOLD);
  box(x+32,y-17,2,7,GOLD);
  for (int i=0;i<21;i++) {
    int dx=(17*i+frame*2)%83;
    int spray=dx<8?(8-dx)/2:0;
    box(x+35-dx,y-2+i%4-spray,2+i%5,1+i%2,i%3?LIGHT:FOAM);
  }
}
