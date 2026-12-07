/* ROM 0x02A494: append a 20-byte record (2 zero words, D3, D0, D1, D5, A0, tag $323F6) to the
 * buffer whose write pointer lives at A5+0x36B8, or clamp D0/D1 to $7FF and D2 to $FFFF once
 * that pointer reaches the buffer end $40BBBE. */
#include "gl_auto.h"

int Gl_02A494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];                 /* 0x408000 */
    uint32_t sp = r->a[7];
    uint32_t a1;                           /* buffer write pointer */
    uint32_t p;
    uint16_t c;

    /* 0x02A494  movea.l $36b8(a5),a1  -> A5+0x36B8 = 0x40B6B8 */
    a1 = rd32(m, a5 + 0x36B8u);
    r->a[1] = a1;

    /* 0x02A498  cmpa.l #$40bbbe,a1   (a1 - $40BBBE, unsigned)
     * 0x02A49E  bcc.b  $2a4c6        (branch when C clear, i.e. a1 >= $40BBBE) */
    if (a1 >= 0x40BBBEu) {
        /* 0x02A4C6  move.w #$7ff,d0   (low word only) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x07FFu;
        /* 0x02A4CA  move.w #$7ff,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x07FFu;
        /* 0x02A4CE  move.w #$ffff,d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;
        /* 0x02A4D2  rts  (A1 keeps the loaded pointer) */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x02A4A0  addq.w #$1,$36bc(a5)  -> 0x40B6BC record counter */
    c = rd16(m, a5 + 0x36BCu);
    wr16(m, a5 + 0x36BCu, (uint16_t)(c + 1u));

    /* 0x02A4A4  add.w -$4104(a5),d0   -> 0x403EFC, word add into low word of D0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 - 0x4104u));

    /* 0x02A4A8  add.w -$4102(a5),d1   -> 0x403EFE */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[1] + rd16(m, a5 - 0x4102u));

    p = a1;
    wr16(m, p, 0u);                    p += 2u;  /* 0x02A4AC  clr.w (a1)+ */
    wr16(m, p, 0u);                    p += 2u;  /* 0x02A4AE  clr.w (a1)+ */
    wr16(m, p, (uint16_t)r->d[3]);     p += 2u;  /* 0x02A4B0  move.w d3,(a1)+ */
    wr16(m, p, (uint16_t)r->d[0]);     p += 2u;  /* 0x02A4B2  move.w d0,(a1)+ */
    wr16(m, p, (uint16_t)r->d[1]);     p += 2u;  /* 0x02A4B4  move.w d1,(a1)+ */
    wr16(m, p, (uint16_t)r->d[5]);     p += 2u;  /* 0x02A4B6  move.w d5,(a1)+ */
    wr32(m, p, r->a[0]);               p += 4u;  /* 0x02A4B8  move.l a0,(a1)+ */
    wr32(m, p, 0x000323F6u);           p += 4u;  /* 0x02A4BA  move.l #$323f6,(a1)+ */

    /* 0x02A4C0  move.l a1,$36b8(a5)  (a1 now points past the record: +$14) */
    wr32(m, a5 + 0x36B8u, p);
    r->a[1] = p;                           /* A1 = old pointer + $14 */

    /* 0x02A4C4  rts */
    r->a[7] = sp + 4u;
    return 0;
}
