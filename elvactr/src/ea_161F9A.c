/* ROM 0x161F9A: pull the object in A4 one row up in the collision tilemap when
 * the cell above it is free (the mirror-image twin of 0x161FF4):
 *
 *   161F9A  D0 = A4+0x46 - 0x14 ; D2 = A4+0x4A - 4
 *   161FAA  push D0/D2 ; D1 = D2.w ; jsr 0xBD516 (tile solid at D0,D1?)
 *   161FB6  pop D0/D2 ; beq -> 0x161FC2  (cell is free)
 *   161FBE  moveq #0,D0 ; rts           (blocked: nothing happens)
 *   161FC2  D1 = D2.w ; jsr 0xBD642 (find the row entry for D0/D1)
 *   161FCA  D0.w == 0x7FFF -> moveq #0,D0 ; rts
 *   161FD0  D0.w-- ; store it at A4+0x4A and A4+0xBC, copy the 4 words the
 *           helper left at (A0) into A4+0xBE..0xC4 and return D0 = 0xFF
 *   161FF2  rts
 */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* word writes to a data register keep its high half. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* ROM 0x0BD516: is the tile at (D0>>2, D1>>1) of the collision map solid?
 * Returns 0 when the cell is outside the map or passable, 0xFFFF when solid
 * (Scc/ext of the tile's bit 0, i.e. mask 0x80 of the byte at A0). */
static void h_0BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] -
                                           rd16(m, a5 + 0x0998u))); /* 0x0BD516 */
    uint32_t d1 = r->d[1];

    d0 = wset(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2)); /* 0x0BD51A asr.w #2 */
    r->d[0] = d0;
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) { /* 0x0BD51C cmp.w ; 0x0BD520 bcc */
        r->d[0] = 0u;                           /* 0x0BD542 moveq #0,D0 */
        r->a[7] += 4u;
        return;
    }
    d1 = wset(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au))); /* 0x0BD522 */
    d1 = wset(d1, (uint16_t)((int16_t)(uint16_t)d1 >> 1)); /* 0x0BD526 asr.w #1 */
    r->d[1] = d1;
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) { /* 0x0BD528 cmp.w ; 0x0BD52C bcc */
        r->d[0] = 0u;                           /* 0x0BD542 moveq #0,D0 */
        r->a[7] += 4u;
        return;
    }
    d0 = wset(d0, (uint16_t)d0);                /* 0x0BD52E ext.l D0 */
    r->d[0] = d0;
    {
        uint32_t a0 = rd32(m, a5 + 0x0994u);    /* 0x0BD530 movea.l $994(a5),A0 */
        uint32_t base = a0;

        /* 0x0BD534 adda.w (a0,d1.w*2),A0 : sign-extended word index. */
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, base + (uint16_t)((uint16_t)d1 * 2u));
        r->a[0] = a0;
        /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b D0 ; 0x0BD53E ext.w D0 */
        r->d[0] = wset(d0, (uint16_t)((EA_MAP_BIT(m, a0, d0)) ? 0xFFFFu : 0x0000u));
    }
    r->a[7] += 4u;                              /* 0x0BD540 rts */
}

/* ROM 0x0BD642: walk the column table at A5+0x988 for D0>>2 and return the
 * word at the first entry whose key is >= D1>>1, with A0 pointing past it
 * (the entry address + 2 + the offset word that follows). 0x7FFF/D0 and the
 * sentinel row A0 = 0x0BD5AE when the column is out of range. */
static void h_0BD642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] -
                                           rd16(m, a5 + 0x0998u))); /* 0x0BD644 */
    uint32_t d1 = r->d[1], d2;

    r->a[7] -= 2u;                              /* 0x0BD642 move.w D2,-(A7) */
    wr16(m, r->a[7], (uint16_t)r->d[2]);

    d0 = wset(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2)); /* 0x0BD648 asr.w #2 */
    r->d[0] = d0;
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))  /* 0x0BD64A cmp.w ; 0x0BD64E bcc */
        goto out_of_range;

    d2 = wset(r->d[2], (uint16_t)d1);           /* 0x0BD650 move.w D1,D2 */
    d2 = wset(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x099Au))); /* 0x0BD652 */
    d2 = wset(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 1)); /* 0x0BD656 asr.w #1 */
    r->d[2] = d2;
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Eu))  /* 0x0BD658 cmp.w ; 0x0BD65C bcc */
        goto out_of_range;

    {
        uint32_t a0 = rd32(m, a5 + 0x0988u);    /* 0x0BD65E movea.l $988(a5),A0 */
        uint32_t base = a0;

        /* 0x0BD662 move.w (a0,d0.w*2),D0 ; 0x0BD666 neg.w D0 ;
         * 0x0BD668 adda.w -$2(a0,d0.w),A0 */
        d0 = wset(d0, rd16(m, base + (uint16_t)((uint16_t)d0 * 2u)));
        d0 = wset(d0, (uint16_t)(0u - (uint16_t)d0)); /* neg.w D0 */
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, base + (uint16_t)((uint16_t)d0 - 2u));
        r->d[0] = d0;
        r->a[0] = a0;
        a0 -= 4u;                               /* 0x0BD66C subq.w #4,A0 */
        a0 += 4u;                               /* 0x0BD66E addq.w #4,A0 */
        r->a[0] = a0;
        /* 0x0BD670 cmp.w (a0),D1 ; 0x0BD672 bgt loop (D1 > (A0) -> next) */
        while ((int16_t)d1 > (int16_t)rd16(m, a0)) {
            a0 += 4u;
            r->a[0] = a0;
        }
        d0 = wset(d0, rd16(m, a0));             /* 0x0BD674 move.w (a0)+,D0 */
        a0 += 2u;
        r->d[0] = d0;
        /* 0x0BD676 adda.w (a0),A0 */
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
        r->a[0] = a0;
    }
    r->d[2] = wset(r->d[2], rd16(m, r->a[7]));  /* 0x0BD678 move.w (A7)+,D2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                              /* 0x0BD67A rts */
    return;

out_of_range:
    r->d[0] = wset(r->d[0], 0x7FFFu);           /* 0x0BD67C move.w #$7fff,D0 */
    r->a[0] = 0x000BD5AEu;                      /* 0x0BD680 */
    r->d[2] = wset(r->d[2], rd16(m, r->a[7]));  /* 0x0BD686 move.w (A7)+,D2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                              /* 0x0BD688 rts */
}

int Ea_161F9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d2 = r->d[2];
    uint32_t cres;

    d0 = wset(d0, rd16(m, a4 + 0x0046u));       /* 0x161F9A move.w $46(a4),D0 */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 - 0x0014u)); /* 0x161F9E subi.w #$14 */
    d2 = wset(d2, rd16(m, a4 + 0x004Au));       /* 0x161FA2 move.w $4a(a4),D2 */
    d2 = wset(d2, (uint16_t)((uint16_t)d2 - 0x0004u)); /* 0x161FA6 subi.w #$4 */
    r->d[0] = d0;
    r->d[2] = d2;

    r->a[7] -= 8u;                              /* 0x161FAA movem.l D0/D2,-(A7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d2);

    r->d[1] = wset(r->d[1], (uint16_t)d2);      /* 0x161FAE move.w D2,D1 */
    push_long(m, r, 0x00161FB6u);               /* 0x161FB0 jsr $bd516.l */
    h_0BD516(m, r);

    /* the beq below tests the flags the callee left, i.e. its own D0.w,
     * while the movem restore puts the caller's D0 back. */
    cres = (uint16_t)r->d[0];
    d0 = rd32(m, r->a[7] + 0u);                 /* 0x161FB6 movem.l (A7)+,D0/D2 */
    d2 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = d0;
    r->d[2] = d2;

    /* 0x161FBA beq 0x161FC2: the cell was free at (D0,D1). */
    if (cres != 0u) {
        r->d[0] = 0u;                           /* 0x161FBE moveq #0,D0 */
        r->a[7] += 4u;                          /* 0x161FC0 rts */
        return 0;
    }

    r->d[1] = wset(r->d[1], (uint16_t)d2);      /* 0x161FC2 move.w D2,D1 */
    push_long(m, r, 0x00161FCAu);               /* 0x161FC4 jsr $bd642.l */
    h_0BD642(m, r);
    d0 = r->d[0];

    if ((uint16_t)d0 == 0x7FFFu) {              /* 0x161FCA cmpi.w #$7fff ; 0x161FCE beq */
        r->d[0] = 0u;                           /* 0x161FBE moveq #0,D0 */
        r->a[7] += 4u;                          /* 0x161FC0 rts */
        return 0;
    }

    d0 = wset(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x161FD0 subq.w #1,D0 */
    r->d[0] = d0;
    wr16(m, a4 + 0x004Au, (uint16_t)d0);        /* 0x161FD2 */
    wr16(m, a4 + 0x00BCu, (uint16_t)d0);        /* 0x161FD6 */
    wr16(m, a4 + 0x00BEu, rd16(m, r->a[0] + 0x0000u)); /* 0x161FDA */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 0x0002u)); /* 0x161FDE */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 0x0004u)); /* 0x161FE4 */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 0x0006u)); /* 0x161FEA */
    r->d[0] = 0x000000FFu;                      /* 0x161FF0 moveq #$ff,D0 */
    r->a[7] += 4u;                              /* 0x161FF2 rts */
    return 0;
}
