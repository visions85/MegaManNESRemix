#pragma once
#include "mm6_proto.h"
#include <stdint.h>
void mm6_sprites_register(void);
void mm6_sprites_power(void);
void mm6_sprites_active(int active);
int mm6_sprites_capture(void);
void mm6_sprites_part(void);
void mm6_sprites_latch(void);
int mm6_sprites_ready(void);
int mm6_sprites_extra(void);                  /* extra colours are on in this stage */
int mm6_sprites_owns(void);                   /* and a sprite of this picture needs them */
int mm6_sprites_own(int owner,const uint8_t *o,uint8_t px[64]);   /* a sprite of the console's in its own colours: px, each 64 + colour or 0; 0: its row's */
int mm6_sprites_item(int owner,const uint8_t *o,uint8_t px[64]);  /* the same for an item, without the list */
int mm6_sprites_audit_file(const char *path);
void mm6_sprites_audit(const uint8_t *owners,const uint8_t *oam,int replace,int kept);
void mm6_sprites_audit_picture(const uint32_t *out,const uint32_t *native,const uint8_t *oam);
int mm6_sprites_camera(int now);   /* the camera of the picture on the screen */
/* 1: he is still to be drawn, behind all sprites */
int mm6_sprites_draw(uint32_t *out,int width,int origin,const Mm6ProtoBody *body,int replace,const uint8_t *opaque,uint8_t *claimed,int limited,const uint8_t *hud_lines,int hud_parts);
