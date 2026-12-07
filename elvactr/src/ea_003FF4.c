/* ROM 0x003FF4: queue one 18-byte sprite record for the object (cell from
 * *(A4+8), position from +0x46/+0x4A + +0x52/+0x54 against the A5+0x1BC4/
 * +0x1BC6 screen origin, minus half the cell) into the sprite queue selected
 * by +0x4E & 7, then refresh the sprite block through 0x004856. Skipped
 * entirely while +0xB4 is set.
 *
 *   003FF4  tst.w $b4(a4) ; bne.b $406E (rts)
 *   003FFA  d0 = $46(a4) ; d1 = $4a(a4) ; add.w $52/$54 ; sub.w $1bc4/$1bc6(a5)
 *   004012  a1 = $8(a4) ; d3 = (a1) ; d2 = (a1+2) ; +1 ; d2 <<= 3 ; d3 <<= 4
 *   004024  d0 -= d2 ; d1 -= d3
 *   004028  d2 = $4e(a4) & 7 ; a2 = A5+0x1CF0+d2*2 ; if ((a2) == 0) -> 0x4068
 *   00403C  (a2)-- ; a2 = A5+0x1D00+d2*4 ; d2 = a2 ; a2 = (a2)
 *           push 0, $ac(a4), $96(a4), d1, d0, 0, 0, a1
 *   004068  jsr 0x004856
 *   00406E  rts */
#include "ea_auto.h"

/* .b/.w writes to a data register keep its upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x004856: copy the +0x70..+0x8A box to the sprite block at *(A4+4) and add
 * the +0x46/+0x4A origin. Entered by jsr, so it pops its own return address.
 * (Same verified helper as in ea_003AAC.c.) */
static void Sub_004856(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, d0, d1;

    d0 = rd32(m, a4 + 0x04u);                    /* 0x004856 move.l $4(a4),d0 */
    if (d0 == 0u) {                              /* 0x00485A beq.w $48F4 */
        r->d[0] = d0;
        r->a[7] += 4u;                           /* 0x0048F4 rts */
        return;
    }
    a0 = d0;                                     /* 0x00485E movea.l d0,a0 */

    if ((int16_t)rd16(m, a4 + 0x00ACu) != 0) {   /* 0x004860 tst.w $ac(a4) */
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0088u)); /* 0x004876 */
        d0 = wset(d0, rd16(m, a4 + 0x0072u));    /* 0x00487C */
        d1 = wset(r->d[1], rd16(m, a4 + 0x007Cu)); /* 0x004880 */
    } else {
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0086u)); /* 0x004866 */
        d0 = wset(d0, rd16(m, a4 + 0x0070u));    /* 0x00486C */
        d1 = wset(r->d[1], rd16(m, a4 + 0x007Au)); /* 0x004870 */
    }

    wr16(m, a0 + 0x0u, (uint16_t)d0);            /* 0x004884 move.w d0,(a0) */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0076u))); /* 0x004886/0x00488A */
    wr16(m, a0 + 0x2u, (uint16_t)d0);
    d0 = wset(d0, rd16(m, a4 + 0x0074u));        /* 0x00488E */
    wr16(m, a0 + 0x4u, (uint16_t)d0);            /* 0x004892 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0078u))); /* 0x004896/0x00489A */
    wr16(m, a0 + 0x6u, (uint16_t)d0);
    wr16(m, a0 + 0x8u, (uint16_t)d1);            /* 0x00489E */
    d1 = wset(d1, (uint16_t)(d1 + rd16(m, a4 + 0x0080u))); /* 0x0048A2/0x0048A6 */
    wr16(m, a0 + 0xAu, (uint16_t)d1);
    d0 = wset(d0, rd16(m, a4 + 0x007Eu));        /* 0x0048AA */
    wr16(m, a0 + 0xCu, (uint16_t)d0);            /* 0x0048AE */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0082u))); /* 0x0048B2/0x0048B6 */
    wr16(m, a0 + 0xEu, (uint16_t)d0);
    wr16(m, a4 + 0x00AAu, rd16(m, a4 + 0x008Au)); /* 0x0048BA */

    d0 = wset(d0, (uint16_t)(rd16(m, a4 + 0x0046u) + rd16(m, a4 + 0x0052u)));
    d1 = wset(d1, (uint16_t)(rd16(m, a4 + 0x004Au) + rd16(m, a4 + 0x0054u)));
    wr16(m, a0 + 0x0u, (uint16_t)(rd16(m, a0 + 0x0u) + d0)); /* 0x0048D0 */
    wr16(m, a0 + 0x2u, (uint16_t)(rd16(m, a0 + 0x2u) + d0)); /* 0x0048D2 */
    wr16(m, a0 + 0x4u, (uint16_t)(rd16(m, a0 + 0x4u) + d1)); /* 0x0048D6 */
    wr16(m, a0 + 0x6u, (uint16_t)(rd16(m, a0 + 0x6u) + d1)); /* 0x0048DA */
    wr16(m, a0 + 0x8u, (uint16_t)(rd16(m, a0 + 0x8u) + d0)); /* 0x0048DE */
    wr16(m, a0 + 0xAu, (uint16_t)(rd16(m, a0 + 0xAu) + d0)); /* 0x0048E2 */
    wr16(m, a0 + 0xCu, (uint16_t)(rd16(m, a0 + 0xCu) + d1)); /* 0x0048E6 */
    wr16(m, a0 + 0xEu, (uint16_t)(rd16(m, a0 + 0xEu) + d1)); /* 0x0048EA */
    wr8(m, a0 + 0x13u, 1u);                      /* 0x0048EE move.b #1,$13(a0) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                               /* 0x0048F4 rts */
}

static int ea_003ff4_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d2, d3, a1, a2;

    if (rd16(m, a4 + 0x00B4u) != 0u) {           /* 0x003FF4 bne.b $406E */
        r->a[7] += 4u;                           /* 0x00406E rts */
        return 0;
    }

    d0 = rd16(m, a4 + 0x0046u);                  /* 0x003FFA move.w */
    d1 = rd16(m, a4 + 0x004Au);                  /* 0x003FFE */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x0052u)); /* 0x004002 add.w */
    d1 = (uint16_t)(d1 + rd16(m, a4 + 0x0054u)); /* 0x004006 */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u)); /* 0x00400A sub.w */
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u)); /* 0x00400E */

    a1 = rd32(m, a4 + 0x08u);                    /* 0x004012 movea.l $8(a4),a1 */
    d3 = rd16(m, a1 + 0x0u);                     /* 0x004016 move.w (a1),d3 */
    d2 = rd16(m, a1 + 0x2u);                     /* 0x004018 move.w $2(a1),d2 */
    d2 = (uint16_t)(d2 + 1u);                    /* 0x00401C addq.w */
    d3 = (uint16_t)(d3 + 1u);                    /* 0x00401E addq.w */
    d2 = (uint16_t)(d2 << 3);                    /* 0x004020 lsl.w #3 */
    d3 = (uint16_t)(d3 << 4);                    /* 0x004022 lsl.w #4 */
    d0 = (uint16_t)(d0 - d2);                    /* 0x004024 sub.w d2,d0 */
    d1 = (uint16_t)(d1 - d3);                    /* 0x004026 sub.w d3,d1 */

    d2 = rd16(m, a4 + 0x004Eu);                  /* 0x004028 move.w $4e(a4),d2 */
    d2 = (uint16_t)(d2 & 7u);                    /* 0x00402C andi.w #7 */
    a2 = a5 + 0x1CF0u + (uint32_t)((int32_t)(int16_t)d2 * 2); /* 0x004030/0x004034 */
    if (rd16(m, a2) != 0u) {                     /* 0x004038 tst.w/beq.b */
        wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u)); /* 0x00403C subq.w #1 */
        a2 = a5 + 0x1D00u + (uint32_t)((int32_t)(int16_t)d2 * 4); /* 0x00403E/0x004042 */
        d2 = a2;                                 /* 0x004046 move.l a2,d2 */
        a2 = rd32(m, a2);                        /* 0x004048 movea.l (a2),a2 */

        a2 -= 2u; wr16(m, a2, 0u);               /* 0x00404A */
        a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00ACu)); /* 0x00404E */
        a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x0096u)); /* 0x004052 */
        a2 -= 2u; wr16(m, a2, (uint16_t)d1);     /* 0x004056 */
        a2 -= 2u; wr16(m, a2, (uint16_t)d0);     /* 0x004058 */
        a2 -= 2u; wr16(m, a2, 0u);               /* 0x00405A */
        a2 -= 2u; wr16(m, a2, 0u);               /* 0x00405E */
        a2 -= 4u; wr32(m, a2, a1);               /* 0x004062 move.l a1,-(a2) */
        wr32(m, d2, a2);                         /* 0x004064 move.l a2,(d2.l) */
    }

    /* Everything up to here is word-sized (the high words survive), except
     * 0x004046 move.l a2,d2 on the queueing path, where D2 is a RAM address. */
    r->d[0] = wset(r->d[0], (uint16_t)d0);
    r->d[1] = wset(r->d[1], (uint16_t)d1);
    r->d[2] = (d2 > 0xFFFFu) ? d2 : wset(r->d[2], (uint16_t)d2);
    r->d[3] = wset(r->d[3], (uint16_t)d3);
    r->a[1] = a1;
    r->a[2] = a2;

    push_long(m, r, 0x00406Eu);                  /* 0x004068 jsr $4856 */
    Sub_004856(m, r);
    return 0;
}

/* 0x003FF4 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_003FF4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_003ff4_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
