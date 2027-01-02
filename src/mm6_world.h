#pragma once
#include <stdint.h>
typedef struct {uint8_t tile,palette,metatile,flags;} Mm6WorldTile;
typedef struct {uint8_t kind,y;uint16_t x;} Mm6WorldActor;
int mm6_world_actor(int index,Mm6WorldActor *out);
int mm6_world_tile(int x,int y,Mm6WorldTile *out);
int mm6_world_bounds(int *left,int *right);
int mm6_world_room(int *left,int *right);
int mm6_world_geometry(int width,int *camera,int *left,int *lo,int *hi);
int mm6_world_drawn(int width);
void mm6_world_sides(int width,int *l,int *r);
void mm6_world_margins(int width,int *l,int *r);
void mm6_world_flight(int width,int *l,int *r);
int mm6_world_tall(uint32_t *out,int width,uint8_t *opaque,int *origin);   /* [MM7] a room higher than the picture (mm6_tall.h); 0: none */
int mm6_world_turning(void);                                    /* ... rooms change into or out of it */
int mm6_world_turn(uint32_t *out,int width,uint8_t *opaque,int *origin);
int mm6_world_background(uint32_t *out,int width,const uint32_t *native,uint8_t *opaque,int *origin);
void mm6_world_colors(void);uint32_t mm6_world_color(int wx,int entry);   /* a split picture: colours at stage x wx, after mm6_world_colors() */
uint8_t mm6_world_byte(int wx,int y,int tile,int i);           /* ... and byte i of a tile there in line y */
int mm6_world_here(void);                                       /* the nametables show the stage at the camera (no scene, no page) */
int mm6_world_audit_file(const char *path);
void mm6_world_audit(const uint32_t *background);
