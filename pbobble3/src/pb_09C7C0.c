/* ROM 0x09C7C0: queue background and sprite lists for the stage-clear / transition handler and set state pointer 0x09C7C0. */
#include "pb_auto.h"

/* ROM 0x09A7CC: queue background tilemap list 0x40B0E4 via Pb_08A436. */
static int sub_09A7CC(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0040B0E4u);               /* 0x09A7CC move.l #$40b0e4, -(a7) */
    push_long(m, r, 0x0009A7D8u);               /* 0x09A7D2 jsr $8a436.l */
    if ((rc = Pb_08A436(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                              /* 0x09A7D8 addq.w #$4, a7 */
    r->a[7] += 4u;                              /* 0x09A7DA rts */
    return 0;
}

/* ROM 0x09A862: look up sprite palette/priority word from ROM 0x09A8F0[D0.w]. */
static int sub_09A862(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t a0 = 0x0009A8F0u;                  /* 0x09A866 lea.l $9a8f0.l, a0 */

    r->a[7] = save_sp;                          /* 0x09A862 movem.l a0, -(a7) */
    wr32(m, save_sp, r->a[0]);

    d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x09A86C move.w (a0, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], d0w);

    r->a[0] = rd32(m, save_sp);                 /* 0x09A870 movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                          /* 0x09A874 rts */
    return 0;
}

/* ROM 0x09A876: decode sprite descriptor from A0+4->+4 and queue it via Pb_08A5E2. */
static int sub_09A876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d5w;
    uint16_t d6w = (uint16_t)r->d[6];
    int rc;

    r->a[7] = save_sp;                          /* 0x09A876 movem.l d0-d5/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);

    a0 = rd32(m, a0 + 4u);                      /* 0x09A87A movea.l $4(a0), a0 */
    a0 = rd32(m, a0 + 4u);                      /* 0x09A87E movea.l $4(a0), a0 */
    d5w = rd16(m, a0 + 8u);                     /* 0x09A882 move.w $8(a0), d5 */
    d0w &= 1u;                                  /* 0x09A886 andi.w #$1, d0 */
    d5w ^= d0w;                                 /* 0x09A88A eor.w d0, d5 */
    d6w = (uint16_t)(d6w + rd16(m, a0 + 0x0Au)); /* 0x09A88C add.w $a(a0), d6 */

    if ((d5w & 1u) != 0u) {                     /* 0x09A890-0x09A894 btst.b #$0, d5 ; bne.b $9a89c */
        d1w = (uint16_t)(d1w - rd16(m, a0 + 4u)); /* 0x09A89C sub.w $4(a0), d1 */
    } else {
        d1w = (uint16_t)(d1w + rd16(m, a0 + 4u)); /* 0x09A896 add.w $4(a0), d1 */
    }
    d2w = (uint16_t)(d2w + rd16(m, a0 + 6u));   /* 0x09A8A0 add.w $6(a0), d2 */
    a0 = rd32(m, a0);                           /* 0x09A8A4 movea.l (a0), a0 */

    d0w = (uint16_t)((((uint16_t)rd8(m, a0 + 1u) & 0x00FFu) + 1u) << 3); /* 0x09A8A6-0x09A8B0 */
    d1w = (uint16_t)(d1w - d0w);                /* 0x09A8B2 sub.w d0, d1 */
    d0w = (uint16_t)((((uint16_t)rd8(m, a0) & 0x00FFu) + 1u) << 4); /* 0x09A8B4-0x09A8BC */
    d2w = (uint16_t)(d2w - d0w);                /* 0x09A8BE sub.w d0, d2 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->a[0] = a0;

    push_word(m, r, d3w);                       /* 0x09A8C0 move.w d3, -(a7) */
    push_word(m, r, d4w);                       /* 0x09A8C2 move.w d4, -(a7) */
    push_word(m, r, d5w);                       /* 0x09A8C4 move.w d5, -(a7) */
    push_word(m, r, 0x0000u);                   /* 0x09A8C6 move.w #$0, -(a7) */
    push_word(m, r, d2w);                       /* 0x09A8CA move.w d2, -(a7) */
    push_word(m, r, d1w);                       /* 0x09A8CC move.w d1, -(a7) */
    push_long(m, r, a0);                        /* 0x09A8CE move.l a0, -(a7) */
    push_long(m, r, 0x0009A8D6u);               /* 0x09A8D0 jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 16u;                             /* 0x09A8D6 lea.l $10(a7), a7 */
    r->d[0] = rd32(m, save_sp + 0u);            /* 0x09A8DA movem.l (a7)+, d0-d5/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[1] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                          /* 0x09A8DE rts */
    return 0;
}

/* ROM 0x09A7DC: draw the transition sprite at A5+0x30F2/0x30F4 with frame A5+0x30F8 and flip flag D0.w. */
static int sub_09A7DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a5 = r->a[5];
    int rc;

    r->a[7] = save_sp;                          /* 0x09A7DC movem.l d0-d3/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);

    r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]); /* 0x09A7E0 move.w d0, d3 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x30F2u)); /* 0x09A7E2 move.w $30f2(a5), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x30F4u)); /* 0x09A7E6 move.w $30f4(a5), d2 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30F8u)); /* 0x09A7EA move.w $30f8(a5), d0 */

    push_long(m, r, 0x0009A7F2u);               /* 0x09A7EE bsr.w $9a862 */
    if ((rc = sub_09A862(m, r)) < 0) {
        return rc;
    }

    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]); /* 0x09A7F2 move.w d0, d4 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30F8u)); /* 0x09A7F4 move.w $30f8(a5), d0 */
    r->a[0] = a5 + 0x30E4u;                     /* 0x09A7F8 lea.l $30e4(a5), a0 */

    push_long(m, r, 0x0009A800u);               /* 0x09A7FC bsr.w $9a876 */
    if ((rc = sub_09A876(m, r)) < 0) {
        return rc;
    }

    r->d[0] = rd32(m, save_sp + 0u);            /* 0x09A800 movem.l (a7)+, d0-d3/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                          /* 0x09A804 rts */
    return 0;
}

int Pb_09C7C0(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0009C7C6u);               /* 0x09C7C0 jsr $9a7cc.l */
    if ((rc = sub_09A7CC(m, r)) < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], 0u);            /* 0x09C7C6 move.w #$0, d0 */
    push_long(m, r, 0x0009C7D0u);               /* 0x09C7CA jsr $9a7dc.l */
    if ((rc = sub_09A7DC(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, 0x0009C7D6u);               /* 0x09C7D0 jsr $8a4e2.l */
    if ((rc = Pb_08A4E2(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, 0x0009C7DCu);               /* 0x09C7D6 jsr $8a51c.l */
    if ((rc = Pb_08A51C(m, r)) < 0) {
        return rc;
    }

    wr32(m, r->a[5] - 0x03DAu, 0x0009C7C0u);    /* 0x09C7DC bra.b $9c7b6 -> 0x09C7B6 move.l #$9c7c0, -$3da(a5) */
    r->a[7] += 4u;                              /* 0x09C7BE rts */
    return 0;
}
