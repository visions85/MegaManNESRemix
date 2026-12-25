/* Native D284/D29B terrain, including the shared metatile replacement bitmap. */
#include "mm6_world.h"
#include "mm6_proto.h"
#include "mm6_crossover.h"
#include "mm6_enemies9x.h"
#include "mm6_sprites.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "cyc_ring.h"
#include "cyc_core.h"
#include <stdio.h>
#define R(a) cyc_mod_peek((uint16_t)(a))
static FILE *s_audit;
static int s_reported;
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
static int bounds(int *left,int *right,int drawing){
    if(!left || !right || R(0x51)>=16 || R(0x58) || R(0x59))return 0;
    int pages=R(0x74)|(R(0x75)<<8),xs=R(0x78)|(R(0x79)<<8);
    int ys=R(0x7C)|(R(0x7D)<<8),types=R(0x7E)|(R(0x7F)<<8),count=xs-pages;
    if(pages<0x8000 || types+count>0xC000 || count<1 || count>128 || ys-xs!=count || types-ys!=count)return 0;
    int start=-1,page=R(0x57);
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
/* drawing: 1 a column may be pending, 2 and a Robot Master's room counts (the picture only, nothing in play goes by it) */
static int geometry(int width,int drawing,int *camera,int *left,int *lo,int *hi){
    if(!camera || !left || width<256 || width>864 || (!drawing && R(0x60)) || !bounds(lo,hi,drawing==2))return 0;
    *camera=(R(0x57)<<8)|R(0x56);*left=*camera-(width-256)/2;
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
int mm6_world_tile(int x,int y,Mm6WorldTile *out){
    int stage=R(0x51),art=R(0x6E),map=R(0x6F),base=R(0x52)|(R(0x53)<<8);
    if(!out || stage>=16 || x<0 || x>=8192 || y<0 || y>255 || base<0xA000 || base+0x7FF>=0xC000)return 0;
    int cell=base+((y>>5)<<8)+(x>>5);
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
/* 1: the cell shows nothing but the stage at wx or the page beside it (other = wx +- 256), so the stage's data may take its
 * place; 0: something drawn over the stage */
static int late(int y,int nx,int wx,int other){
    Mm6WorldTile s,a,b;int sy=cyc_render_line_scroll_y(y)%240;shown(y,nx,&s);
    if(!mm6_world_tile(wx,sy,&a))return 0;
    if(!mm6_world_tile(other,sy,&b))b=a;
    return (s.tile==a.tile || s.tile==b.tile) && (s.palette==a.palette || s.palette==b.palette);
}
/* 1: the stage has this tile somewhere in its 8 px column at wx (a wall the game has scrolled up or down) */
static int in_column(int wx,const Mm6WorldTile *s){
    Mm6WorldTile t;for(int sy=0;sy<240;sy+=8)if(mm6_world_tile(wx,sy,&t) && t.tile==s->tile && t.palette==s->palette)return 1;
    return 0;
}
static int line_x(int y,int camera,int span){return camera+((cyc_render_line_scroll_x(y)-camera+span/2)&(span-1))-span/2;}
/* A room narrower than the picture has the rooms joined to it at its sides (joined below: the boss doors are there). Where there
 * is none its outermost 16 px column of blocks goes on to the picture's edge (only to look at: nothing is there for the game). From the stage's data, so a boss drawn in the background is not in it; from the nametables where the
 * game draws the room itself (MM4's capsule): the stage has nothing there, the picture something nearly all the way down. */
static int blank(int y,const Mm6WorldTile *t){
    int a=cyc_render_line_bg_table(y)+t->tile*16,any=0;for(int i=0;i<16;i++)any|=cyc_render_chr((uint16_t)(a+i));
    return !any;
}
static int side_drawn(int x0,int nx){
    int full=0;Mm6WorldTile s[2],t;
    for(int y=4;y<240;y+=8){
        for(int i=0;i<2;i++){
            if(mm6_world_tile(x0+i*8,cyc_render_line_scroll_y(y)%240,&t) && !blank(y,&t))return 0;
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
    if((x>>3)!=at_x || y!=at_y){at_x=x>>3;at_y=y;found=mm6_world_tile(x,y,&t);}
    if(found)*out=t;
    return found;
}
static void side_line(int y,int sy,int x0,int nx,uint32_t *color,uint8_t *solid){   /* nx >= 0: as the console's picture has it there */
    int show=cyc_render_line_mask(y)&8;Mm6WorldTile t={0};
    for(int i=0;i<16;i++){
        int value=0;
        if(!(i&7)){if(nx>=0)shown(y,nx+i,&t);else if(!mm6_world_tile(x0+i,sy,&t))show=0;}
        if(show){
            int a=cyc_render_line_bg_table(y)+t.tile*16+(sy&7),bit=7-(i&7);
            value=((cyc_render_chr((uint16_t)a)>>bit)&1)|(((cyc_render_chr((uint16_t)(a+8))>>bit)&1)<<1);
        }
        color[i]=cyc_render_color(value?t.palette*4+value:0);solid[i]=(uint8_t)(value!=0);
    }
}
/* The room a page is in: its pages, and whether it leads right into the next page (a boss door, or its
 * exit at the right edge; -1 a Robot Master's room). */
static int room_of(int page,int *first,int *last,int *on){
    int pages=R(0x74)|(R(0x75)<<8),count=(R(0x78)|(R(0x79)<<8))-pages,ys=R(0x7C)|(R(0x7D)<<8),types=R(0x7E)|(R(0x7F)<<8),start=-1;
    for(int i=0;i<count;i++){
        int p=stage_byte(pages+i);if(p>=128)break;
        if(stage_byte(types+i)!=128)continue;
        int id=stage_byte(ys+i);if(id>=128)break;
        int ptr=mm6_controls_prg(0x39,0x82EB+id)|(mm6_controls_prg(0x39,0x836B+id)<<8),flags=0;*on=-1;
        if(ptr>=0x8000 && ptr<0x9FE0){
            *on=0;                          /* (a Robot Master's room has no record there) */
            flags=mm6_controls_prg(0x39,ptr);if(flags>=128){ptr+=2;flags=mm6_controls_prg(0x39,ptr);}
            if(flags==1){start=p;continue;}
            if(mm6_controls_prg(0x39,ptr+1)==0x84)*on=1;       /* 39:8480 / 848E: the boss doors */
            else for(ptr+=3;ptr<0x9FFD && mm6_controls_prg(0x39,ptr);ptr+=3)
                if(mm6_controls_prg(0x39,ptr)==5 && !mm6_controls_prg(0x39,ptr+1) && !mm6_controls_prg(0x39,ptr+2))*on=1;
        }
        *first=flags==2 && start>=0?start:p;*last=p;start=-1;
        if(page>=*first && page<=p)return 1;
    }
    return 0;
}
/* A room narrower than the picture: what the stage really has beside it, the rooms joined to it by a door or by walking on. */
static void joined(int width,int lo,int hi,int *l,int *r){
    int first,last,on;*l=lo;*r=hi;
    while(lo-*l<width && *l>0 && room_of((*l>>8)-1,&first,&last,&on) && on>0 && last==(*l>>8)-1)*l=first*256;
    while(*r-hi<width && *r<8192 && room_of((*r>>8)-1,&first,&last,&on) && on>0 && room_of(*r>>8,&first,&last,&on) && first==*r>>8)*r=(last+1)*256;
}
/* The picture's left edge for a camera at rest in a room: the camera in the middle, but no further than the room, or the row of
 * joined rooms, goes (a boss room's right wall is the picture's right edge). A row narrower than the picture is in the middle. */
static int view(int width,int camera,int lo,int hi){
    int left=camera-(width-256)/2;if(hi-lo<width)joined(width,lo,hi,&lo,&hi);
    if(hi-lo<width)return lo-(width-(hi-lo))/2;
    return left<lo?lo:left+width>hi?hi-width:left;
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
    if(s_seen_at<lo-256 || s_seen_at>hi || s_seen_stage!=stage_key()){
        if(!room_of(lo>>8,&first,&last,&on) || on<0 || mm6_crossover_stage_art(s_tiles,s_colors)<0)return 0;
        s_seen_at=-1;
    }
    const int table=cyc_render_line_bg_table(120);
    for(int x=left&~7;x<right;x+=8){
        if(x>=lo && x<hi){x=hi-8;continue;}
        for(int y=0;y<240;y+=8){
            if(!mm6_world_tile(x,y,&t))continue;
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
        for(int i=0;is && i<4;i++)is=mm6_world_tile(x+(i&1)*8,r*16+(i>>1)*8,&t) && t.tile==mm6_controls_prg(R(0x6E),0x9BFF+i*256) && door_art(&t);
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
    for(int page=from<256?1:(from-16)>>8;page*256<to+16 && page<32 && s_doors_n<4;page++){
        Mm6Door d={.x=page*256-16},*p=NULL;
        if(page<1 || !room_of(page-1,&first,&last,&on) || on<=0 || last!=page-1)continue;
        d.rows=door_rows(d.x,&d.count);if(d.count<2 || d.count>5)continue;
        int alike=0;                                           /* (the room before it, where that has a pattern: not a door's frame) */
        for(int y=0;y<240;y+=8)if(d.rows>>(y>>4)&1){Mm6WorldTile a,b;alike+=mm6_world_tile(d.x-16,y,&a) && mm6_world_tile(d.x-48,y,&b) && a.tile==b.tile && a.palette==b.palette;}
        d.way=alike>=d.count?-16:16;
        for(int i=0;i<4;i++)if(s_passed[i].count && s_passed[i].x==d.x)p=s_passed+i;
        if(camera==hi-256 && d.x==hi-16){
            for(int y=4;y<240;y+=16){
                Mm6WorldTile a,s;shown(y,240,&s);
                d.open+=mm6_world_tile(d.x,cyc_render_line_scroll_y(y)%240,&a) && !blank(y,&a) && blank(y,&s);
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
                    if(!mm6_world_tile(lo+8,cyc_render_line_scroll_y(y)%240,&a))continue;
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
        if(second?above<d->shut:above<d->count-d->open)return mm6_world_tile(second?x-16:x,y,t);
        if(second && mm6_world_tile(x,y,t) && !door_art(t))return 1;
        if(second)return (mm6_world_tile(x+16,y,t) && !door_art(t)) || (mm6_world_tile(x-32,y,t) && !door_art(t));
        return (mm6_world_tile(x+d->way,y,t) && !door_art(t)) || (mm6_world_tile(x-d->way,y,t) && !door_art(t));
    }
    return 0;
}
/* The same in the console's own picture: only over a door's blocks, a hole, or the stage (a boss drawn there stays). */
static int door_shown(int nx,int y,int x,int sy,Mm6WorldTile *t){
    for(int i=0;i<s_doors_n;i++){
        const Mm6Door *d=s_doors+i;const int r=sy>>4;Mm6WorldTile s,a;
        if(x<d->x || x>=d->x+32 || !((d->rows|d->rows<<1|d->rows>>1)>>r&1) || !mm6_world_tile(x,sy,&a))continue;
        shown(y,nx,&s);
        const int same=s.tile==a.tile && s.palette==a.palette,hole=blank(y,&s);
        if(d->rows>>r&1)return (same || hole || door_art(&s)) && door_tile(x,sy,t);
        if(same || (!door_art(&s) && (!hole || blank(y,&a))))return 0;
        *t=a;return 1;                                        /* (the game's door is a block higher or lower) */
    }
    return 0;
}
int mm6_world_background(uint32_t *out,int width,const uint32_t *native,uint8_t *opaque,int *origin){
    /* Drawing ignores $60: a column the NMI has yet to upload is pending after every 8 px of
     * scroll, and the margins come from the stage data, not the nametable (falling back to the
     * 4:3 picture on those frames made the screen jump sideways every few frames). */
    int lo,hi,camera,left;if(!out || !native || !opaque || !origin || width<=256 || !geometry(width,2,&camera,&left,&lo,&hi))return 0;
    const uint8_t *native_opaque=cyc_frame_bg_opaque();const int span=ring(),narrow=hi-lo<width,still=narrow && camera==lo && hi-lo==256;
    const int cam=pictured(camera,span);
    if(!narrow){left=cam-(width-256)/2;if(left<lo)left=lo;if(left+width>hi)left=hi-width;}
    int floor=240,drawn=0;const int side=mm6_en9x_boss_side(&floor,&drawn);   /* (a boss that fills one side of the console's picture) */
    const int from_l=still && floor==240 && side_drawn(lo,0)?0:-1,from_r=still && floor==240 && side_drawn(hi-16,240)?240:-1;
    int far_l=lo,far_r=hi;
    if(from_l<0 && from_r<0){
        int first,last,on,past=cam-(hi-256);
        if(narrow){joined(width,lo,hi,&far_l,&far_r);left=view(width,cam,lo,hi);}
        if(past>0 && past<=256 && hi<8192 && room_of(hi>>8,&first,&last,&on) && first==hi>>8){
            /* through a door: the view glides from this room's to the next one's */
            int from=narrow?view(width,hi-256,lo,hi):hi-width,to=view(width,hi,hi,(last+1)*256);left=from+(to-from)*past/256;
            if(!narrow)joined(width,hi-256,hi,&first,&far_r);
        }
    }
    left=pulled(left,width,cam,side);
    *origin=cam-left;
    if(!still)seen(camera);
    doors(camera,left,left+width,lo,hi);
    const int kept=still && (far_l<lo || far_r>hi) && boss_tiles(left>far_l?left:far_l,left+width<far_r?left+width:far_r,lo,hi);
    /* Beside a room at rest the scenery stands still, whatever a boss drawn in the background does with the scroll. */
    static int was;static unsigned moved;if(camera!=was){was=camera;moved=cyc_ring_frame;}
    const int rest=still && cyc_ring_frame-moved>2;
    int cell_x=-1,cell_y=-1,cell_ok=0;Mm6WorldTile cell={0};   /* the last cell looked for in its column */
    for(int y=0;y<240;y++){
        int actual=line_x(y,camera,span);
        int sy=cyc_render_line_scroll_y(y)%240;Mm6WorldTile none;line_tile(-1,0,&none);
        const int at_x=narrow && actual-camera>=-16 && actual-camera<=16?actual:cam;   /* (the picture is a step behind a moving camera) */
        uint32_t edge[2][16],own[16];uint8_t solid[2][16],own_solid[16];
        if(narrow){const int l=y<floor?from_l:0,g=y<floor?from_r:240;
            side_line(y,rest?y:sy,far_l,l,edge[0],solid[0]);side_line(y,rest?y:sy,far_r-16,g,edge[1],solid[1]);side_line(y,rest?y:sy,lo,l,own,own_solid);
        }
        for(int x=0;x<width;x++){
            int nx=x-*origin,at=y*width+x;
            if(narrow && (nx<0 || nx>=256) && (at_x+nx<far_l || at_x+nx>=far_r)){
                int r=at_x+nx>=far_r,i=(at_x+nx-lo)&15;out[at]=edge[r][i];opaque[at]=solid[r][i];continue;
            }
            if(rest && (nx<0 || nx>=256)){
                const int wx=camera+nx;Mm6WorldTile t;int value=0;uint32_t color=0xFF000000u;
                if(door_tile(wx,y,&t) || line_tile(wx,y,&t)){
                    const int a=t.tile*16+(y&7),b=cyc_render_line_bg_table(y)+a,bit=7-(wx&7);
                    if(kept)value=((s_tiles[a]>>bit)&1)|(((s_tiles[a+8]>>bit)&1)<<1);
                    else if(cyc_render_line_mask(y)&8)value=((cyc_render_chr((uint16_t)b)>>bit)&1)|(((cyc_render_chr((uint16_t)(b+8))>>bit)&1)<<1);
                    const int entry=value?t.palette*4+value:0;color=kept?cyc_render_color_value(s_colors[entry]):cyc_render_color(entry);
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
            const int door=nx>=0 && nx<256 && s_doors_n && (actual==camera || (!rest && actual-camera>=-16 && actual-camera<=16)) && door_shown(nx,y,wx,sy,&t);
            if(nx>=0 && nx<8 && one && narrow && actual!=camera && !door){out[at]=own[nx];opaque[at]=own_solid[nx];continue;}   /* (a boss's own scroll comes round) */
            /* The 16 px cells cut by the console picture's left and right edge share one nametable column, and a new one
             * comes a few frames late: one of the two shows the other's tiles or colours (behind a TV's border then, a
             * line inside the wide picture). */
            int shared=(nx>=0 && nx<16 && camera>lo && late(y,nx,wx,wx+256)) || (nx<256 && nx>=240 && camera+256<hi && late(y,nx,wx,wx-256));
            /* (a line that scrolls by itself, as a boss drawn in the background: nothing of it outside the room) */
            int known=door || ((nx<0 || nx>=256 || internal_clip || shared) && at_x+nx>=far_l && at_x+nx<far_r && wx>=far_l && wx<far_r && ((nx<0 || nx>=256 || !one) && door_tile(wx,sy,&t)?1:line_tile(wx,sy,&t)));
            /* the strip has scrolled past the room's end (a door, just before the next room is the current one), or the room is
             * past the stage's map (page 32) */
            if(internal_clip && !known && (at_x+nx>=far_r || wx>=far_r || wx>=8192)){shown(y,nx,&t);known=1;}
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
                    int a=cyc_render_line_bg_table(y)+t.tile*16+(sy&7),bit=7-(wx&7);
                    value=((cyc_render_chr(a)>>bit)&1)|(((cyc_render_chr(a+8)>>bit)&1)<<1);
                }
                color=cyc_render_color(value?t.palette*4+value:0);
            }
            out[at]=color;opaque[at]=(uint8_t)(value!=0);
        }
    }
    return 1;
}
int mm6_world_audit_file(const char *path){
    if(s_audit)fclose(s_audit);s_audit=fopen(path,"w");s_reported=0;
    if(s_audit)fputs("frame,stage,camera,compared,mismatched,native_edge_pixels\n",s_audit);return s_audit!=NULL;
}
void mm6_world_audit(const uint32_t *background){
    if(!s_audit || !background || R(0x3A0)!=4 || (R(0x3B7)&2) || R(0x51)>=16 || R(0x58) || R(0x59))return;
    int camera=(R(0x57)<<8)|R(0x56),compared=0,mismatch=0,edges=0;const int span=ring();
    for(int y=0;y<240;y++){
        int actual=line_x(y,camera,span);
        int sy=cyc_render_line_scroll_y(y)%240;
        for(int x=0;x<256;x++){
            int wx=actual+x;Mm6WorldTile t;if(!mm6_world_tile(wx,sy,&t))continue;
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
