/* ROM 0x0A68EA: clear the 0x900-byte block at A5-0x1568 (= 0x406A98), then
 * rebuild the 0x60-entry pointer list at A5-0xC68 (= 0x407398) over that block
 * (0x18-byte stride) and publish its base at A5-0xAE8 (= 0x407518):
 *
 *   0A68EA  lea.l -$1568(a5),a0
 *   0A68EE  move.w #$8FF,d0
 *   0A68F2  clr.b (a0)+
 *   0A68F4  dbra d0,$A68F2            ; 0x900 bytes
 *   0A68F8  bsr.w $A693A
 *   0A68FC  rts
 *
 *   0A693A  lea.l -$1568(a5),a0
 *   0A693E  lea.l -$C68(a5),a1
 *   0A6942  move.l a1,-$AE8(a5)
 *   0A6946  moveq #$5F,d0             ; whole long = 0x5F
 *   0A6948  move.l a0,(a1)+
 *   0A694A  lea.l $18(a0),a0
 *   0A694E  dbra d0,$A6948            ; 96 entries
 *   0A6952  rts
 *
 * Return state: D0 = 0x0000FFFF, A0 = 0x407398, A1 = 0x407518. */
#include "ea_auto.h"

/* 0x0A693A: reseed the pointer list; returns nothing, leaves A0/A1/D0. */
static void h_0A693A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1568u;                     /* 0x0A693A */
    uint32_t a1 = a5 - 0x0C68u;                     /* 0x0A693E */
    uint32_t d0 = 0x0000005Fu;                      /* 0x0A6946 moveq #$5F */

    wr32(m, a5 - 0x0AE8u, a1);                      /* 0x0A6942 */
    do {
        wr32(m, a1, a0);                            /* 0x0A6948 move.l a0,(a1)+ */
        a1 += 4u;
        a0 += 0x18u;                                /* 0x0A694A */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u); /* 0x0A694E dbra d0 */
    } while ((uint16_t)d0 != 0xFFFFu);

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0A6952 rts */
}

int Ea_0A68EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x1568u;                /* 0x0A68EA */
    uint16_t d0 = 0x08FFu;                          /* 0x0A68EE move.w #$8FF,d0 */

    do {
        wr8(m, a0, 0u);                             /* 0x0A68F2 clr.b (a0)+ */
        a0 += 1u;
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0A68F4 dbra d0 */
    } while (d0 != 0xFFFFu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;

    push_long(m, r, 0x0A68FCu);                     /* 0x0A68F8 bsr.w */
    h_0A693A(m, r);

    r->a[7] += 4u;                                  /* 0x0A68FC rts */
    return 0;
}
