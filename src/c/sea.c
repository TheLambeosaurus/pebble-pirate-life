#include "art.h"

static void gull(int x,int y,int phase) {
  int lift=(frame+phase)%12<5?3:1;
  for (int d=-1;d<=1;d+=2) {
    line(x,y,x+d*3,y-lift,INK);
    box(x+(d==1?3:-5),y-lift,3,1,INK);
  }
}

static void cloud(int x,int y,GColor c) {
  box(x-18,y,34,2,c);
  box(x-11,y-3,22,4,c);
  box(x-5,y-6,10,4,c);
  box(x-25,y+4,12,1,c);
  box(x+8,y+3,14,1,c);
}

void paint_sea(Encounter scene,int hour,int seed) {
  int horizon=SEA-15;
  bool night=hour>=20 || hour<5;
  bool dusk=hour<=7 || hour>=17;
  GColor zenith=night?NAVY:(dusk?C(550055,Black):C(0055AA,Black));
  GColor middle=night?C(0055AA,Black):(dusk?C(AA0055,Black):C(00AAFF,Black));
  GColor sky=night?C(5555AA,White):(dusk?C(FF5555,White):C(55AAFF,White));
  GColor lower=night?C(AA55AA,White):(dusk?PEACH:C(55FFFF,White));
  GColor mist=night?C(AAAAFF,White):(dusk?PAPER:FOAM);
  box(0,0,W,H,zenith);
  box(0,horizon-65,W,65,middle);
  box(0,horizon-54,W,54,sky);
  box(0,horizon-32,W,32,lower);
  box(0,horizon-11,W,11,mist);
  if (night) {
    for (int i=0;i<37;i++) {
      int x=(seed+41*i)%W,y=(19*i+7*seed)%58;
      if (y<19 && abs(x-W/2)<40) continue;
      if (y<54 && abs(x-W/2)<57) continue;
      dot(x,y,LIGHT);
      if ((frame/4+i)%6==0) {
        box(x-1,y,3,1,FOAM);
        box(x,y-1,1,3,FOAM);
      }
    }
  }
  int sun=scene==SAIL?W-26:W/2+PBL_IF_ROUND_ELSE(16,12);
  int alt=horizon-(night?35:dusk?18:31);
  int r=night?12:15;
  disc(sun,alt,r,PBL_IF_COLOR_ELSE(night?LIGHT:PAPER,INK));
  if (night) {
#if defined(PBL_BW)
    disc(sun,alt,10,LIGHT);
#endif
    disc(sun-4,alt-4,3,PBL_IF_COLOR_ELSE(FOAM,INK));
    disc(sun+5,alt+1,2,PBL_IF_COLOR_ELSE(FOAM,INK));
    disc(sun-1,alt+7,1,PBL_IF_COLOR_ELSE(FOAM,INK));
  } else {
    for (int j=0;j<3;j++)
      box(sun-r,alt+5+4*j,2*r+1,j==2?2:1,PBL_IF_COLOR_ELSE(dusk?C(FF5555,White):lower,LIGHT));
  }
  for (int i=0;i<3;i++) {
    int x=(seed+i*77+frame/5)%(W+45)-22;
    if (abs(x-sun)>r+12) {
#if defined(PBL_COLOR)
      cloud(x,horizon-42+14*i,night?middle:(dusk?PEACH:FOAM));
#else
      int y=horizon-42+14*i;
      cloud(x,y,INK);
      cloud(x,y-1,LIGHT);
#endif
    }
  }
  gull(scene==SAIL?25:W-32,horizon-48+sway(frame,28,3),0);
  gull(scene==SAIL?13:W-17,horizon-44+sway(frame+7,28,3),6);

  // Successive groups of distant, stair-stepped cliffs.
  for (int d=0;d<2;d++) {
    int altitude=12;
    for (int i=0;i<21;i++) {
      altitude+=(seed*3+i*17+d*13+i*i)%7-3;
      if (altitude>15) altitude=15;
      if (altitude<4) altitude=4;
      int ht=altitude*(21-i)/21+1;
      int x=d?W-3*i-3:3*i;
      box(x,horizon-ht,3,ht,PBL_IF_COLOR_ELSE(night?NAVY:(dusk?C(AA0055,Black):C(0055AA,Black)),INK));
      if (i<10) box(x,horizon-(10-i),3,10-i,night?INK:DEEP);
    }
  }

  GColor surf=night?C(0055AA,White):C(00AAAA,White);
  box(0,horizon,W,H-horizon,NAVY);
  box(0,horizon,W,13,surf);
  box(0,horizon,W,1,LIGHT);
  box(0,horizon+12,W,11,C(0055AA,Black));
  for (int i=0;i<9;i++) {
    int len=3+(i*5+frame/2)%15;
    box(sun-len/2+sway(frame+i*3,16,5),horizon+2*i+1,len,1,
        PBL_IF_COLOR_ELSE(i%2?PAPER:mist,INK));
  }
  for (int i=0;i<44;i++) {
    int x=(seed+73*i+frame*(1+i%2))%(W+12)-10;
    box(x,horizon+2+(13*i)%18,2+i%8,1,i%3?FOAM:NAVY);
  }
  for (int i=0;i<2;i++) {
    for (int x=0;x<W;x+=3) {
      int y=SEA+3+7*i+sway(x+3*frame+7*i,34,3)+sway(x-2*frame,47,2);
      box(x,y,3,9,i?NAVY:DEEP);
      if ((x/3+frame/2)%8<4) box(x,y,3,1,i?C(0055AA,White):FOAM);
    }
  }
}
