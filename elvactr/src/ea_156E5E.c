/* ROM 0x156E5E: switch an object into its "scripted" state. It seeds the
 * animation (0x1C = script 0x156F38, 0x20 = 0x34(a4), timers 0x44/0x54/0x56/
 * 0x4E/0x52/0x5E), converts the map cell under (0x46,0x4A) to a tile with
 * 0x0BD642, stores that tile in 0x4A(a4) and then falls into the shared
 * state-init tail 0x003A4A (step table 0x3A9A/0x3AA0/0x3AA6/0x3AAC, 0x20 =
 * 0x34(a4), 0x1C? no: (a4) = 0x3A7A), returning there:
 *
 *   156E5E..156EA0 as above, 156EA0 jmp $3a4a.l
 *   003A4A..003A78 stores, then rts
 *
 * 0x0BD642 (also inlined) maps world (D0.w,D1.w) through the layer origin
 * A5+0x998/0x99A and size A5+0x99C/0x99E (x>>2, y>>1) into the tilemap at
 * A5+0x988; off-map it returns 0x7FFF and A0 = 0xBD5AE.
 */
#include "ea_auto.h"

/* 0x0BD642: cell lookup. D0.w = x, D1.w = y -> D0 = tile word, A0 = record
 * (or A0 = 0xBD5AE, D0 = 0x7FFF off the map). D2 is saved on the stack. */
static void Sub_BD642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;
    uint32_t a0;

    r->a[7] -= 2u;                                     /* 0x0BD642 move.w d2,-(a7) */
    wr16(m, r->a[7], (uint16_t)r->d[2]);

    d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)); /* 0x0BD644 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d0 >> 2);  /* 0x0BD648 asr.w #2 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {       /* 0x0BD64A cmp.w ; 0x0BD64E bcc */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]);
        r->a[7] += 2u;                                 /* 0x0BD686 move.w (a7)+,d2 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x7FFFu;   /* 0x0BD67C move.w #$7fff,d0 */
        r->a[0] = 0x000BD5AEu;                         /* 0x0BD680 movea.l #$bd5ae,a0 */
        r->a[7] += 4u;                                 /* 0x0BD688 rts */
        return;
    }

    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)); /* 0x0BD650 */
    d2 = (d1 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d1 >> 1);  /* 0x0BD656 asr.w #1 */
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Eu)) {       /* 0x0BD658 cmp.w ; 0x0BD65C bcc */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]);
        r->a[7] += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x7FFFu;
        r->a[0] = 0x000BD5AEu;
        r->a[7] += 4u;
        return;
    }

    a0 = rd32(m, a5 + 0x0988u);                        /* 0x0BD65E movea.l $988(a5),a0 */
    /* brief extension word 0x0200: index D0.w, scale 1<<1 = 2, disp 0 */
    d0 = (d0 & 0xFFFF0000u) |
         rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u); /* 0x0BD662 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d0);          /* 0x0BD666 neg.w d0 */
    /* brief extension word 0x02FE: index D0.w, scale 2, disp 0xFE = -2 */
    a0 = a0 + (uint32_t)(int32_t)(int16_t)                      /* 0x0BD668 adda.w -$2(a0,d0.w*2),a0 */
         rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u - 2u);
    /* 0x0BD66C subq.w #4,a0 ; 0x0BD66E addq.w #4,a0 : net zero on A0 */

    for (;;) {                                         /* 0x0BD670 cmp.w (a0),d1 ; 0x0BD672 bgt */
        if ((int16_t)(uint16_t)r->d[1] <= (int16_t)rd16(m, a0))
            break;
        a0 += 4u;                                      /* 0x0BD66E addq.w #4,a0 */
    }
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);             /* 0x0BD674 move.w (a0)+,d0 */
    a0 += 2u;
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x0BD676 adda.w (a0),a0 */

    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]);
    r->a[7] += 2u;                                     /* 0x0BD678 move.w (a7)+,d2 */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x0BD67A rts */
}

int Ea_156E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0;

    wr32(m, a4 + 0x001Cu, 0x00156F38u);                /* 0x156E5E move.l #$156f38,$1c(a4) */
    a0 = a4 + 0x0034u;                                 /* 0x156E66 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, a0);                         /* 0x156E6A move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0x0000u);                    /* 0x156E6E clr.w $44(a4) */
    wr16(m, a4 + 0x0056u, 0x0001u);                    /* 0x156E72 move.w #$1,$56(a4) */
    wr16(m, a4 + 0x0054u, 0x0003u);                    /* 0x156E78 move.w #$3,$54(a4) */
    wr16(m, a4 + 0x005Eu, 0x0000u);                    /* 0x156E7E clr.w $5e(a4) */
    wr16(m, a4 + 0x004Eu, 0x0003u);                    /* 0x156E82 move.w #$3,$4e(a4) */
    wr16(m, a4 + 0x0052u, 0x0000u);                    /* 0x156E88 move.w #$0,$52(a4) */

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x004Au); /* 0x156E8E move.w $4a(a4),d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x156E92 move.w $46(a4),d0 */

    push_long(m, r, 0x00156E9Cu);                      /* 0x156E96 jsr $bd642.l */
    Sub_BD642(m, r);

    wr16(m, a4 + 0x004Au, (uint16_t)r->d[0]);          /* 0x156E9C move.w d0,$4a(a4) */

    /* 0x156EA0 jmp $3a4a.l : the shared state-init tail */
    wr32(m, a4 + 0x000Cu, 0x00003A9Au);                /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);                /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);                /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);                /* 0x003A62 */
    a0 = a4 + 0x0034u;                                 /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, a0);                         /* 0x003A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                             /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                    /* 0x003A76 move.l a6,(a4) */

    r->a[0] = a0;
    r->a[7] = sp + 4u;                                 /* 0x003A78 rts */
    return 0;
}
