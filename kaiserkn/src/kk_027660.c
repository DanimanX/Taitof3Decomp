/* ROM 0x027660: task segment; load character/effect tile graphics and palette, unpack tilemap, call reset helper 0x0260AA..0x026106, and yield via 0x000A86. */
#include "kk_auto.h"

int Kk_027660(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4;
    uint32_t d0;
    uint16_t d0w, d1w;
    int16_t disp;
    uint32_t target;

    switch (r->pc) {
    case 0x027660u:
        goto L_027660;
    case 0x027690u:
        goto L_027690;
    default:
        return -1;
    }

L_027660:
    d0 = (uint32_t)rd8(m, r->a[7]);                                /* 0x027660..0x027662 moveq #$0, d0 ; move.b (a7), d0 */
    d0w = (uint16_t)((d0 & 0xFFFFu) << 3);                         /* 0x027664 lsl.w #$3, d0 */
    d1w = d0w;                                                     /* 0x027666 move.w d0, d1 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x027668 add.w d0, d0 */
    d0w = (uint16_t)(d0w + d1w);                                   /* 0x02766A add.w d1, d0 */
    r->d[0] = set_word(d0, d0w);
    r->d[1] = set_word(r->d[1], d1w);
    /* DATA 0x0275A0-0x027631: Graphics records, 24 bytes per stack index. The LEA below selects A4 for the word and long loads starting at $2767E. */
    a4 = 0x000275A0u + (uint32_t)(int32_t)(int16_t)d0w;            /* 0x02766C lea.l $ff32(pc, d0.w), a4 (base 0x02766E - 0xCE) */
    r->a[4] = a4;

    push_long(m, r, r->a[6]);                                      /* 0x027672 link.w a6, #$ff78 */
    r->a[6] = r->a[7];
    r->a[7] = r->a[6] - 0x88u;

    wr32(m, r->a[6] - 0x88u, 0u);                                  /* 0x027676 clr.l -$88(a6) */
    wr32(m, r->a[6] - 0x84u, 0u);                                  /* 0x02767A clr.l -$84(a6) */

    d0w = rd16(m, a4);                                             /* 0x02767E move.w (a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    {
        uint32_t ea = a5 + 0x40E4u + (uint32_t)((int32_t)(int16_t)d0w * 2); /* 0x027680 bclr.b #$5, $40e4(a5, d0.w * 2) */
        wr8(m, ea, (uint8_t)(rd8(m, ea) & ~0x20u));
    }

    push_word(m, r, 1u);                                           /* 0x027688 move.w #$1, -(a7) */
    push_long(m, r, 0x00027690u);                                  /* 0x02768C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_027690:
    r->a[7] += 2u;                                                 /* 0x027690 addq.l #$2, a7 */
    a4 = r->a[4];
    d0w = rd16(m, a4);                                             /* 0x027692 move.w (a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, 0x000278BCu + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x027694..0x02769A movea.l $226(pc, d0.w * 4), a0 ; nop */
    r->d[1] = 0x00001000u;                                         /* 0x02769C move.l #$1000, d1 */
    push_long(m, r, 0x000276A6u);                                  /* 0x0276A2 jsr $1fc4.w */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }

    d0w = rd16(m, a4 + 2u);                                        /* 0x0276A6 move.w $2(a4), d0 */
    d0w = (uint16_t)(d0w << 4);                                    /* 0x0276AA lsl.w #$4, d0 */
    d0 = set_word(r->d[0], d0w);
    d0 = (d0 >> 16) | (d0 << 16);                                  /* 0x0276AC swap d0 */
    d0 = set_word(d0, 0x001Fu);                                    /* 0x0276AE move.w #$1f, d0 */
    r->d[0] = d0;
    push_long(m, r, 0x000276B6u);                                  /* 0x0276B2 jsr $2812.w */
    if (Kk_002812(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)(rd16(m, a4 + 2u) + 0xC400u);                  /* 0x0276B6..0x0276BA move.w $2(a4), d0 ; addi.w #$c400, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, d0w);                                          /* 0x0276BE move.w d0, -(a7) */
    push_long(m, r, rd32(m, a4 + 8u));                             /* 0x0276C0 move.l $8(a4), -(a7) */
    d0 = rd32(m, a4 + 0x0Cu);                                      /* 0x0276C4 move.l $c(a4), d0 */
    r->d[0] = d0;
    if ((int32_t)d0 >= 0) {                                        /* 0x0276C8 bmi.b $276d2 */
        push_long(m, r, d0);                                       /* 0x0276CA move.l d0, -(a7) */
        push_long(m, r, 0x000276D0u);                              /* 0x0276CC jsr $3fbe.w */
        if (Kk_003FBE(m, r) < 0) {
            return -1;
        }
        goto L_0276DE;                                             /* 0x0276D0 bra.b $276de */
    } else {
        d0 &= 0x00FFFFFFu;                                         /* 0x0276D2 andi.l #$ffffff, d0 */
        r->d[0] = d0;
        push_long(m, r, d0);                                       /* 0x0276D8 move.l d0, -(a7) */
        push_long(m, r, 0x000276DEu);                              /* 0x0276DA jsr $3f94.w */
        if (Kk_003F94(m, r) < 0) {
            return -1;
        }
    }
L_0276DE:
    r->a[7] += 0x0Au;                                              /* 0x0276DE adda.l #$a, a7 */

    push_long(m, r, 0x00027700u);                                  /* 0x0276E4 pea.l $27700.l */
    d0w = rd16(m, a4);                                             /* 0x0276EA move.w (a4), d0 */
    disp = (int16_t)rd16(m, 0x000276F8u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x0276EC..0x0276F2 move.w $276f8(pc, d0.w * 2), d0 ; nop ; nop */
    r->d[0] = set_word(r->d[0], (uint16_t)disp);
    target = 0x000276F8u + (uint32_t)(int32_t)disp;                /* 0x0276F4 jmp $276f8(pc, d0.w) */
    switch (target) {
    case 0x0260AAu:
        if (Kk_0260AA(m, r) < 0) {
            return -1;
        }
        break;
    case 0x0260C6u:
        if (Kk_0260C6(m, r) < 0) {
            return -1;
        }
        break;
    case 0x0260EAu:
        if (Kk_0260EA(m, r) < 0) {
            return -1;
        }
        break;
    case 0x026106u:
        if (Kk_026106(m, r) < 0) {
            return -1;
        }
        break;
    default:
        return -1;
    }

    push_word(m, r, 1u);                                           /* 0x027700 move.w #$1, -(a7) */
    push_long(m, r, 0x00027708u);                                  /* 0x027704 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
