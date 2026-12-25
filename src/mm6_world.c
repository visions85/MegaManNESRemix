/* Native D284/D29B terrain, including the shared metatile replacement bitmap. */
#include "mm6_world.h"
#include "mm6_proto.h"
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
int mm6_world_bounds(int *left,int *right){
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
        if(ptr<0x8000 || ptr>=0xA000){start=-1;continue;}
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
static int geometry(int width,int draw_pending_ok,int *camera,int *left,int *lo,int *hi){
    if(!camera || !left || width<256 || width>864 || (!draw_pending_ok && R(0x60)) || !mm6_world_bounds(lo,hi))return 0;
    *camera=(R(0x57)<<8)|R(0x56);*left=*camera-(width-256)/2;
    if(*hi-*lo<width)*left=*lo-(width-(*hi-*lo))/2;
    else{if(*left<*lo)*left=*lo;if(*left+width>*hi)*left=*hi-width;}
    return 1;
}
int mm6_world_geometry(int width,int *camera,int *left,int *lo,int *hi){return geometry(width,0,camera,left,lo,hi);}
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
int mm6_world_background(uint32_t *out,int width,const uint32_t *native,uint8_t *opaque,int *origin){
    /* Drawing ignores $60: a column the NMI has yet to upload is pending after every 8 px of
     * scroll, and the margins come from the stage data, not the nametable (falling back to the
     * 4:3 picture on those frames made the screen jump sideways every few frames). */
    int lo,hi,camera,left;if(!out || !native || !opaque || !origin || width<=256 || !geometry(width,1,&camera,&left,&lo,&hi))return 0;
    *origin=camera-left;const uint8_t *native_opaque=cyc_frame_bg_opaque();const int span=ring();
    int cell_x=-1,cell_y=-1,cell_ok=0;Mm6WorldTile cell={0};   /* the last cell looked for in its column */
    for(int y=0;y<240;y++){
        int actual=line_x(y,camera,span);
        int sy=cyc_render_line_scroll_y(y)%240;
        for(int x=0;x<width;x++){
            int nx=x-*origin,at=y*width+x;
            /* The console's left-eight mask hides its own picture's edge: in a
             * wider world it would be a black seam, and at a room's start a black
             * strip down the side. In a room of one screen (once it has scrolled in) it
             * stays over what is not the stage's: a boss drawn in the background comes
             * round there. */
            int internal_clip=nx>=0 && nx<8 && !(cyc_render_line_mask(y)&2),one=hi-lo<=256 && camera==lo;
            int wx=actual+nx,value=0;Mm6WorldTile t;uint32_t color=0xFF000000u;
            /* The 16 px cells cut by the console picture's left and right edge share one nametable column, and a new one
             * comes a few frames late: one of the two shows the other's tiles or colours (behind a TV's border then, a
             * line inside the wide picture). */
            int shared=(nx>=0 && nx<16 && camera>lo && late(y,nx,wx,wx+256)) || (nx<256 && nx>=240 && camera+256<hi && late(y,nx,wx,wx-256));
            /* (a line that scrolls by itself, as a boss drawn in the background: nothing of it outside the room) */
            int known=(nx<0 || nx>=256 || internal_clip || shared) && camera+nx>=lo && camera+nx<hi && wx>=lo && wx<hi && mm6_world_tile(wx,sy,&t);
            /* the strip has scrolled past the room's end (a door, just before the next room is the current one) */
            if(internal_clip && !known && (camera+nx>=hi || wx>=hi)){shown(y,nx,&t);known=1;}
            if(internal_clip && one && known){
                Mm6WorldTile s;shown(y,nx,&s);
                if(s.tile!=t.tile || s.palette!=t.palette){
                    if((wx>>3)!=cell_x || (sy>>3)!=cell_y || s.tile!=cell.tile || s.palette!=cell.palette){cell_x=wx>>3;cell_y=sy>>3;cell=s;cell_ok=in_column(wx,&s);}
                    if(cell_ok)t=s;else known=internal_clip=0;
                }
            }
            if(nx>=0 && nx<256 && !internal_clip && !known){out[at]=native[y*256+nx];opaque[at]=native_opaque[y*256+nx];continue;}
            if(known){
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
