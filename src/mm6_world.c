/* Native D284/D29B terrain, including the shared metatile replacement bitmap. */
#include "mm6_world.h"
#include "mm6_edge.h"
#include "mm6_proto.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_crossover5.h"
#include "mm6_crossover9.h"
#include "mm6_enemies.h"
#include "mm6_enemies9x.h"
#include "mm6_sprites.h"
#include "mm6_tall.h"
#include "mm6_layer4.h"
#include "mm6_crossover4.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "cyc_ring.h"
#include "cyc_core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define R(a) cyc_mod_peek((uint16_t)(a))
static FILE *s_audit;
static int s_reported;
enum { PAGES=64 };                                             /* that a picture may show */
/* Stage data as the CPU reads it: the crossover's stages live in alias banks (>= 64) and reach
 * MM6's tables through PRG read redirects and overrides, which a read of the stock image misses
 * (wrong room bounds: the widescreen picture jumped sideways on MM2 stages). */
static int prg(unsigned bank,unsigned address){
    int v=cyc_mod_prg_bank_read((uint8_t)bank,(uint16_t)address);
    return v>=0?v:(int)mm6_controls_prg(bank,address);
}
#define mm6_controls_prg(bank,address) prg((bank),(address))
static int stage_byte(int address){return mm6_controls_prg(address<0xA000?0x3A:0x3B,address);}
int mm6_world_actor(int index,Mm6WorldActor *out){
    int pages=R(0x74)|(R(0x75)<<8),xs=R(0x78)|(R(0x79)<<8);
    int ys=R(0x7C)|(R(0x7D)<<8),types=R(0x7E)|(R(0x7F)<<8),count=xs-pages;
    if(!out || pages<0x8000 || types+count>0xC000 || count<1 || count>128 || ys-xs!=count || types-ys!=count || index<0 || index>=count)return 0;
    int page=stage_byte(pages+index);if(page>=128)return 0;
    out->kind=(uint8_t)stage_byte(types+index);out->y=(uint8_t)stage_byte(ys+index);
    out->x=(uint16_t)(page*256+stage_byte(xs+index));return 1;
}
/* A room that scrolls in from the right and whose page is not the next one (mm6x4_passage; issue 77: Dive Man's shaft lay beside the
 * picture). While it is drawn the pages go on from the one he leaves, s_from, as he sees them: those past it are s_skip further on. */
static int s_from,s_skip;
static int real_page(int page){return s_skip && page>s_from?page+s_skip:page;}
static int on7(void){return mm6x_is_mm7(mm6_crossover_stage_art(NULL,NULL));}   /* in one of MM7's stages: a page in the middle of a row has a record (3) for its way up or down */
static int bounds(int *left,int *right,int drawing){
    if(!left || !right || R(0x51)>=16 || R(0x58) || R(0x59))return 0;
    int pages=R(0x74)|(R(0x75)<<8),xs=R(0x78)|(R(0x79)<<8);
    int ys=R(0x7C)|(R(0x7D)<<8),types=R(0x7E)|(R(0x7F)<<8),count=xs-pages;
    if(pages<0x8000 || types+count>0xC000 || count<1 || count>128 || ys-xs!=count || types-ys!=count)return 0;
    int start=-1,page=R(0x57)-s_skip;
    for(int i=0;i<count;i++){
        int p=stage_byte(pages+i);if(p>=128)break;
        if(stage_byte(types+i)!=128)continue;
        int id=stage_byte(ys+i);if(id>=128)return 0;
        int ptr=mm6_controls_prg(0x39,0x82EB+id)|(mm6_controls_prg(0x39,0x836B+id)<<8);
        if(ptr<0x8000 || ptr>=0xA000){                            /* a Robot Master's room ($0A): one screen, and no exits to read */
            start=-1;if(drawing && p==page){*left=p*256;*right=(p+1)*256;return 1;}
            continue;
        }
        int flags=mm6_controls_prg(0x39,ptr);if(flags>=128)flags=mm6_controls_prg(0x39,ptr+2);
        if(flags==1)start=p;
        else if(flags==3 && start>=0 && on7())continue;
        else if(flags==2){
            if(start>=0 && page>=start && page<=p){*left=start*256;*right=(p+1)*256;return 1;}
            start=-1;
        }else{
            start=-1;if(p==page){*left=p*256;*right=(p+1)*256;return 1;}
        }
    }
    return 0;
}
int mm6_world_bounds(int *left,int *right){return bounds(left,right,0);}
int mm6_world_room(int *left,int *right){return bounds(left,right,1);}     /* a Robot Master's room too: one screen */
/* drawing: 1 a column may be pending, 2 and a Robot Master's room counts (the picture only, nothing in play goes by it) */
static int geometry(int width,int drawing,int *camera,int *left,int *lo,int *hi){
    if(!camera || !left || width<256 || width>864 || (!drawing && R(0x60)) || !bounds(lo,hi,drawing==2))return 0;
    *camera=((R(0x57)-s_skip)<<8)|R(0x56);*left=*camera-(width-256)/2;
    if(*hi-*lo<width)*left=*lo-(width-(*hi-*lo))/2;
    else{if(*left<*lo)*left=*lo;if(*left+width>*hi)*left=*hi-width;}
    return 1;
}
int mm6_world_geometry(int width,int *camera,int *left,int *lo,int *hi){return geometry(width,0,camera,left,lo,hi);}
int mm6_world_drawn(int width){int camera,left,lo,hi;return geometry(width,1,&camera,&left,&lo,&hi);}   /* (a column may be pending) */
void mm6_world_sides(int width,int *l,int *r){                 /* px of the room shown left / right of the console's 256 */
    int camera,left,lo,hi;*l=*r=0;if(!geometry(width,1,&camera,&left,&lo,&hi))return;
    int a=left>lo?left:lo,b=left+width<hi?left+width:hi;if(a<camera)*l=camera-a;if(b>camera+256)*r=b-camera-256;
}
void mm6_world_margins(int width,int *l,int *r){               /* px of the picture left / right of them, the walls beside a narrow room too */
    int camera,left,lo,hi;*l=*r=0;if(!geometry(width,1,&camera,&left,&lo,&hi))return;
    if(left<camera)*l=camera-left;if(left+width>camera+256)*r=left+width-camera-256;
}
/* pages: MM6 has 32; MM10's longest stages go on in the maps of their last parts, where those pages are the first ones again */
static int stage_tile(int x,int y,Mm6WorldTile *out,int pages){
    int stage=R(0x51),art=R(0x6E),map=R(0x6F),base=R(0x52)|(R(0x53)<<8);
    if(!out || stage>=16 || x<0 || x>=pages*256 || y<0 || y>255 || base<0xA000 || base+0x7FF>=0xC000)return 0;
    int cell=base+((y>>5)<<8)+((x>>5)&255);
    int block=mm6_controls_prg(map,cell),quadrant=((x>>4)&1)|((y>>3)&2);
    int meta=mm6_controls_prg(art,(R(0x67)<<8)+(R(0x66)&252)+block*4+quadrant);
    int replaced=R(0x340+(meta>>3))&mm6_controls_prg(0x3E,0xDFB1+(meta&7));
    /* D1FB/D31E temporarily advance63 while emitting a row/column. Its
     * stage-table origin is stable even if an NMI stops inside that routine. */
    int tiles=mm6_controls_prg(0x3E,0xDF61+stage);
    int plane=((x>>3)&1)|((y>>2)&2),tile_base=(replaced?0x9B:tiles)+plane;
    int flags=mm6_controls_prg(art,(replaced?0x9F00:(tiles+4)*256)+meta);
    out->tile=(uint8_t)mm6_controls_prg(art,tile_base*256+R(0x62)+meta);
    out->palette=(uint8_t)(flags&3);out->metatile=(uint8_t)meta;out->flags=(uint8_t)flags;return 1;
}
int mm6_world_tile(int x,int y,Mm6WorldTile *out){return stage_tile(x,y,out,32);}
/* The same for the picture, where nothing changes while it is drawn: each tile is looked up once (its eight reads go through the
 * mods' redirects, and a line asked for them again for every one of its tiles). picture_new() before the first of a picture. */
static uint32_t s_picture=1;
static int s_mm7=-1;                                            /* the stage, one of MM7's; -1: another */
static int s_mm5=-1;                                            /* the same for MM5's */
static int s_gemini;                                            /* Gemini Man's stage or Doc Gemini's (their sky has a planet, mm6x_gemini_sky), else 0 */
static int s_mm9=-1;                                            /* the same for MM9's, MM10's and MM7's */
/* [MM7] the pages beside the camera's (two to a side) in their own colours, while its own are as they should be (not in a fade) */
static uint32_t s_beside[5][16];static int s_beside_at=-9;
static int s_fade=-1;                                           /* [MM4] the page whose hidden blocks fade in (Drill Man's stage), -1: none. In the map they have their last colours; the other pages' wait in the row that fades */
static int s_mm4=-1,s_dark4;                                    /* one of MM4's eight stages, and how dark a fade is now; -1: another, or other colours are up (the menu's) */
static int s_lit=-1;                                            /* [MM10] the stage, while blocks in it blink white (mm6_en9x_lit); -1: none do */
/* MM5: a room that changes its colours on the way (Napalm Man's cave: the ground on its first screen went dark with the last one's, issue 85) */
static uint32_t faded5(uint8_t c,int fade){const int d=c-fade;return cyc_render_color_value(d<0?15:d&63);}
/* how much darker than room (its colours; still: its rows that stand still, any: those the console may be about to change) the picture is
 * now, in a fade: 0 to $40; more: other colours are up, the menu's */
static int as_dark(const uint8_t *room,int rows,int fade){
    for(int i=0;i<16;i++)if(i&3 && rows>>(i>>2)&1 && cyc_render_color(i)!=faded5(room[i],fade))return 0;
    return 1;
}
static int fade5(const uint8_t *room,int still,int any){
    int fade=0,rows=still&~any;
    while(fade<=0x40 && !as_dark(room,rows,fade))fade+=16;      /* as dark as the rows that never change are now, in a fade */
    if(!rows){                                                  /* (every row changes: as dark as they are now) */
        rows=still;for(fade=0;fade<0x40 && !as_dark(room,rows,fade);)fade+=16;
        if(fade==0x40 && !as_dark(room,rows,fade))fade=0;
    }
    while(fade && fade<0x40 && as_dark(room,rows,fade+16))fade+=16;   /* (all of it black: to the end, for what is brighter beside it) */
    return fade;
}
static void beside5(int k,int cam){
    uint8_t c[5][16];int rows[5],any=0,fade;
    const int still=mm6x5_colours(k,cam,0,c[2]);if(still<0)return;
    for(int p=0;p<5;p++)if(p!=2){rows[p]=mm6x5_colours(k,cam-2+p,p-2,c[p]);if(rows[p]>0)any|=rows[p];}
    if(!any)return;
    rows[2]=any;                                                /* (the console's own colours come a frame after the camera) */
    fade=fade5(c[2],still,any);
    if(fade>0x40)return;                                        /* the menu's */
    for(int p=0;p<5;p++)for(int i=0;i<16;i++)s_beside[p][i]=i&3 && rows[p]>0 && rows[p]>>(i>>2)&1?faded5(c[p][i],fade):cyc_render_color(i);
    s_beside_at=cam-2;
}
/* MM2's Air Tikis outside the console's picture, each as it is itself: not faded in yet, or in its colours (mm6_enemies_air.c; issue 134) */
static struct { int x,pal; uint32_t c[4]; } s_tiki[8];static int s_tikis;
static void tikis(int k){
    static const uint8_t lit[4]={0x21,0x30,0x15,0x0F};int fade=0,x,pal,is;s_tikis=0;
    if(mm6x_mm2_stage(k)!=1)return;
    while(fade<=0x40 && cyc_render_color(0)!=faded5(0x21,fade))fade+=16;   /* as dark as the sky is now, in a fade */
    if(fade>0x40)return;                                        /* the menu's */
    for(int i=0;s_tikis<8 && (is=mm6_enemies_tiki(i,&x,&pal))>=0;i++)if(is){
        s_tiki[s_tikis].x=x;s_tiki[s_tikis].pal=pal;
        for(int e=0;e<4;e++)s_tiki[s_tikis].c[e]=is==2?faded5(lit[e],fade):cyc_render_color(0);
        s_tikis++;
    }
}
static void picture_new(void){
    if(!++s_picture)s_picture=1;
    const int k=mm6_crossover_stage_art(NULL,NULL),cam=R(0x57);
    tikis(k);s_mm7=mm6x_is_mm7(k)?k:-1;s_mm9=mm6x_x9_stage(k)>=0?k:-1;s_mm5=mm6x_is_game(k,5) && mm6x5_tiles_now(k)?k:-1;s_gemini=k>=0 && mm6x_gemini_stars(k)?k:0;s_beside_at=-9;
    s_fade=mm6x4_fading(k);
    uint8_t room4[16];const int still4=mm6x4_colours(k,room4);s_mm4=still4<0?-1:k;
    if(still4>=0 && (s_dark4=fade5(room4,still4,0))>0x40)s_mm4=-1;
    s_lit=mm6x_is_mm10(k) && mm6_en9x_lit(k,-1,0,0,NULL,NULL)?k:-1;
    if(mm6x_is_game(k,5)){beside5(k,cam);return;}
    uint8_t c[16];const int own=s_mm7<0?-1:mm6x7_colours(k,cam,c);if(own<0)return;
    for(int i=0;i<16;i++)if(i&3 && own>>(i>>2)&1 && cyc_render_color(i)!=cyc_render_color_value(c[i]))return;
    for(int p=0;p<5;p++){
        const int rows=p==2?0:mm6x7_colours(k,cam-2+p,c);
        for(int i=0;i<16;i++)s_beside[p][i]=rows>0 && i&3 && rows>>(i>>2)&1?cyc_render_color_value(c[i]):cyc_render_color(i);
    }
    s_beside_at=cam-2;
}
/* [MM4] A stage changes its colours on the way, by commands at places of it that take effect as the 256 px reach them, and with a room:
 * past the 256 px the next part was in this one's (Bright Man's lamps and pillars, the ground beside Toad Man's snail; F9 reports
 * 072255, 072944, 074607, 071220). Each place in its own, moving if they do, and as dark as the picture is now. */
static uint32_t zone_color(int wx,int entry){
    static uint32_t of[PAGES][16][16],at[PAGES][16];const int page=wx>>8,col=(wx>>4)&15;
    if(wx<0 || page>=PAGES || !(entry&3))return cyc_render_color(entry);
    if(at[page][col]!=s_picture){
        uint8_t c[16];const int rows=mm6x4_zone(s_mm4,page,col,(unsigned)cyc_ring_frame,c)&~(page==s_fade?4:0);at[page][col]=s_picture;
        for(int i=0;i<16;i++)of[page][col][i]=i&3 && rows>>(i>>2)&1?faded5(c[i],s_dark4):cyc_render_color(i);
    }
    return of[page][col][entry];
}
/* entry of the BG's colours at stage x wx, outside the console's picture */
static uint32_t side_color(int wx,int entry){
    if(s_mm4>=0)return zone_color(wx,entry);
    for(int i=0;i<s_tikis;i++)if(entry>>2==s_tiki[i].pal && entry&3 && wx>=s_tiki[i].x-48 && wx<s_tiki[i].x+48)return s_tiki[i].c[entry&3];
    const int p=(wx>>8)-s_beside_at;
    return s_beside_at>-9 && p>=0 && p<5?s_beside[p][entry]:cyc_render_color(entry);
}
/* the same for the two players' halves (mm6_view.c): each of them may be on another page than the console's camera */
void mm6_world_colors(void){picture_new();}
uint32_t mm6_world_color(int wx,int entry){return entry?side_color(wx,entry):cyc_render_color(0);}
/* [MM7] what the stage draws into its background over the map (mm6_en9x_cell): its tiles are in the console's own slots */
static int s_plain;                                             /* 1: the stage as it is without him (block_color) */
static int over7(int x,int y,Mm6WorldTile *t){
    uint8_t q[4],pal;
    if(s_mm7<0 || s_plain || x<0 || y<0 || !mm6x7_lent() || !mm6_en9x_cell(s_mm7,x>>8,(x>>4)&15,y>>4,q,&pal))return 0;
    if(t){t->tile=q[((y>>3)&1)*2+((x>>3)&1)];t->palette=pal;}
    return 1;
}
static int picture_tile(int x,int y,Mm6WorldTile *out){
    static struct { uint32_t at; uint8_t found; Mm6WorldTile t; } seen_[PAGES*32][32];
    if(!out || x<0 || x>=PAGES*256 || y<0 || y>255)return 0;
    if(seen_[x>>3][y>>3].at!=s_picture){
        Mm6WorldTile *t=&seen_[x>>3][y>>3].t;
        const int back=mm6_crossover_part_lend(x>>8);   /* (a long stage's map comes in parts; F9 report a6f05b) */
        seen_[x>>3][y>>3].found=s_mm7>=0 && mm6x7_beyond(s_mm7,x,y,&t->tile,&t->palette)?t->metatile=t->flags=0,1:(uint8_t)stage_tile(real_page(x>>8)<<8|(x&255),y,t,PAGES);seen_[x>>3][y>>3].at=s_picture;
        mm6_crossover_part_back(back);
        if(seen_[x>>3][y>>3].found)over7(x,y,t);
        if(s_gemini && seen_[x>>3][y>>3].found && (x>>8)==1 && !R(0x57) && !R(0x56))mm6x_gemini_sky(s_gemini,x,y,&t->tile,&t->palette);   /* (the sky before it is a layer of its own) */
        uint8_t q[4],pal;int on=0;
        if(s_fade>=0 && x>>8==s_fade && seen_[x>>3][y>>3].found && t->palette==1 && mm6_crossover_cell_on(18,x>>8,(x>>4)&15,y>>4,&on) && on)t->palette=2;
        if(seen_[x>>3][y>>3].found && s_lit>=0 && mm6_en9x_lit(s_lit,x>>8,(x>>4)&15,y>>4,q,&pal)){t->tile=q[((y>>3)&1)*2+((x>>3)&1)];t->palette=pal;}
    }
    if(seen_[x>>3][y>>3].found)*out=seen_[x>>3][y>>3].t;
    return seen_[x>>3][y>>3].found;
}
/* A line's X in the stage: its scroll, taken to the camera's page. The nametables hold two pages side by side, or (MM6's
 * stages: horizontal mirroring) one that the room scrolls round in, which gives no more than the X inside a page: then the
 * nearest one to the camera (taking it for two pages, every other page's margins came from the page before). */
int en_nt_wraps(const uint8_t *ci);                            /* mm6_enemies.c */
static int ring(void){
    size_t len=0;const uint8_t *ci=cyc_ppu_ciram(&len);
    return !ci || len<0x800 || en_nt_wraps(ci)?256:512;
}
/* the cell the nametables have at a place of the console's picture (under its left-eight mask) */
static void shown(int y,int nx,Mm6WorldTile *t){
    int x=cyc_render_line_scroll_x(y)+nx,v=cyc_render_line_scroll_y(y),sy=v%240,nt=0x2000|(((x>>8)&1)<<10)|(((v/240)&1)<<11);x&=255;
    t->tile=cyc_render_nametable((uint16_t)(nt+(sy/8)*32+x/8));
    t->palette=(uint8_t)((cyc_render_nametable((uint16_t)(nt+0x3C0+(sy/32)*8+x/32))>>(((sy&16)?4:0)+((x&16)?2:0)))&3);
}
static int stage_key(void){int k=mm6_crossover_stage_art(NULL,NULL);return k<0?-1-R(0x51):k;}
static int door_art(const Mm6WorldTile *t),blank(int y,const Mm6WorldTile *t);
/* byte i of a tile at stage x wx in line y. [MM7] its stages have more tiles than CHR-RAM: what it has now is for the console's picture. */
static int tile_byte(int wx,int y,int tile,int i){
    const uint8_t *own=s_gemini==10 && tile>=128 && wx<8*256 && R(0x57)>=8?mm6x_gemini_tile(tile):s_mm5>=0?mm6x5_tile(s_mm5,wx>>8,(wx>>8)-R(0x57),tile):s_mm7<0 || over7(wx,cyc_render_line_scroll_y(y)%240,NULL)?NULL:mm6x7_tile(s_mm7,wx,tile);
    return own?own[i]:cyc_render_chr((uint16_t)(cyc_render_line_bg_table(y)+tile*16+i));
}
/* the same for the two players' halves (mm6_view.c): each may see columns the console's camera does not, and some stages load their tiles as it moves */
uint8_t mm6_world_byte(int wx,int y,int tile,int i){return wx<0?cyc_render_chr((uint16_t)(cyc_render_line_bg_table(y)+tile*16+i)):(uint8_t)tile_byte(wx,y,tile,i);}
/* 1: the cell shows nothing but the stage at wx or the page beside it (other = wx +- 256), so the stage's data may take its
 * place; 0: something drawn over the stage */
static int late(int y,int nx,int wx,int other){
    Mm6WorldTile s,a,b;int sy=cyc_render_line_scroll_y(y)%240;shown(y,nx,&s);
    if(!picture_tile(wx,sy,&a))return 0;
    if(!picture_tile(other,sy,&b))b=a;
    if(nx>=240 && door_art(&b) && blank(y,&s))return 1;            /* (the opened door behind) */
    return (s.tile==a.tile || s.tile==b.tile) && (s.palette==a.palette || s.palette==b.palette);
}
/* 1: the stage has this tile somewhere in its 8 px column at wx (a wall the game has scrolled up or down) */
static int in_column(int wx,const Mm6WorldTile *s){
    Mm6WorldTile t;for(int sy=0;sy<240;sy+=8)if(picture_tile(wx,sy,&t) && t.tile==s->tile && t.palette==s->palette)return 1;
    return 0;
}
static int line_x(int y,int camera,int span){return camera+((cyc_render_line_scroll_x(y)-camera-s_skip*256+span/2)&(span-1))-span/2;}
/* A room narrower than the picture has the rooms joined to it at its sides (joined below: the boss doors are there). Where there
 * is none its outermost 16 px column of blocks goes on to the picture's edge (only to look at: nothing is there for the game). From the stage's data, so a boss drawn in the background is not in it; from the nametables where the
 * game draws the room itself (MM4's capsule): the stage has nothing there, the picture something nearly all the way down. */
static int blank(int y,const Mm6WorldTile *t){
    if(s_mm7>=0)return !t->tile;                                /* ([MM7] its one empty tile) */
    int a=cyc_render_line_bg_table(y)+t->tile*16,any=0;for(int i=0;i<16;i++)any|=cyc_render_chr((uint16_t)(a+i));
    return !any;
}
static int side_drawn(int x0,int nx){
    int full=0;Mm6WorldTile s[2],t;
    for(int y=4;y<240;y+=8){
        for(int i=0;i<2;i++){
            if(picture_tile(x0+i*8,cyc_render_line_scroll_y(y)%240,&t) && !blank(y,&t))return 0;
            shown(y,nx+i*8,s+i);
        }
        full+=!blank(y,s) || !blank(y,s+1);
    }
    return full>=24;                                           /* (of 30) */
}
/* The same, looked up once for the 8 pixels of a tile on a line (a line asks from left to right). */
static int line_tile(int x,int y,Mm6WorldTile *out){
    static int at_x=-1,at_y,found;static Mm6WorldTile t;
    if(x<0){at_x=-1;return 0;}
    if((x>>3)!=at_x || y!=at_y){at_x=x>>3;at_y=y;found=picture_tile(x,y,&t);}
    if(found)*out=t;
    return found;
}
static void side_line(int y,int sy,int x0,int nx,uint32_t *color,uint8_t *solid){   /* nx >= 0: as the console's picture has it there */
    int show=cyc_render_line_mask(y)&8;Mm6WorldTile t={0};
    for(int i=0;i<16;i++){
        int value=0;
        if(!(i&7)){
            if(nx>=0)shown(y,nx+i,&t);else if(!picture_tile(x0+i,sy,&t))show=0;
            for(int up=sy-16;nx<0 && show && up>=0 && door_art(&t) && !blank(y,&t);up-=16)picture_tile(x0+i,up,&t);   /* (a door: the wall over it; a stage without one has an empty block for it) */
        }
        if(show){
            const int bit=7-(i&7),wx=nx>=0?-1:x0+i;
            value=((tile_byte(wx,y,t.tile,sy&7)>>bit)&1)|(((tile_byte(wx,y,t.tile,8+(sy&7))>>bit)&1)<<1);
        }
        color[i]=cyc_render_color(value?t.palette*4+value:0);solid[i]=(uint8_t)(value!=0);
    }
}
/* 1: one of Quick Man's force beams lies over the wall there in the console's picture: it goes on to the picture's edge as the wall does */
static int beamed(int y,int sy,int x0,int nx){
    Mm6WorldTile s,t;if(mm6_crossover_stage_art(NULL,NULL)!=4)return 0;
    for(int i=0;i<2;i++){shown(y,nx+i*8,&s);if((s.tile&~3)!=MM6_BEAM_TILE)return 0;}   /* (both its columns: it has just begun, or ended there) */
    return !(picture_tile(x0,sy,&t) && (t.tile&~3)==MM6_BEAM_TILE);
}
/* The room a page is in: its pages, and whether it leads right into the next page (2 a boss door, 1 its
 * exit at the right edge; -1 a Robot Master's room). */
static int s_shaft;                                             /* room_of: that room has a way up or down as well */
static int s_back;                                              /* [MM7] and one at its left edge */
static int room_at(int page,int *first,int *last,int *on){
    int pages=R(0x74)|(R(0x75)<<8),count=(R(0x78)|(R(0x79)<<8))-pages,ys=R(0x7C)|(R(0x7D)<<8),types=R(0x7E)|(R(0x7F)<<8),start=-1,back=0;
    for(int i=0;i<count;i++){
        int p=stage_byte(pages+i);if(p>=128)break;
        if(stage_byte(types+i)!=128)continue;
        s_shaft=0;int id=stage_byte(ys+i);if(id>=128)break;
        int ptr=mm6_controls_prg(0x39,0x82EB+id)|(mm6_controls_prg(0x39,0x836B+id)<<8),flags=0;*on=-1;
        if(ptr>=0x8000 && ptr<0x9FFA){
            *on=0;                          /* (a Robot Master's room has no record there) */
            flags=mm6_controls_prg(0x39,ptr);if(flags>=128){ptr+=2;flags=mm6_controls_prg(0x39,ptr);}
            for(int q=ptr+3,way;s_mm7>=0 && q<0x9FFD && (way=mm6_controls_prg(0x39,q))!=0;q+=3){back|=way==6;if(mm6_controls_prg(0x39,q+3)>=128)q++;}   /* (a way to a page by its number: one byte more) */
            if(flags==1){start=p;continue;}
            if(flags==3 && start>=0 && on7())continue;                  /* (a page in the middle of a row) */
            if(mm6_controls_prg(0x39,ptr+1)==0x84)*on=2;       /* 39:8480 / 848E: the boss doors */
            for(ptr+=3;ptr<0x9FFD && mm6_controls_prg(0x39,ptr);ptr+=3){
                const int way=mm6_controls_prg(0x39,ptr);if(way==2 || way==3)s_shaft=1;
                const int to=mm6_controls_prg(0x39,ptr+3);        /* >= 128: one byte more, the page before the one it leads to (Dive Man's 20 to 26: not into the shaft, 21) */
                if(!*on && way==5 && !mm6_controls_prg(0x39,ptr+1) && !mm6_controls_prg(0x39,ptr+2) && (to<128 || (to&127)==p || (s_skip && p==s_from)))*on=1;
                if(to>=128)ptr++;
            }
        }
        *first=flags==2 && start>=0?start:p;*last=p;start=-1;s_back=back;back=0;
        if(page>=*first && page<=p)return 1;
    }
    return 0;
}
static int room_of(int page,int *first,int *last,int *on){
    const int by=real_page(page)-page,is=room_at(page+by,first,last,on);if(is){*first-=by;*last-=by;}return is;
}
/* A room narrower than the picture: what the stage really has beside it, the rooms joined to it by a door or by walking on. */
static void joined(int width,int lo,int hi,int *l,int *r){
    int first,last,on;*l=lo;*r=hi;
    while(lo-*l<width && *l>0 && ((room_of(*l>>8,&first,&last,&on) && s_back && first==*l>>8 && room_of((*l>>8)-1,&first,&last,&on)) || (room_of((*l>>8)-1,&first,&last,&on) && on>0)) && last==(*l>>8)-1)*l=first*256;
    while(*r-hi<width && *r<PAGES*256 && room_of((*r>>8)-1,&first,&last,&on)){
        const int out=on>0;
        if(!room_of(*r>>8,&first,&last,&on) || first!=*r>>8 || !(out || s_back))break;
        *r=(last+1)*256;
    }
}
/* A room where a boss is fought: a Robot Master's, or one that a boss door leads into (its record, or its blocks) and that is
 * the end of the way (the room before Elec Man's has a ladder). */
static int door_rows(int x,int *count);
static int arena(int lo){
    int first,last,on,n;
    if(!room_of(lo>>8,&first,&last,&on))return 0;
    if(on<0)return 1;
    if(s_shaft)return 0;
    if(lo<=0 || !room_of((lo>>8)-1,&first,&last,&on) || on<=0 || last!=(lo>>8)-1)return 0;
    if(on<2)door_rows(lo-16,&n);
    return on==2 || (n>1 && n<6);
}
/* A Robot Master's landing shakes the whole picture (Guts Man): how far up it stands now, for what is beside the room to shake with it.
 * (Not in the castles: there a scroll in a fight moves a boss drawn in the background.) */
static int jolt(void){
    const int k=stage_key(),d=cyc_render_line_scroll_y(0);
    if(!((k>=-8 && k<38) || (k>=76 && k<84) || (k>=131 && k<139) || (k>=189 && k<197)) || d<1 || d>8)return 0;
    for(int y=8;y<240;y+=8)if(cyc_render_line_scroll_y(y)!=y+d)return 0;
    return d;
}

/* The picture's left edge for a camera at rest in a room: the camera in the middle, but no further than the room, or the row of
 * joined rooms, goes. A row narrower than the picture is in the middle, and so is a boss room, wherever its row ends. */
static int view(int width,int camera,int lo,int hi){
    int left=camera-(width-256)/2;
    if(hi-lo<width){if(arena(lo))return lo-(width-(hi-lo))/2;joined(width,lo,hi,&lo,&hi);}
    if(hi-lo<width)return lo-(width-(hi-lo))/2;
    return left<lo?lo:left+width>hi?hi-width:left;
}
/* px of the picture left / right of the console's 256 in which a shot flies on: all of it, the walls drawn beside a room narrower than
 * the picture and the rooms joined to it too. Not in an arena: there it ends at the room's walls, beside them the light is down. */
void mm6_world_flight(int width,int *l,int *r){
    int camera,left,lo,hi;*l=*r=0;if(!geometry(width,1,&camera,&left,&lo,&hi))return;
    if(hi-lo<width && arena(lo)){mm6_world_sides(width,l,r);return;}
    left=view(width,camera,lo,hi);
    if(left<camera)*l=camera-left;if(left+width>camera+256)*r=left+width-camera-256;
}
/* A boss drawn in the background brings its own tiles and colours, and the rooms beside its room would be drawn with them: then
 * they are drawn with those of the way in (seen), or, where the game was started or loaded in the room itself, with those the
 * stage starts with (a Robot Master replaces none, and his stage may have changed its own on the way: not there).
 * left, right: the columns in the picture. */
static uint8_t s_tiles[0x1000],s_colors[16];
static int s_seen_at=-1,s_seen_stage;
static void seen(int camera){
    const int table=cyc_render_line_bg_table(120);s_seen_at=camera;s_seen_stage=stage_key();
    for(int i=0;i<0x1000;i++)s_tiles[i]=cyc_render_chr((uint16_t)(table+i));
    for(int i=0;i<16;i++)s_colors[i]=cyc_render_palette(i)&63;
}
static int boss_tiles(int left,int right,int lo,int hi){
    uint8_t is[256]={0};int cells=0,other=0,first,last,on;Mm6WorldTile t;
    if(s_mm7>=0 || s_mm5>=0)return 0;                           /* ([MM7], [MM5] tile_byte has the stage's own) */
    if(s_seen_at<lo-256 || s_seen_at>hi || s_seen_stage!=stage_key()){
        if(!room_of(lo>>8,&first,&last,&on) || on<0 || mm6_crossover_stage_art(s_tiles,s_colors)<0)return 0;
        s_seen_at=-1;
    }
    const int table=cyc_render_line_bg_table(120);
    for(int x=left&~7;x<right;x+=8){
        if(x>=lo && x<hi){x=hi-8;continue;}
        for(int y=0;y<240;y+=8){
            if(!picture_tile(x,y,&t))continue;
            if(!is[t.tile]){
                int any=0;is[t.tile]=1;
                for(int i=0;i<16;i++){any|=s_tiles[t.tile*16+i];if(cyc_render_chr((uint16_t)(table+t.tile*16+i))!=s_tiles[t.tile*16+i])is[t.tile]=2;}
                if(!any && is[t.tile]==1)is[t.tile]=3;
            }
            if(is[t.tile]!=3){cells++;other+=is[t.tile]==2;}
        }
    }
    int recolored=0;                                            /* (a fade keeps the hue, or is black) */
    for(int i=0;i<16;i++){int c=cyc_render_palette(i)&63;recolored+=(i&3) && (c&15)<14 && (c&15)!=(s_colors[i]&15);}
    /* (few of them, in the stage's colours: tiles that move, as water) */
    return other*8>cells || (other*16>cells && recolored>=4);
}
/* A boss room is in the middle of the picture, and the stage has nothing behind its far wall: the picture is black there. (Enker's is no
 * arena, he comes in through a hatch in its ceiling: it is one by its lines in mm6_beyond.inc.) */
static int beyond(int far_r);
static int ends(int far_r){
    int first,last,on;return room_of((far_r>>8)-1,&first,&last,&on) && (arena(first*256) || beyond(far_r));
}
/* A boss's room with something right of its wall all the same (user, 2026-12-31; it was black): blocks of its own stage, put together for
 * that room in mm6_beyond.inc. Only to look at, and dim in the fight (shade). A line fills columns c0-c1 (from the wall) and rows r0-r1 with
 * the w x h blocks at column sc, row sr of page sp, over and over (the first column is the ph-th of them); later lines lie over earlier
 * ones. Blocks are 16 px. sp EMPTY: the backdrop, DARK: black.
 * A line with c0 -1 is about colours, where the boss's room has others than that part of the stage (Skull Man's sky is blue outside):
 * {k, page, -1, sp, row, c1, c2, c3, i, n, t, 0}: row `row` of the background's colours is c1-c3 (the console's numbers) on page sp, for
 * n > 0 only as the i-th of n steps of t frames. With sp -1: {k, page, -1, -1, entry, c, ...}: the room's own colour `entry` is c and never
 * moves; how much darker it is tells how far a fade is.
 * And with c1 -2 about tiles, which MM6 changes along its own stages: {k, page, -1, -2, sp, s1, s2, s3, a1, a2, a3, t}: page sp has the
 * stage's first tiles with MM6's tile sets s1, s2 and s3 (0: none) loaded over them, whatever the boss's room has; for t > 0 then a1, a2
 * and a3 in turn, t frames each (the top of Centaur Man's sea).
 * In another game's stage it is {k, page, -1, -2, sp, 0, ...}: page sp has the tiles that stage starts with (the Yellow Devil's are drawn over
 * the grass outside).
 * And with c1 -3, for MM5, MM7, MM9 and MM10, whose pages have their own colours: {k, page, -1, -3, sp, 0, ...}: page sp has the boss's room's instead,
 * whatever they are now (Cloud Man's evening sky goes dark with his storm). */
enum { EMPTY=255,DARK=254,BEYOND=32 };
typedef struct { int k,page,c0,c1,r0,r1,sp,sc,sr,w,h,ph; } Beyond;
static const Beyond k_beyond[]={
#include "mm6_beyond.inc"
};
static struct { uint8_t page,cell; } s_beyond[15][BEYOND];static int s_beyond_of=-1,s_mirror,s_walled,s_floor;   /* s_floor: it is the room's own floor, over and over */
static Beyond s_own[24];static int s_owns;                       /* the room's lines about colours */
static struct { int page,t;uint8_t tiles[3][0x1000]; } s_art[6];static int s_arts;   /* pages with their own tiles */
static void art_set(uint8_t *to,int set){                       /* 37:8000 + 4 n: [how many, 0: all][to][from][the 4 KB] */
    const int at=0x8000+set*4,n=prg(0x37,at),d=prg(0x37,at+1),from=prg(0x37,at+2),kb=prg(0x37,at+3);
    for(int i=0;i<(n?n:256)*16;i++){const int a=kb*0x1000+from*16+i;to[(d*16+i)&0xFFF]=(uint8_t)prg((unsigned)a>>13,0x8000|(a&0x1FFF));}
}
static void art_line(const Beyond *b){
    if(s_arts==(int)(sizeof s_art/sizeof *s_art))return;
    if(stage_key()>=0){uint8_t colors[16];s_art[s_arts].page=b->r0;s_art[s_arts].t=0;if(mm6_crossover_stage_art(s_art[s_arts].tiles[0],colors)>=0)s_arts++;return;}
    const int more[3]={b->r1,b->sp,b->sc},moves[3]={b->sr,b->w,b->h};
    s_art[s_arts].page=b->r0;s_art[s_arts].t=b->ph;
    for(int m=0;m<(b->ph?3:1);m++){
        uint8_t *to=s_art[s_arts].tiles[m];art_set(to,prg(0x3E,0xDF81+R(0x51)));   /* (the stage's first: 3E:DBD7) */
        for(int i=0;i<3;i++)if(more[i])art_set(to,more[i]);
        if(b->ph)art_set(to,moves[m]);
    }
    s_arts++;
}
static const uint8_t *art(int page){                            /* page `page`'s own tiles now, or NULL */
    for(int i=0;i<s_arts;i++)if(s_art[i].page==page)return s_art[i].tiles[s_art[i].t?cyc_ring_frame/s_art[i].t%3:0];
    return NULL;
}
static void beyond_line(const Beyond *b){
    if(b->c0<0 && b->c1==-2){art_line(b);return;}
    if(b->c0<0){if(s_owns<(int)(sizeof s_own/sizeof *s_own))s_own[s_owns++]=*b;return;}
    if(b->w<0){s_mirror=1;return;}                                /* (the room's left side, mirrored) */
    s_floor|=!b->c0 && b->sp==b->page && !b->sc && b->w==16;
    for(int r=b->r0;r<=b->r1 && r<15;r++)for(int c=b->c0;c<=b->c1 && c<BEYOND;c++){
        s_beyond[r][c].page=(uint8_t)b->sp;s_beyond[r][c].cell=(uint8_t)((b->sr+(r-b->r0)%(b->h?b->h:1))*16+b->sc+(c-b->c0+b->ph)%(b->w?b->w:1));
    }
}
static int beyond(int far_r){                                   /* 1: the room has one, in s_beyond */
    const int k=stage_key(),page=(far_r>>8)-1,of=(k+32)*64+page;static int has;
    static const char *qa=NULL;static int asked;if(!asked){asked=1;qa=getenv("MM6_BEYOND");}   /* QA: a file with lines to try, in place of the table */
    if(of==s_beyond_of)return has;
    s_beyond_of=of;has=s_owns=s_arts=s_mirror=s_floor=0;memset(s_beyond,DARK,sizeof s_beyond);
    for(unsigned i=0;i<sizeof k_beyond/sizeof *k_beyond;i++)if(k_beyond[i].k==k && k_beyond[i].page==page && !qa){beyond_line(k_beyond+i);has=1;}
    FILE *f=qa?fopen(qa,"r"):NULL;char line[256];
    while(f && fgets(line,sizeof line,f)){
        Beyond b;if(sscanf(line," { %i , %i , %i , %i , %i , %i , %i , %i , %i , %i , %i , %i",&b.k,&b.page,&b.c0,&b.c1,&b.r0,&b.r1,&b.sp,&b.sc,&b.sr,&b.w,&b.h,&b.ph)==12 && b.k==k && b.page==page){beyond_line(&b);has=1;}
    }
    if(f)fclose(f);
    static int told=-1;if(qa && has && of!=told)fprintf(stderr,"[beyond] stage %d page %d: %s\n",k,page,has?"drawn":"black");
    if(has)told=of;
    return has;
}
/* The colours of a page that is not beside the camera's: in MM5, MM7, MM9 and MM10 each part of a stage has its own (Napalm Man's jungle is green under an
 * orange dusk, his bunker's colours made it pink), and its water moves. As dark as the room is now. */
static uint32_t page_color(int page,int entry){
    static uint32_t of[PAGES][16],at[PAGES];
    if((s_mm5<0 && s_mm9<0 && !s_owns) || !(entry&3) || page<0 || page>=PAGES)return cyc_render_color(entry);
    if(at[page]!=s_picture){
        uint8_t room[16],c[16];int rows=0,fade=0,same=0;at[page]=s_picture;
        for(int i=0;i<s_owns;i++)same|=s_own[i].c1==-3 && s_own[i].r0==page;
        if(same);
        else if(s_mm5>=0){const int still=mm6x5_colours(s_mm5,R(0x57),0,room);rows=still<0?0:mm6x5_colours(s_mm5,page,1,c);if(rows>0)fade=fade5(room,still,0);}
        else if(s_mm9>=0){const int own=mm6x9_colours(s_mm9,R(0x57),room);rows=own<0?0:mm6x9_colours(s_mm9,page,c);if(rows>0)fade=fade5(room,own,mm6x9_moving(s_mm9,R(0x57)));}
        else for(int i=0;i<s_owns;i++){
            const Beyond *b=s_own+i;const int step=b->sr,steps=b->w,t=b->h;
            if(b->c1<0)for(fade=0;fade<=0x40 && cyc_render_color(b->r0&15)!=faded5((uint8_t)b->r1,fade);)fade+=16;
            else if(b->c1==page && (steps<1 || t<1 || (int)(cyc_ring_frame/t%steps)==step)){
                const int r=b->r0&3;c[r*4+1]=(uint8_t)b->r1;c[r*4+2]=(uint8_t)b->sp;c[r*4+3]=(uint8_t)b->sc;rows|=1<<r;
            }
        }
        for(int i=0;i<16;i++)of[page][i]=rows>0 && fade<=0x40 && rows>>(i>>2)&1?faded5(c[i],fade):cyc_render_color(i);
    }
    return of[page][entry];
}
/* (the longer stages of MM9 and MM10 have their maps in parts, and only the boss's is there: their blocks come from the stage's own data) */
static int block_tile(int wx,int sy,Mm6WorldTile *t){
    uint8_t q[4],pal;
    if(s_plain){if(!mm6x7_beyond(s_mm7,wx,sy,&t->tile,&t->palette))return stage_tile(real_page(wx>>8)<<8|(wx&255),sy,t,PAGES);t->metatile=t->flags=0;return 1;}
    if(s_mm9<0 || s_mm7>=0)return picture_tile(wx,sy,t);
    if(wx<0 || mm6x9_cell(mm6x_x9_stage(s_mm9),wx>>8,(wx>>4)&15,sy>>4,q,&pal)<0)return 0;
    t->tile=q[((sy>>3)&1)*2+((wx>>3)&1)];t->palette=pal;return 1;
}
static uint32_t block_color(int wx,int line,int sy,uint8_t *solid){   /* stage x wx, height sy, as line `line` of the picture has its tiles */
    Mm6WorldTile t;int value=0;
    s_plain=s_mm7>=0 && mm6x7_lent() && wx>>8==R(0x57);          /* (MM7's big bosses are drawn in their room's own page: its floor right of the room without them) */
    if(cyc_render_line_mask(line)&8 && block_tile(wx,sy,&t)){
        const int bit=7-(wx&7);const uint8_t *own=art(wx>>8);if(own)own+=t.tile*16;
        value=own?((own[sy&7]>>bit)&1)|(((own[8+(sy&7)]>>bit)&1)<<1):
            ((tile_byte(wx,line,t.tile,sy&7)>>bit)&1)|(((tile_byte(wx,line,t.tile,8+(sy&7))>>bit)&1)<<1);
    }
    s_plain=0;*solid=(uint8_t)(value!=0);
    return s_mm4>=0 && !s_owns?zone_color(wx,value?t.palette*4+value:0):page_color(wx>>8,value?t.palette*4+value:0);
}
static uint32_t beyond_color(int d,int line,int sy,uint8_t *solid){   /* d: px right of the wall */
    const int page=d>>4<BEYOND && sy<240?s_beyond[sy>>4][d>>4].page:DARK,cell=page<DARK?s_beyond[sy>>4][d>>4].cell:0;*solid=0;
    return page==DARK?0xFF000000u:page==EMPTY?cyc_render_color(0):block_color(page*256+(cell&15)*16+(d&15),line,(cell&0xF0)+(sy&15),solid);
}
/* QA: MM6_STAGE_MAP=FILE, the stage's 32 pages (from MM6_STAGE_MAP_FROM on) as the boss's room has the tiles and colours, 8 to a row (PPM), once in the fight */
static void stage_map(void){
    static const char *to;static int asked;if(!asked){asked=1;to=getenv("MM6_STAGE_MAP");}
    if(!to || !R(0x642))return;
    FILE *f=fopen(to,"wb");to=NULL;if(!f)return;
    const char *from=getenv("MM6_STAGE_MAP_FROM");const int first=from?atoi(from):0;
    fprintf(f,"P6\n2048 960\n255\n");
    for(int y=0;y<960;y++)for(int x=0;x<2048;x++){uint8_t solid;const uint32_t c=block_color((first+y/240*8+x/256)*256+x%256,120,y%240,&solid);fputc(c>>16&255,f);fputc(c>>8&255,f);fputc(c&255,f);}
    fclose(f);
}
/* QA: MM6_COLOURS=1, the background's 16 colours (the console's numbers) each time they change, with the page and the frame */
static void colours_log(int cam){
    static int on=-1;static uint8_t was[17];uint8_t now[17];if(on<0)on=getenv("MM6_COLOURS")!=NULL;
    if(!on)return;
    now[16]=(uint8_t)(cam>>8);for(int i=0;i<16;i++)now[i]=(uint8_t)(cyc_render_palette(i)&63);
    if(!memcmp(now,was,17))return;
    memcpy(was,now,17);fprintf(stderr,"[colours] stage %d page %d frame %u fight %d:",stage_key(),cam>>8,cyc_ring_frame,R(0x642)!=0);
    for(int i=0;i<16;i++)fprintf(stderr," %02X",now[i]);
    fputc('\n',stderr);
}
/* A fight in any other room (one with no door, or the end of a longer one): the view glides to the middle for it, and back. */
static int centered(int left,int width,int camera,int fight){
    enum { STEPS=32 };static int at;static unsigned frame;
    unsigned gone=cyc_ring_frame-frame;frame=cyc_ring_frame;if(gone>8)gone=8;
    for(;gone && at!=(fight?STEPS:0);gone--)at+=fight?1:-1;
    return left+(camera-(width-256)/2-left)*at/STEPS;
}
/* While the boss's meter is shown the light goes down beside the room: the way in is dim, and so is a room at the right (the Doc
 * Robots'), or the wall of a room he drops into, which goes on at both sides (the castles' rematches). Right of a boss room with a door it is
 * black, or what mm6_beyond.inc has for it. 0 to DIM. */
enum { DIM=32 };
static int dimmed(int fight){
    static int at;static unsigned frame;
    unsigned gone=cyc_ring_frame-frame;frame=cyc_ring_frame;if(gone>8)gone=8;
    for(;gone && at!=(fight?DIM:0);gone--)at+=fight?1:-1;
    return at;
}
/* A boss beside the console's picture (mm6_edge.h). The picture on the screen may be two frames older than the last one made: four are kept, and a
 * line looks for the one that had its scroll. One who all at once stands there (on a TV he waits out of sight) comes up out of the dark;
 * one who goes out over the console's edge in the fight is lit all the way. */
enum { EDGES=4,EDGE_UP=24 };
typedef struct { int k;uint8_t any,far,x[30],is[30][MM6_EDGE_COLS],tile[30][MM6_EDGE_COLS]; } Edge;
static Edge s_edge[EDGES];static int s_edge_at;
static struct { int k;uint8_t any,far,px[240*MM6_EDGE_W],in[240*256]; } s_dots[EDGES];static int s_dots_at;
static unsigned s_edge_new;                                     /* the frame he appeared there */
static void edge_new(int any,int k,int far,int k_now){if(far && (!any || k!=k_now))s_edge_new=cyc_ring_frame;}
void mm6_edge_begin(int k){
    const Edge *a=s_edge+s_edge_at,*b=s_edge+(s_edge_at+EDGES-1)%EDGES;edge_new(b->any,b->k,a->far,a->k);
    s_edge_at=(s_edge_at+1)%EDGES;memset(s_edge+s_edge_at,0,sizeof *s_edge);s_edge[s_edge_at].k=k+1;
}
void mm6_edge_band(int r0,int r1,int x){for(int r=r0;r<r1 && r<30;r++)s_edge[s_edge_at].x[r]=(uint8_t)x;}
void mm6_edge_put(int e,int row,int tile,int pal){
    Edge *q=s_edge+s_edge_at;if(e<0 || e>=MM6_EDGE_COLS || row<0 || row>=30)return;
    q->is[row][e]=(uint8_t)(1+(pal&3));q->tile[row][e]=(uint8_t)tile;if(tile){q->any=1;q->far|=e>1;}
}
uint8_t *mm6_edge_picture(int k){
    const int last=(s_dots_at+EDGES-1)%EDGES;
    for(int i=0;i<(int)sizeof s_dots->px;i++)if(s_dots[s_dots_at].px[i]){s_dots[s_dots_at].any=1;s_dots[s_dots_at].far|=i%MM6_EDGE_W>15;}
    edge_new(s_dots[last].any,s_dots[last].k,s_dots[s_dots_at].far,s_dots[s_dots_at].k);
    s_dots_at=(s_dots_at+1)%EDGES;memset(s_dots+s_dots_at,0,sizeof *s_dots);s_dots[s_dots_at].k=k+1;return s_dots[s_dots_at].px;
}
uint32_t mm6_edge_light(uint32_t c){                            /* as bright as he is there now */
    const unsigned n=cyc_ring_frame-s_edge_new;if(n>=EDGE_UP)return c;
    return 0xFF000000u|((c>>16&255)*n/EDGE_UP)<<16|((c>>8&255)*n/EDGE_UP)<<8|((c&255)*n/EDGE_UP);
}
uint8_t *mm6_edge_inside(void){return s_dots[s_dots_at].in;}
static int dots_shown(const uint32_t *native,const uint8_t *opaque){   /* which of them is on the screen: the one most like it in the console's half beside him */
    int at=s_dots_at,least=1<<30;
    for(int i=0;i<EDGES;i++){
        const int n=(s_dots_at+EDGES-i)%EDGES;int off=0;if(!s_dots[n].k || !s_dots[n].far)continue;
        for(int y=17;y<206;y+=3){
            const int sy=cyc_render_line_scroll_y(y)%240;
            for(int x=128;x<256;x++){const int c=s_dots[n].in[sy*256+x];off+=c?!opaque[y*256+x] || native[y*256+x]!=cyc_render_color_value((uint8_t)c):opaque[y*256+x]!=0;}
        }
        if(off<least){least=off;at=n;}
    }
    return at;
}
static int s_dots_now;
int mm6_edge_walled(void){return s_walled;}
static struct { int16_t x;uint8_t y,type; } s_past[23];
void mm6_edge_sprite(int slot,int x,int y){if(slot>=0 && slot<23){s_past[slot].x=(int16_t)(x<0?0:x);s_past[slot].y=(uint8_t)y;s_past[slot].type=R(0x3A0+slot);}}
int mm6_edge_sprite_at(int slot,int *y){if(slot<0 || slot>22 || !s_past[slot].x || s_past[slot].type!=R(0x3A0+slot))return -1;*y=s_past[slot].y;return s_past[slot].x;}
static void beside(uint32_t *out,uint8_t *solid,int y,int from,int width,int camera,int actual,int span){   /* line y, from the console's right edge on */
    const int k=stage_key(),sx=cyc_render_line_scroll_x(y)&255,v=cyc_render_line_scroll_y(y),sy=v%240,row=sy>>3;
    if(!(cyc_render_line_mask(y)&8))return;
    if(s_mm7>=0){
        const uint8_t *px=s_dots[s_dots_now].k==k+1 && mm6x7_lent()?s_dots[s_dots_now].px+sy*MM6_EDGE_W:NULL;
        for(int x=from;px && x<width && x-from<MM6_EDGE_W;x++)if(px[x-from]){out[x]=mm6_edge_light(cyc_render_color_value(px[x-from]));solid[x]=1;}
        return;
    }
    const Edge *e=NULL;
    static const uint8_t ago[EDGES]={2,1,3,0};
    for(int i=0;i<EDGES && !e;i++){const Edge *q=s_edge+(s_edge_at+EDGES-ago[i])%EDGES;if(k>=0 && q->k==k+1 && v>=240 && mm6x4_layer_shown() && q->x[row]==sx)e=q;}
    /* (MM6's own walker stands in the other nametable whole: up to that one's end. Its other machines have one nametable, and would be seen twice) */
    const int own=k<0 && span==512 && actual!=camera,end=actual>camera?camera+512:camera;if(!e && !own)return;
    if(own && actual!=camera-256){static unsigned was;static int stage;if(stage!=k || cyc_ring_frame-was>60)s_edge_new=cyc_ring_frame;was=cyc_ring_frame;stage=k;}
    for(int x=own?from:from-7;x<width;x++){                     /* (7 px sooner: MM1's canvas ends with its last whole column) */
        const int nx=256+x-from,c=(((sx&7)+nx)>>3)-32;Mm6WorldTile t;
        if(own){
            if(actual+nx>=end)break;
            shown(y,nx,&t);
        }else{
            if(c>=MM6_EDGE_COLS)break;
            if(c<0 || x<0 || !e->is[row][c])continue;
            t.tile=e->tile[row][c];t.palette=(uint8_t)(e->is[row][c]-1);
        }
        const int a=cyc_render_line_bg_table(y)+t.tile*16+(sy&7),bit=7-((sx+nx)&7);
        const int value=((cyc_render_chr((uint16_t)a)>>bit)&1)|(((cyc_render_chr((uint16_t)(a+8))>>bit)&1)<<1);
        if(value){out[x]=nx<256?cyc_render_color(t.palette*4+value):mm6_edge_light(cyc_render_color(t.palette*4+value));solid[x]=1;}
    }
}
static uint32_t shade(uint32_t c,int beside,int reach,int at){  /* beside: px from the room's wall; reach 0: all dark */
    const int k=256-(256-(reach?184-128*(beside<reach?beside:reach)/reach:0))*at/DIM;
    return 0xFF000000u|((c>>16&255)*k>>8)<<16|((c>>8&255)*k>>8)<<8|((c&255)*k>>8);
}
/* A boss that comes in at one side of the console's picture and is cut there would end in the middle of the wide one: while it is
 * there that side is the picture's edge (side -1 left, 1 right). The view glides to it and back. */
static int pulled(int left,int width,int camera,int side){
    enum { STEPS=32 };static int at;static unsigned frame;
    unsigned gone=cyc_ring_frame-frame;frame=cyc_ring_frame;if(gone>8)gone=8;
    for(;gone && at!=side*STEPS;gone--)at+=at<side*STEPS?1:-1;
    const int edge=at<0?camera+8:camera+256-width;   /* (left: nothing is drawn in the 8 px the console hides) */
    return left+(edge-left)*(at<0?-at:at)/STEPS;
}
/* The camera the console's picture was made with. The game has moved on since, and at a room's end, where the view stands still,
 * the picture in it shook by the difference (1 px walking, 4 through a door). It is the one its sprites were made with, but
 * where the game is slow and splits the picture, the scroll alone goes on: the lines tell. */
static int pictured(int camera,int span){
    const int made=mm6_sprites_camera(camera);int now=0,then=0;if(made==camera)return camera;
    for(int y=0;y<240;y++){const int x=line_x(y,camera,span);now+=x==camera;then+=x==made;}
    return now>then?camera:made;
}
/* The boss doors. Between two rooms the game has two columns of blocks for a door: it opens the one at the first room's right
 * edge, scrolls, and shuts another at the next room's left edge. On a TV one is seen at a time, here both. So there is one door:
 * the first until it has opened, then the second. It stands where the stage's data has it (rows: MM6's routine moves four
 * blocks from one height in a stage, but MM5's doors are three high and Spark Man's second one is a block higher), in an
 * open doorway the scenery beside it goes on (the game leaves a hole), and it stays when a boss clears it away. */
/* x: the first column; open, shut: blocks of the first / second; way: the column that goes on through the open first one */
typedef struct { int x,rows,count,open,shut,way; } Mm6Door;
static Mm6Door s_doors[4],s_passed[4];                          /* in the picture; those he went through (count 0: none) */
static int s_doors_n;
static int door_art(const Mm6WorldTile *t){                     /* the shut door's block (MM6's table: the last of the alternate ones) */
    const int art=R(0x6E);if(t->palette!=(mm6_controls_prg(art,0x9FFF)&3))return 0;
    for(int i=0;i<4;i++)if(t->tile==mm6_controls_prg(art,0x9BFF+i*256))return 1;
    return 0;
}
static int door_rows(int x,int *count){                         /* the longest run of door blocks in a column */
    int best=0,rows=0,n=0;*count=0;
    for(int r=0;r<=15;r++){
        Mm6WorldTile t;int is=r<15;
        for(int i=0;is && i<4;i++)is=picture_tile(x+(i&1)*8,r*16+(i>>1)*8,&t) && t.tile==mm6_controls_prg(R(0x6E),0x9BFF+i*256) && door_art(&t);
        if(is){rows|=1<<r;n++;continue;}
        if(n>*count){best=rows;*count=n;}
        rows=n=0;
    }
    return best;
}
static void doors(int camera,int from,int to,int lo,int hi){
    static int stage,was;static unsigned rest;int first,last,on;s_doors_n=0;
    if(stage!=stage_key()){stage=stage_key();for(int i=0;i<4;i++)s_passed[i].count=0;}
    if(camera!=was){was=camera;rest=cyc_ring_frame;}
    for(int i=0;i<4;i++)if(s_passed[i].x>=camera+256)s_passed[i].count=0;                 /* (ahead again: from an earlier place) */
    for(int page=from<256?1:(from-16)>>8;page*256<to+16 && page<PAGES && s_doors_n<4;page++){
        Mm6Door d={.x=page*256-16},*p=NULL;
        if(page<1 || !room_of(page-1,&first,&last,&on) || on<=0 || last!=page-1)continue;
        d.rows=door_rows(d.x,&d.count);if(d.count<2 || d.count>5)continue;
        int alike=0;                                           /* (the room before it, where that has a pattern: not a door's frame) */
        for(int y=0;y<240;y+=8)if(d.rows>>(y>>4)&1){Mm6WorldTile a,b;alike+=picture_tile(d.x-16,y,&a) && picture_tile(d.x-48,y,&b) && a.tile==b.tile && a.palette==b.palette;}
        d.way=alike>=d.count?-16:16;
        for(int i=0;i<4;i++)if(s_passed[i].count && s_passed[i].x==d.x)p=s_passed+i;
        if(camera==hi-256 && d.x==hi-16){
            for(int y=4;y<240;y+=16){
                Mm6WorldTile a,s;shown(y,240,&s);
                d.open+=picture_tile(d.x,cyc_render_line_scroll_y(y)%240,&a) && !blank(y,&a) && blank(y,&s);
            }
            if(p)p->count=0;
            if(d.open){
                p=s_passed;for(int i=1;i<4;i++)if(!s_passed[i].count || (p->count && s_passed[i].x<p->x))p=s_passed+i;
                *p=d;p->shut=0;
            }
        }else if(p){
            d.open=d.count;
            if(camera==lo && d.x+16==lo && cyc_ring_frame-rest<90){
                int n=0;Mm6WorldTile a,s;
                for(int y=4;y<240;y+=16){
                    if(!picture_tile(lo+8,cyc_render_line_scroll_y(y)%240,&a))continue;
                    shown(y,8,&s);if(!door_art(&s))continue;
                    if(!door_art(&a))n++;
                    else{n=1+(int)(cyc_ring_frame-rest)/8;break;}                          /* (MM9, MM10: always there; the game's pace) */
                }
                if(n>p->shut)p->shut=n;
            }
            d.shut=p->shut;
        }
        if(d.open>d.count)d.open=d.count;
        if(d.shut>d.count)d.shut=d.count;
        s_doors[s_doors_n++]=d;
    }
}
/* What stands at a place of a doorway: 1, or 0: not in one. */
static int door_tile(int x,int y,Mm6WorldTile *t){
    for(int i=0;i<s_doors_n;i++){
        const Mm6Door *d=s_doors+i;const int r=y>>4,second=x>=d->x+16;int above=0;
        if(x<d->x || x>=d->x+32 || !(d->rows>>r&1))continue;
        for(int k=0;k<r;k++)above+=d->rows>>k&1;
        if(second?above<d->shut:above<d->count-d->open)return picture_tile(second?x-16:x,y,t);
        if(second && picture_tile(x,y,t) && !door_art(t))return 1;
        if(second)return (picture_tile(x+16,y,t) && !door_art(t)) || (picture_tile(x-32,y,t) && !door_art(t));
        return (picture_tile(x+d->way,y,t) && !door_art(t)) || (picture_tile(x-d->way,y,t) && !door_art(t));
    }
    return 0;
}
/* The same in the console's own picture: only over a door's blocks, a hole, or the stage (a boss drawn there stays). */
static int door_shown(int nx,int y,int x,int sy,Mm6WorldTile *t){
    for(int i=0;i<s_doors_n;i++){
        const Mm6Door *d=s_doors+i;const int r=sy>>4;Mm6WorldTile s,a;
        if(x<d->x || x>=d->x+32 || !((d->rows|d->rows<<1|d->rows>>1)>>r&1) || !picture_tile(x,sy,&a))continue;
        shown(y,nx,&s);
        const int same=s.tile==a.tile && s.palette==a.palette,hole=blank(y,&s) || mm6x7_far_open(s_mm7,x,sy,s.tile);   /* ([MM7] what stands in its second half while it is open) */
        if(d->rows>>r&1)return (same || hole || door_art(&s)) && door_tile(x,sy,t);
        if(same || (!door_art(&s) && (!hole || blank(y,&a))))return 0;
        *t=a;return 1;                                        /* (the game's door is a block higher or lower) */
    }
    return 0;
}
/* The picture scrolls up or down from one room into the next ($58; $57 is the next room's page from the first step on). Two
 * pages are on the screen, one over the other, and each line has its own room beside it; the view glides from where it stood in
 * the first room to where it will stand in the second. */
static int s_rested=-1;                                         /* the camera of the last picture at rest */
static int page_match(int y,int page){                          /* cells of a line's row that are the page's: + alike, - other */
    int n=0;Mm6WorldTile t,s;const int sy=cyc_render_line_scroll_y(y)%240;
    for(int nx=12;nx<256;nx+=16){
        if(!picture_tile(page*256+R(0x56)+nx,sy,&t))return -99;
        shown(y,nx,&s);if(!blank(y,&s) || !blank(y,&t))n+=s.tile==t.tile?1:-1;
    }
    return n;
}
/* A room change up or down, in the picture's first and last 16 lines: 1 where the console's cell is the other room's already, or has its colours. There is
 * one page of cells for both, and the rows of the next room are written over those that are about to leave the picture (F9 report 065326). */
static int written_over(int y,int nx,int page,int other){
    Mm6WorldTile s,own,t;const int sy=cyc_render_line_scroll_y(y)%240;
    if(!picture_tile(page*256+nx,sy,&own) || !picture_tile(other*256+nx,sy,&t))return 0;
    shown(y,nx,&s);if(s.tile==own.tile && s.palette==own.palette)return 0;
    return (s.tile==own.tile || s.tile==t.tile) && (s.palette==own.palette || s.palette==t.palette);
}
static int s_turn;                                              /* rises: into or out of a room higher than the picture, all of it from the stage's data (mm6_world_turn) */
static int rises(int width,uint32_t *out,uint8_t *opaque,int *origin){
    const int now=R(0x57);int gx,gy;const int grid=s_turn && mm6x9_grid(mm6x_x9_stage(s_mm7),now,&gx,&gy);
    const int olds[3]={s_rested<0?-1:(R(0x56)?s_rested:s_rested+128)>>8,grid?mm6x9_page_of(mm6x_x9_stage(s_mm7),gx,gy-1):now-1,grid?mm6x9_page_of(mm6x_x9_stage(s_mm7),gx,gy+1):now+1};int best=-1,down=1,most=R(0x56)?-150:-1;     /* (there the page's tiles may have other numbers by now) */
    if(!(R(0x58)|R(0x59)) || R(0x51)>=16)return 0;
    int upper[4],lower[4];const int pages[4]={now,olds[0],olds[1],olds[2]};
    for(int k=0;k<4;k++){
        upper[k]=lower[k]=0;if(pages[k]<0 || pages[k]>=PAGES)continue;
        if(R(0x56))mm6_crossover_part(pages[k]);              /* (a long stage's map comes in parts) */
        for(int y=4;y<240;y+=8)*(cyc_render_line_scroll_y(y)<240?&upper[k]:&lower[k])+=page_match(y,pages[k]);
    }
    for(int k=1;k<4;k++)for(int d=0;d<2;d++){
        if(olds[k-1]<0 || olds[k-1]>=PAGES || olds[k-1]==now)continue;
        const int score=d?upper[k]+lower[0]:upper[0]+lower[k];if(score>most){most=score;best=olds[k-1];down=d;}
    }
    if(R(0x56))mm6_crossover_part(now);
    if(best<0 || (s_turn && !mm6_tall_page(best) && !mm6_tall_page(now)))return 0;
    const int off=R(0x56);                                      /* (0, but in the room of [MM7] Spring Man's stage where he goes up and down at any place) */
                                                                /* (and there the console's first and last 16 px are the same cells: drawn anew) */
    const int page[2]={down?best:now,down?now:best};int lo[2],hi[2],l[2],r[2],at[2],black[2],first,last,on;   /* the upper one, the lower one */
    for(int k=0;k<2;k++){
        if(!room_of(page[k],&first,&last,&on))return 0;
        lo[k]=l[k]=first*256;hi[k]=r[k]=(last+1)*256;if(hi[k]-lo[k]<width)joined(width,lo[k],hi[k],&l[k],&r[k]);
        at[k]=page[k]*256+off-view(width,page[k]*256+off,lo[k],hi[k]);black[k]=ends(r[k]);
    }
    s_doors_n=0;                                               /* the door he came in by is shut, at its second place, as at rest */
    for(int k=0;k<2;k++)for(int i=0;i<4;i++)if(s_passed[i].count && s_passed[i].x+16==lo[k]){
        s_doors[s_doors_n]=s_passed[i];s_doors[s_doors_n].open=s_doors[s_doors_n].shut=s_passed[i].count;s_doors_n++;
    }
    const int past=cyc_render_line_scroll_y(0);*origin=at[0]+(at[1]-at[0])*(past>240?240:past)/240;
    static uint32_t row[256];static uint8_t solid[256];
    static Mm6WorldTile cells[128];static int known[128];int kept=-1;     /* a row of tiles is read once, not for each line and pixel */
    uint32_t color[16];for(int i=0;i<16;i++)color[i]=cyc_render_color(i);
    for(int y=0;y<240;y++){
        int cell=-1,low=0,high=0;
        const int v=cyc_render_line_scroll_y(y),k=v>=240,sy=v%240,show=cyc_render_line_mask(y)&8,old=(width-256)/2;
        const int open=black[k] && beyond(r[k]);uint32_t *o=out+y*width;uint8_t *q=opaque+y*width;
        if((k<<5|sy>>3)!=kept){if(off && (kept<0 || kept>>5!=k))mm6_crossover_part(page[k]);kept=k<<5|sy>>3;memset(known,0,sizeof known);}
        memcpy(row,o+old,sizeof row);memcpy(solid,q+old,sizeof solid);
        uint32_t over=0;if(!s_turn && !off && (y<16 || y>=224))for(int i=0;i<32;i++)over|=(uint32_t)written_over(y,i*8,page[k],page[!k])<<i;
        for(int x=0;x<width;x++){
            const int nx=x-*origin;int wx=page[k]*256+off+nx,value=0;Mm6WorldTile door;
            if(s_doors_n && nx<16 && show && door_tile(wx,sy,&door)){
                const int a=cyc_render_line_bg_table(y)+door.tile*16+(sy&7),bit=7-(wx&7);
                value=((cyc_render_chr((uint16_t)a)>>bit)&1)|(((cyc_render_chr((uint16_t)(a+8))>>bit)&1)<<1);
                o[x]=color[value?door.palette*4+value:0];q[x]=(uint8_t)(value!=0);continue;
            }
            if(!s_turn && nx>=(off?16:0) && nx<(off?240:256) && !(over>>(nx>>3)&1) && (nx>=8 || (cyc_render_line_mask(y)&2))){o[x]=row[nx];q[x]=solid[nx];continue;}
            if(wx>=r[k] && black[k]){if(open)o[x]=beyond_color(wx-r[k],y,sy,q+x);else{o[x]=0xFF000000u;q[x]=0;}continue;}
            if(wx<l[k])wx=l[k]+(wx&15);else if(wx>=r[k])wx=r[k]-16+(wx&15);
            const int at=(wx>>3)&127;
            if(show && (wx>>3)!=cell){
                cell=wx>>3;low=high=0;
                if(known[at]!=cell+1){
                    uint8_t t[4],pal;known[at]=picture_tile(wx,sy,cells+at)?cell+1:0;
                    if(s_turn && known[at] && mm6_tall_over(wx>>8,wx>>4&15,sy>>4,t,&pal)){cells[at].tile=t[(sy>>2&2)|(wx>>3&1)];cells[at].palette=pal;}
                }
                if(known[at]){low=tile_byte(wx,y,cells[at].tile,sy&7);high=tile_byte(wx,y,cells[at].tile,8+(sy&7));}
            }
            if(show && (width>256 || nx>=8 || (cyc_render_line_mask(y)&2))){const int bit=7-(wx&7);value=((low>>bit)&1)|(((high>>bit)&1)<<1);}
            o[x]=s_mm4>=0 && value && (nx<0 || nx>=256)?zone_color(wx,cells[at].palette*4+value):color[value?cells[at].palette*4+value:0];q[x]=(uint8_t)(value!=0);
        }
    }
    if(off)mm6_crossover_part(now);
    return 1;
}
/* [MM7], [MM10] A room higher than the picture (mm6_tall.h): the window on it, all of it from the stage's data, in 4:3 as well. Of the page the
 * camera is on and of the one under it each line has its own room beside it, and the view goes from the one's to the other's. */
static struct {uint32_t *out;uint8_t *opaque;int width,origin;Mm6TallView v;} s_over;
static void over_px(int page,int x,int y,int colour){            /* a page's px */
    const int X=s_over.origin+x-s_over.v.x,Y=y+(page==s_over.v.page?0:page==s_over.v.above?-224:page==s_over.v.below?224:1000)-s_over.v.row*16-s_over.v.fine;
    if(X<0 || X>=s_over.width || Y<0 || Y>=240)return;
    s_over.out[Y*s_over.width+X]=cyc_render_color_value((uint8_t)colour);s_over.opaque[Y*s_over.width+X]=1;
}
int mm6_world_tall(uint32_t *out,int width,uint8_t *opaque,int *origin){
    Mm6TallView v;if(!mm6_tall_view(&v))return 0;
    picture_new();const int shaft=mm6_tall_shaft();if(s_mm9<0 && !shaft)return 0;
    const int page[2]={v.page,v.below},rows=shaft?15:14;int l[2],r[2],at[2],black[2],first,last,on;
    for(int k=0;k<2;k++){
        l[k]=r[k]=at[k]=black[k]=0;if(page[k]<0)continue;
        int lo=page[k]*256,hi=lo+256;
        if(room_of(page[k],&first,&last,&on)){lo=first*256;hi=(last+1)*256;}
        l[k]=lo;r[k]=hi;if(hi-lo<width)joined(width,lo,hi,l+k,r+k);
        at[k]=page[k]*256+v.x-view(width,page[k]*256+v.x,lo,hi);black[k]=ends(r[k]);
    }
    const int past=v.row*16+v.fine;*origin=page[1]<0?at[0]:at[0]+(at[1]-at[0])*past/(rows*16);
    static uint32_t own[PAGES][16];static uint8_t has[PAGES];memset(has,0,sizeof has);
    static struct {Mm6WorldTile t[2][2];uint8_t is;} cells[64];static int known[64];int kept=-1;
    uint32_t color[16];for(int i=0;i<16;i++)color[i]=cyc_render_color(i);
    /* [MM10] the other pages' own colours as dark as the page's are now; a row both have alike is the console's (moving, it has it a picture later) */
    uint8_t room[16];int tens=s_mm7<0 && !shaft?mm6x9_colours(s_mm9,v.page,room):0,fade=0;
    if(tens>0)fade=fade5(room,tens,mm6x9_moving(s_mm9,v.page));
    tens=tens>0 && fade<=0x40;
    for(int y=0;y<240;y++){
        const int w=y+v.fine,n=v.row+(w>>4),k=n>14 && page[1]>=0,up=!n && v.above>=0 && !shaft;
        const int from=page[k],shift=up?(v.above-page[0])*256:0,sy=(k?n-rows:up?14:n)*16+(w&15),mask=cyc_render_line_mask(y),show=mask&8,strip=width==256 && !(mask&2)?8:0;   /* (a page's first row is the last of the one above; strip: what the console leaves out at the left) */
        uint32_t *o=out+y*width;uint8_t *q=opaque+y*width;
        if(n!=kept){kept=n;memset(known,0,sizeof known);}
        if(sy>=256)continue;
        for(int x=0,wx,cell;x<width;x++){
            wx=from*256+v.x+x-*origin;
            if(wx>=r[k] && black[k]){o[x]=0xFF000000u;q[x]=0;continue;}
            if(wx<l[k])wx=l[k]+(wx&15);else if(wx>=r[k])wx=r[k]-16+(wx&15);
            const int p=(wx+shift)>>8,over=shift && mm6_tall_same(mm6x_x9_stage(s_mm9),wx>>8,v.page)?shift:0;
            cell=(wx>>4)&63;
            if(known[cell]!=(wx>>4)+1){
                uint8_t t[4],pal=0;const int sx=wx+over,ry=shift && !over?0:sy>>4,is=mm6_tall_cell(sx>>8,(sx>>4)&15,ry,t,&pal);
                known[cell]=(wx>>4)+1;cells[cell].is=(uint8_t)is;
                for(int i=0;is && i<4;i++){cells[cell].t[i>>1][i&1].tile=t[i];cells[cell].t[i>>1][i&1].palette=pal;}
            }
            int value=0,entry=0;const int sx=wx+over,sp=sx>>8;(void)p;
            if(show && x>=strip && cells[cell].is){
                const Mm6WorldTile *t=&cells[cell].t[(w>>3)&1][(wx>>3)&1];const int bit=7-(wx&7);
                value=((tile_byte(sx,y,t->tile,w&7)>>bit)&1)|(((tile_byte(sx,y,t->tile,8+(w&7))>>bit)&1)<<1);
                entry=value?t->palette*4+value:0;
            }
            if(((s_mm7>=0 && s_beside_at>-9) || tens) && entry && sp!=v.page && sp>=0 && sp<PAGES){
                if(!has[sp]){
                    uint8_t c[16];const int rows=mm6x9_colours(s_mm9,sp,c);has[sp]=1;
                    for(int i=0;i<16;i++)own[sp][i]=rows>0 && i&3 && rows>>(i>>2)&1 && !(tens && !memcmp(c+(i&12)+1,room+(i&12)+1,3))?faded5(c[i],fade):color[i];
                }
                o[x]=own[sp][entry];
            }else o[x]=color[entry];
            q[x]=(uint8_t)(value!=0);
        }
    }
    if(shaft)for(int y=192;y<240;y++)for(int nx=0,had=-1,is=0;nx<256;nx++){     /* the lift of Gyro Man's shaft, screen 19's last three rows, stays where it is */
        static uint8_t t[4],pal;const int x=*origin+nx,mask=cyc_render_line_mask(y);
        if(x<0 || x>=width || (width==256 && nx<8 && !(mask&2)))continue;
        if(nx>>4!=had){had=nx>>4;is=mm6_tall_cell(19,had,y>>4,t,&pal);}
        const int tile=t[(y>>2&2)|(nx>>3&1)],bit=7-(nx&7),value=mask&8 && is?((tile_byte(19*256+nx,y,tile,y&7)>>bit)&1)|(((tile_byte(19*256+nx,y,tile,8+(y&7))>>bit)&1)<<1):0;
        out[y*width+x]=color[value?pal*4+value:0];opaque[y*width+x]=(uint8_t)(value!=0);
    }
    s_rested=v.page*256+v.x;
    s_over.out=out;s_over.opaque=opaque;s_over.width=width;s_over.origin=*origin;s_over.v=v;if(s_mm7>=0)mm6_en7x_over(s_mm7,over_px);
    return 1;
}
/* [MM7] Rooms change into or out of one that is higher than the picture. Two rooms can have more tiles than the console has slots, and then the one he leaves
 * showed the other's: here each has its own. */
int mm6_world_turning(void){
    picture_new();return s_mm7>=0 && !mm6_coop_enabled() && (R(0x58)|R(0x59)) && R(0x51)<16 && (mm6_tall_page(R(0x57)) || (s_rested>=0 && mm6_tall_page(s_rested>>8)));
}
int mm6_world_turn(uint32_t *out,int width,uint8_t *opaque,int *origin){
    if(!mm6_world_turning())return 0;
    s_turn=1;const int is=rises(width,out,opaque,origin);s_turn=0;return is;
}
int mm6_world_here(void){
    {Mm6TallView v;if(mm6_tall_view(&v))return 1;}
    int lo,hi,camera,left,cells=0,alike=0;picture_new();if(!geometry(256,2,&camera,&left,&lo,&hi))return 0;
    const int span=ring(),second=mm6x4_layer_gemini() || mm6x4_layer_repeats();Mm6WorldTile s,t;
    for(int y=4;y<240;y+=8){
        if(second && cyc_render_line_scroll_y(y)>=240)continue;   /* (Gemini's sky is not the map's, nor Dive Man's over the water: at low tide the picture fell back to the console's) */
        const int x=line_x(y,camera,span),sy=cyc_render_line_scroll_y(y)%240;
        for(int nx=20;nx<240;nx+=8){
            if(!picture_tile(x+nx,sy,&t))return 0;
            shown(y,nx,&s);if(blank(y,&s) && blank(y,&t))continue;
            cells++;alike+=s.tile==t.tile && s.palette==t.palette;
        }
    }
    return cells>=40 && alike*10>=cells*8;
}
/* A line of Gemini Man's sky. It goes at a quarter of the speed of the wide picture, not of the console's: that one's camera moves on its own at
 * the start of the stage, and the planet slid to the right there over ground that stood still. */
static void sky_line(uint32_t *out,uint8_t *opaque,int width,int y,int left){
    uint8_t tile=0,pal=0;int lo=0,hi=0;const int show=cyc_render_line_mask(y)&8;
    for(int x=0;x<width;x++){
        const int at=(left>>2)+x,bit=7-(at&7);
        if(!x || bit==7){mm6x_gemini_sky(s_gemini,at,y,&tile,&pal);lo=tile_byte(0,y,tile,y&7);hi=tile_byte(0,y,tile,8+(y&7));}
        const int value=show?((lo>>bit)&1)|(((hi>>bit)&1)<<1):0;
        out[x]=cyc_render_color(value?pal*4+value:0);opaque[x]=(uint8_t)(value!=0);
    }
}
static int background(uint32_t *out,int width,const uint32_t *native,uint8_t *opaque,int *origin){
    /* Drawing ignores $60: a column the NMI has yet to upload is pending after every 8 px of
     * scroll, and the margins come from the stage data, not the nametable (falling back to the
     * 4:3 picture on those frames made the screen jump sideways every few frames). */
    int lo,hi,camera,left;if(!out || !native || !opaque || !origin || width<=256)return 0;
    picture_new();
    if(!geometry(width,2,&camera,&left,&lo,&hi))return rises(width,out,opaque,origin);
    s_rested=camera;
    const uint8_t *native_opaque=cyc_frame_bg_opaque();const int span=ring(),narrow=hi-lo<width,still=narrow && camera==lo && hi-lo==256;
    const int cam=pictured(camera,span);
    if(!narrow){left=cam-(width-256)/2;if(left<lo)left=lo;if(left+width>hi)left=hi-width;}
    int floor=240,drawn=0;const int side=mm6_en9x_boss_side(&floor,&drawn);   /* (a boss that fills one side of the console's picture) */
    const int from_l=still && floor==240 && side_drawn(lo,0)?0:-1,from_r=still && floor==240 && side_drawn(hi-16,240)?240:-1;
    int far_l=lo,far_r=hi;
    if(from_l<0 && from_r<0){
        int first,last,on,past=cam-(hi-256);
        if(narrow){joined(width,lo,hi,&far_l,&far_r);left=view(width,cam,lo,hi);}
        if(past>0 && past<=256 && hi<PAGES*256 && room_of(hi>>8,&first,&last,&on) && first==hi>>8){
            /* through a door: the view glides from this room's to the next one's */
            int from=narrow?view(width,hi-256,lo,hi):hi-width,to=view(width,hi,hi,(last+1)*256);left=from+(to-from)*past/256;
            if(!narrow)joined(width,hi-256,hi,&first,&far_r);
        }
    }
    stage_map();colours_log(cam);
    const int fight=R(0x642)!=0;left=pulled(centered(left,width,cam,fight && !side),width,cam,side);
    *origin=cam-left;
    if(!still)seen(camera);
    doors(camera,left,left+width,lo,hi);
    const int kept=still && (far_l<lo || far_r>hi) && boss_tiles(left>far_l?left:far_l,left+width<far_r?left+width:far_r,lo,hi);
    /* Beside a room at rest the scenery stands still, whatever a boss drawn in the background does with the scroll. */
    static int was;static unsigned moved;if(camera!=was){was=camera;moved=cyc_ring_frame;}
    const int rest=still && cyc_ring_frame-moved>2,shake=rest && fight?jolt():0;
    const int black=!side && ends(far_r),open=black && beyond(far_r),dim=dimmed(fight && !side);
    s_walled=open && s_mirror;
    if(s_mm7>=0 && black && mm6x7_lent())s_dots_now=dots_shown(native,native_opaque);
    /* (a fight at the end of a longer room, MM2's dragon: what is beside it was drawn with the dragon's tiles, and goes dark too) */
    const int reach=!narrow?0:width<258?1:(width-256)/2<128?(width-256)/2:128,dim_l=narrow?lo:cam,dim_r=narrow?hi:cam+256;
    const int stars=s_gemini && R(0x57)<MM6X_GEMINI_SKY,repeats=mm6x4_layer_repeats(),rolls=s_mm7>=0 || mm6x4_layer_rolls(),alone=mm6x4_layer_alone();
    int cell_x=-1,cell_y=-1,cell_ok=0;Mm6WorldTile cell={0};   /* the last cell looked for in its column */
    for(int y=0;y<240;y++){
        int actual=line_x(y,camera,span);
        int sy=cyc_render_line_scroll_y(y)%240;Mm6WorldTile none;line_tile(-1,0,&none);
        const int ry=!rest?sy:y+shake<240?y+shake:239,under=rest && y+shake>=240;   /* (under: what a shake lifts into the picture) */
        const int slid=open && s_floor && rest && actual!=camera?actual-camera:0;   /* (two bosses of MM6 move with the whole picture, the floor too: what goes on of it at the right goes along) */
        const int at_x=narrow && !slid && actual-camera>=-16 && actual-camera<=16?actual:cam;   /* (the picture is a step behind a moving camera) */
        /* a line of a second background: Dive Man's sky over the moving water (its sides came from the stage's rows at that height) */
        const int sky=repeats && cyc_render_line_scroll_y(y)>=240;int cell_sky=0;
        if(stars && cyc_render_line_scroll_y(y)>=240){sky_line(out+y*width,opaque+y*width,width,y,left);continue;}
        uint32_t edge[2][16],own[16];uint8_t solid[2][16],own_solid[16];
        if(narrow){int l=y<floor?from_l:0,g=y<floor?from_r:240;
            if(l<0 && far_l==lo && at_x==lo && beamed(y,ry,lo,0))l=0;
            if(g<0 && far_r==hi && at_x==lo && beamed(y,ry,hi-16,240))g=240;
            side_line(y,ry,far_l,l,edge[0],solid[0]);side_line(y,ry,far_r-16,g,edge[1],solid[1]);side_line(y,ry,lo,l,own,own_solid);
        }
        for(int x=0;x<width;x++){
            int nx=x-*origin,at=y*width+x;
            if(nx==16 && !s_doors_n && x+224<=width){          /* (the middle of the console's picture, as it is) */
                memcpy(out+at,native+y*256+16,224*sizeof *out);memcpy(opaque+at,native_opaque+y*256+16,224);x+=223;continue;
            }
            if((y<alone && (nx<8 || nx>=256)) || (under && (nx<0 || nx>=256))){out[at]=0xFF000000u;opaque[at]=0;continue;}
            if(narrow && (nx<0 || nx>=256) && (at_x+nx<far_l || at_x+nx>=far_r)){
                int r=at_x+nx>=far_r,i=(at_x+nx-lo)&15;out[at]=edge[r][i];opaque[at]=solid[r][i];continue;
            }
            if(rest && (nx<0 || nx>=256)){
                const int wx=camera+nx;Mm6WorldTile t;int value=0;uint32_t color=0xFF000000u;
                if(door_tile(wx,ry,&t) || line_tile(wx,ry,&t)){
                    const int a=t.tile*16+(ry&7),bit=7-(wx&7);
                    if(kept)value=((s_tiles[a]>>bit)&1)|(((s_tiles[a+8]>>bit)&1)<<1);
                    else if(cyc_render_line_mask(y)&8)value=((tile_byte(wx,y,t.tile,ry&7)>>bit)&1)|(((tile_byte(wx,y,t.tile,8+(ry&7))>>bit)&1)<<1);
                    const int entry=value?t.palette*4+value:0;color=kept?cyc_render_color_value(s_colors[entry]):side_color(wx,entry);
                }
                out[at]=color;opaque[at]=(uint8_t)(value!=0);continue;
            }
            /* The console's left-eight mask hides its own picture's edge: in a
             * wider world it would be a black seam, and at a room's start a black
             * strip down the side. In a room of one screen (once it has scrolled in) it
             * stays over what is not the stage's: a boss drawn in the background comes
             * round there. */
            int internal_clip=nx>=0 && nx<8 && !(cyc_render_line_mask(y)&2),one=hi-lo<=256 && camera==lo;
            int wx=actual+nx,value=0;Mm6WorldTile t;uint32_t color=0xFF000000u;
            if(rolls && span==256 && actual!=cam)wx+=wx<far_l?256:wx>=far_r?-256:0;   /* (a band that scrolls by itself, Turbo Man's sky or what is behind Charge Man's train, repeats every screen) */
            const int door=nx>=0 && nx<256 && s_doors_n && (actual==camera || (!rest && actual-camera>=-16 && actual-camera<=16)) && door_shown(nx,y,wx,sy,&t);
            if(nx>=0 && nx<8 && one && narrow && actual!=camera && !door){out[at]=own[nx];opaque[at]=own_solid[nx];continue;}   /* (a boss's own scroll comes round) */
            /* The 16 px cells cut by the console picture's left and right edge share one nametable column, and a new one
             * comes a few frames late: one of the two shows the other's tiles or colours (behind a TV's border then, a
             * line inside the wide picture). */
            int shared=(nx>=0 && nx<16 && camera>lo && late(y,nx,wx,wx+256)) || (nx<256 && nx>=240 && (camera+256<hi || cam>hi-256) && late(y,nx,wx,wx-256));
            /* (a line that scrolls by itself, as a boss drawn in the background: nothing of it outside the room) */
            if(sky && (nx<0 || nx>=256 || internal_clip)){shown(y,nx,&t);cell_sky=1;}else cell_sky=0;
            int known=door || cell_sky || ((nx<0 || nx>=256 || internal_clip || shared) && at_x+nx>=far_l && at_x+nx<far_r && wx>=far_l && wx<far_r && ((nx<0 || nx>=256 || !one) && door_tile(wx,sy,&t)?1:line_tile(wx,sy,&t)));
            /* the strip has scrolled past the room's end (a door, just before the next room is the current one), or the room is
             * past the stage's map */
            if(internal_clip && !known && (at_x+nx>=far_r || wx>=far_r || wx>=PAGES*256)){shown(y,nx,&t);known=1;}
            if(internal_clip && one && known && !door){
                Mm6WorldTile s;shown(y,nx,&s);
                if(s.tile!=t.tile || s.palette!=t.palette){
                    if((wx>>3)!=cell_x || (sy>>3)!=cell_y || s.tile!=cell.tile || s.palette!=cell.palette){cell_x=wx>>3;cell_y=sy>>3;cell=s;cell_ok=in_column(wx,&s) || (drawn && !blank(y,&s));}
                    if(cell_ok)t=s;
                    else if(narrow){out[at]=own[nx];opaque[at]=own_solid[nx];continue;}
                    else known=internal_clip=0;
                }
            }
            if(nx>=0 && nx<256 && !internal_clip && !known){out[at]=native[y*256+nx];opaque[at]=native_opaque[y*256+nx];continue;}
            if(known && kept && (at_x+nx<lo || at_x+nx>=hi)){
                int a=t.tile*16+(sy&7),bit=7-(wx&7);value=((s_tiles[a]>>bit)&1)|(((s_tiles[a+8]>>bit)&1)<<1);
                color=cyc_render_color_value(s_colors[value?t.palette*4+value:0]);
            }else if(known){
                if(cyc_render_line_mask(y)&8){
                    const int bit=7-(wx&7);
                    value=((tile_byte(wx,y,t.tile,sy&7)>>bit)&1)|(((tile_byte(wx,y,t.tile,8+(sy&7))>>bit)&1)<<1);
                }
                color=nx<0 || nx>=256?side_color(wx,value?t.palette*4+value:0):cyc_render_color(value?t.palette*4+value:0);
            }
            out[at]=color;opaque[at]=(uint8_t)(value!=0);
        }
        for(int x=*origin+far_r-at_x,l=*origin+lo-at_x-1;black && x<width;x++,l--)if(x>=0){
            if(open && s_mirror){const int i=y*width+(l<0?0:l);out[y*width+x]=out[i];opaque[y*width+x]=opaque[i];continue;}
            if(open)out[y*width+x]=beyond_color(slid?(at_x+x-*origin-far_r+slid)&255:at_x+x-*origin-far_r,y,under?240:s_floor && sy-ry>=-8 && sy-ry<=8?sy:ry,opaque+y*width+x);   /* (.. and a step up or down with it) */
            else{out[y*width+x]=0xFF000000u;opaque[y*width+x]=0;}
        }
        if(dim)for(int x=0;x<width;x++){
            const int wx=at_x+x-*origin;if(wx>=dim_l && wx<dim_r){x+=dim_r-wx-1;continue;}
            out[y*width+x]=shade(out[y*width+x],wx<dim_l?dim_l-1-wx:wx-dim_r,reach,dim);
        }
        if(black && still && narrow && !s_walled)beside(out+y*width,opaque+y*width,y,*origin+256,width,camera,actual,span);
    }
    return 1;
}
int mm6_world_background(uint32_t *out,int width,const uint32_t *native,uint8_t *opaque,int *origin){
    s_from=mm6x4_passage(mm6_crossover_stage_art(NULL,NULL));s_skip=s_from<0?0:R(0x57)-s_from;
    const int is=background(out,width,native,opaque,origin);s_skip=0;return is;   /* (nothing in play goes by it) */
}
int mm6_world_audit_file(const char *path){
    if(s_audit)fclose(s_audit);s_audit=fopen(path,"w");s_reported=0;
    if(s_audit)fputs("frame,stage,camera,compared,mismatched,native_edge_pixels\n",s_audit);return s_audit!=NULL;
}
void mm6_world_audit(const uint32_t *background){
    if(!s_audit || !background || R(0x3A0)!=4 || (R(0x3B7)&2) || R(0x51)>=16 || R(0x58) || R(0x59))return;
    picture_new();int camera=(R(0x57)<<8)|R(0x56),compared=0,mismatch=0,edges=0;const int span=ring();
    for(int y=0;y<240;y++){
        int actual=line_x(y,camera,span);
        int sy=cyc_render_line_scroll_y(y)%240;
        for(int x=0;x<256;x++){
            int wx=actual+x;Mm6WorldTile t;if(!picture_tile(wx,sy,&t))continue;
            int value=0,mask=cyc_render_line_mask(y);
            if((mask&8) && (x>=8 || (mask&2))){
                int a=cyc_render_line_bg_table(y)+t.tile*16+(sy&7),bit=7-(wx&7);
                value=((cyc_render_chr(a)>>bit)&1)|(((cyc_render_chr(a+8)>>bit)&1)<<1);
            }
            uint32_t color=cyc_render_color(value?t.palette*4+value:0);compared++;
            if(color!=background[y*256+x]){
                int nt=0x2000|(((wx>>8)&1)<<10),tile=cyc_render_nametable((uint16_t)(nt+(sy/8)*32+((wx&255)/8)));
                int attr=cyc_render_nametable((uint16_t)(nt+0x3C0+(sy/32)*8+((wx&255)/32))),pal=(attr>>(((sy&16)?4:0)+((wx&16)?2:0)))&3;
                int a=cyc_render_line_bg_table(y)+tile*16+(sy&7),bit=7-(wx&7);
                int live=((cyc_render_chr(a)>>bit)&1)|(((cyc_render_chr(a+8)>>bit)&1)<<1);
                /* Retain raw differences. Count a native edge discrepancy
                 * only when live CIRAM independently reproduces its pixel. */
                if((x<16 || x>=240) && (tile!=t.tile || pal!=t.palette) && cyc_render_color(live?pal*4+live:0)==background[y*256+x])edges++;
                if(!s_reported && mismatch<12)fprintf(stderr,"terrain mismatch x=%d y=%d wx=%d sy=%d tile=%02x pal=%u live_tile=%02x live_pal=%u decoded=%08x native=%08x\n",x,y,wx,sy,t.tile,t.palette,tile,pal,color,background[y*256+x]);
                mismatch++;
            }
        }
    }
    if(mismatch)s_reported=1;fprintf(s_audit,"%u,%u,%d,%d,%d,%d\n",cyc_ring_frame,R(0x51),camera,compared,mismatch,edges);
}
