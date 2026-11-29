/* ROM 0x004412: probe the collision map at the object's (x,y) — swap the pair
 * (0x4A(A4)-2, 0x46(A4)) into D0/D1 and call 0x0BD5B6, compare its answer in
 * D0.w against the entry D0.w and set D1.w to 0 or -1. The frame restores
 * D0-D2, so only A0 (left by the probe) survives the rts. */
#include "ea_auto.h"

/* asr.w: arithmetic right shift of a word by 1..15. */
static uint16_t asr_word(uint16_t v, unsigned n)
{
    if ((int16_t)v < 0)
        return (uint16_t)((v >> n) | (uint16_t)(0xFFFFu << (16u - n)));
    return (uint16_t)(v >> n);
}

/* 0x0BD5B6: locate the map cell for (D0.w = x, D1.w = y). Two range checks
 * against the A5+0x998..0x99E bounds pick the cell list; on a miss D0.w =
 * 0x8000 and A0 = 0x0BD5AE. On a hit the (A0,D0.w*2) offset table gives a
 * negative entry delta, a scan backwards by 4-byte records runs while D1.w is
 * below the record's key, and D0.w becomes the record's first word with A0
 * following the record's link. D2 is saved on the stack and kept. */
static void s_bd5b6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0];

    push_word(m, r, (uint16_t)d2);                  /* 0x0BD5B6 move.w d2,-(a7) */

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x099Au)));
    d0 = set_word(d0, asr_word((uint16_t)d0, 1u));  /* 0x0BD5BC asr.w #1,d0 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Eu))      /* 0x0BD5BE cmp/bcc */
        goto l_bd612;

    d2 = set_word(d2, (uint16_t)d1);                /* 0x0BD5C4 move.w d1,d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x0998u)));
    d2 = set_word(d2, asr_word((uint16_t)d2, 2u));  /* 0x0BD5CA asr.w #2,d2 */
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Cu))      /* 0x0BD5CC cmp/bcc */
        goto l_bd612;

    a0 = rd32(m, a5 + 0x098Cu);                     /* 0x0BD5D2 movea.l $98c(a5),a0 */
    goto l_bd5f8;

l_bd612:
    d0 = set_word(d0, 0x8000u);                     /* 0x0BD612 move.w #$8000,d0 */
    a0 = 0x000BD5AEu;                               /* 0x0BD616 movea.l #$bd5ae,a0 */
    goto done;

l_bd5f8:
    d0 = set_word(d0, rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)));
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0)); /* 0x0BD5FC neg.w d0 */
    /* 0x0BD5FE adda.w -$2(a0,d0.w*2),a0: capstone drops the scale-2 index; the
     * source word is read at a0 + D0.w*2 - 2 and added to the base a0. */
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2) - 2u);
    a0 -= 4u;                                       /* 0x0BD602 subq.w #4,a0 */
    a0 += 4u;                                       /* 0x0BD604 addq.w #4,a0 */
    while ((int16_t)rd16(m, a0) > (int16_t)(uint16_t)d1) /* 0x0BD606 cmp/blt */
        a0 += 4u;
    d0 = set_word(d0, rd16(m, a0));                 /* 0x0BD60A move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);  /* 0x0BD60C adda.w (a0),a0 */

done:
    r->d[2] = set_word(d2, rd16(m, r->a[7]));       /* 0x0BD60E move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0BD610 rts */
}

int Ea_004412(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];

    /* 0x004412 movem.l d0-d2,-(a7): 12 bytes */
    r->a[7] = sp - 12u;
    wr32(m, sp - 12u, d0);
    wr32(m, sp - 8u, d1);
    wr32(m, sp - 4u, d2);

    d2 = set_word(d2, (uint16_t)d0);                /* 0x004416 move.w d0,d2 */
    d0 = set_word(d0, rd16(m, a4 + 0x46u));         /* 0x004418 move.w $46(a4),d0 */
    d1 = set_word(d1, rd16(m, a4 + 0x4Au));         /* 0x00441C move.w $4a(a4),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 2u)); /* 0x004420 subq.w #2,d1 */

    {                                               /* 0x004422 exg.l d1,d0 */
        uint32_t t = d0;
        d0 = d1;
        d1 = t;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, 0x00442Au);                     /* 0x004424 jsr $bd5b6.l */
    s_bd5b6(m, r);

    /* 0x00442A cmp.w d0,d2 ; 0x00442C ble: D2.w <= D0.w -> D1.w = -1 */
    if ((int16_t)(uint16_t)d2 <= (int16_t)(uint16_t)r->d[0])
        d1 = set_word(d1, 0xFFFFu);                 /* 0x004432 move.w #$ffff,d1 */
    else
        d1 = set_word(d1, 0u);                      /* 0x00442E clr.w d1 */

    r->d[0] = rd32(m, sp - 12u);                    /* 0x004436 movem.l (a7)+ */
    r->d[1] = rd32(m, sp - 8u);
    r->d[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                              /* 0x00443A rts */
    return 0;
}
