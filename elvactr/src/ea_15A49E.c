/* ROM 0x15A49E: arm a "falling/grab" object at A4 - clear the movement longs
 * (+0x64/+0x68), set the +0x90 size word to 0x3100 and the +0xC script step
 * to 0x14F78E, then (0x14F550) look up the map cell under the object's
 * +0x46/+0x4A origin, copy the cell box into +0xBE..+0xC4 and hit-test the
 * object list at 0x41B818, storing the hit object at +0xC6 (or zero). */
#include "ea_auto.h"

/* 0x0BD546: hit-test the +0x34 box (and the optional +0x24 box) of every
 * object in the 0x41B818 list against the point (D0.w,D1.w). D0 = 0 none,
 * 1 first box, 2 second box; A0 = the last object tested. Returns 1 when the
 * caller's "ble" after the jsr is taken (result 0 or the 0x0BD516 hit). */
static int Sub_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0_in = r->d[0], d1_in = r->d[1];
    uint32_t a0, a1_in;
    uint32_t d2_in;
    uint16_t n;
    int hit;

    /* 0x0BD546 movem.w d0-d1,-(a7) */
    push_word(m, r, (uint16_t)d1_in);
    push_word(m, r, (uint16_t)d0_in);
    push_long(m, r, 0x000BD54Cu);                  /* 0x0BD54A bsr $BD516 */
    Ea_0BD516(m, r);
    /* 0x0BD516 ends in sne.b/ext.w d0: Z clear (d0.w = 0xFFFF) means the map
     * cell hit, and that is the flag state left at the rts behind bne. */
    hit = (uint16_t)r->d[0] != 0u;
    /* 0x0BD54C movem.w (a7)+,d0-d1: a word load into a data register
     * sign-extends to 32 bits. */
    r->d[0] = (uint32_t)(int32_t)(int16_t)d0_in;
    r->d[1] = (uint32_t)(int32_t)(int16_t)d1_in;
    r->a[7] += 4u;
    if (hit)
        return 1;                                  /* 0x0BD550 bne $BD59C (rts) */

    a0 = r->a[0];
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {       /* 0x0BD552 tst.w $41B818 */
        r->d[0] = 0u;                              /* 0x0BD59A moveq #0,d0 */
        return 1;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7) */
    d2_in = r->d[2];
    a1_in = r->a[1];
    n = rd16(m, 0x0041B818u);                      /* 0x0BD55E move.w $41B818,d2 */
    r->a[1] = 0x0041B81Cu;                         /* 0x0BD564 lea $41B81C,a1 */

    for (;;) {
        int16_t lo, hi, v;
        int le = 1;

        a0 = rd32(m, r->a[1]);                     /* 0x0BD56A movea.l (a1)+,a0 */
        r->a[1] += 4u;
        r->a[0] = a0;

        /* cmp2.w over the pair {lo,hi}: inside when lo <= v <= hi. */
        lo = (int16_t)rd16(m, a0 + 0x34u);
        hi = (int16_t)rd16(m, a0 + 0x36u);
        v = (int16_t)r->d[0];
        if (v >= lo && v <= hi) {                  /* 0x0BD56C cmp2.w $34(a0),d0 */
            lo = (int16_t)rd16(m, a0 + 0x3Cu);
            hi = (int16_t)rd16(m, a0 + 0x3Eu);
            v = (int16_t)r->d[1];
            if (v >= lo && v <= hi) {              /* 0x0BD574/0x0BD57A */
                r->d[0] = 1u;                      /* 0x0BD5AA moveq #1,d0 */
                le = 0;
                goto done;
            }
        }
        if (rd32(m, a0 + 0x24u) == 0u)             /* 0x0BD57C tst.l $24(a0) */
            goto next;
        lo = (int16_t)rd16(m, a0 + 0x24u);         /* 0x0BD582 cmp2.w $24(a0),d0 */
        hi = (int16_t)rd16(m, a0 + 0x26u);
        v = (int16_t)r->d[0];
        if (v < lo || v > hi)
            goto next;
        lo = (int16_t)rd16(m, a0 + 0x2Cu);         /* 0x0BD58A cmp2.w $2c(a0),d1 */
        hi = (int16_t)rd16(m, a0 + 0x2Eu);
        v = (int16_t)r->d[1];
        if (v >= lo && v <= hi) {                  /* 0x0BD590 bcc $BD59E */
            r->d[0] = 2u;                          /* 0x0BD5A2 moveq #2,d0 */
            le = 0;
            goto done;
        }
next:
        if ((uint16_t)--n != 0xFFFFu)              /* 0x0BD592 dbra d2,$BD56A */
            continue;
        r->d[0] = 0u;                              /* 0x0BD59A moveq #0,d0 */
done:
        r->d[2] = d2_in;                           /* 0x0BD596 movem.l (a7)+,d2/a1 */
        r->a[1] = a1_in;
        return le;
    }
}

/* 0x14F550: fill the +0xBE..+0xC4 box from the map cell under (+0x46,+0x4A)
 * and store the object hit at that point in +0xC6 (0 when none). */
static void Sub_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    int le;

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));   /* 0x14F550 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));   /* 0x14F554 */
    push_long(m, r, 0x0014F55Eu);                  /* 0x14F558 jsr $BD9F2 */
    Ea_0BD9F2(m, r);
    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);      /* 0x14F55E move.w d0,$bc(a4) */
    a0 = r->a[0];                                  /* 0x14F562 (a0).. */
    wr16(m, a4 + 0x00BEu, rd16(m, a0 + 0x00u));
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0x02u));
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 0x04u));
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 0x06u));
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);       /* 0x14F578 move.w d0,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));   /* 0x14F57A move.w $46(a4),d0 */
    push_long(m, r, 0x0014F584u);                  /* 0x14F57E jsr $BD546 */
    le = Sub_0BD546(m, r);
    if (le)                                        /* 0x14F584 ble.w $14F58E */
        wr32(m, a4 + 0x00C6u, 0u);                 /* 0x14F58E move.l #0,$c6(a4) */
    else
        wr32(m, a4 + 0x00C6u, r->a[0]);            /* 0x14F588 move.l a0,$c6(a4) */
}

static int ea_15a49e_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0064u, 0u);                     /* 0x15A49E clr.l $64(a4) */
    wr32(m, a4 + 0x0068u, 0u);                     /* 0x15A4A2 clr.l $68(a4) */
    wr32(m, a4 + 0x0090u, 0x00003100u);            /* 0x15A4A6 */
    wr32(m, a4 + 0x000Cu, 0x0014F78Eu);            /* 0x15A4AE */

    push_word(m, r, rd16(m, a4 + 0x004Au));        /* 0x15A4B6 move.w $4a(a4),-(a7) */
    push_word(m, r, rd16(m, a4 + 0x0046u));        /* 0x15A4BA move.w $46(a4),-(a7) */
    push_long(m, r, 0x0015A4C4u);                  /* 0x15A4BE jsr $14F550 */
    Sub_14F550(m, r);
    r->a[7] += 4u;                                 /* 0x15A4C4 addq.w #4,a7 */
    r->a[7] += 4u;                                 /* 0x15A4C6 rts */
    return 0;
}

/* 0x15A49E leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_15A49E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_15a49e_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
