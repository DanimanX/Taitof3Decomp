/* ROM 0x04DDB0: initialize stage script object (A2) with tag 0x1A, clear A2+0x0A/0x0E, copy A4+4/8 to A2+0x12/0x16, and enter 0x04DECA cyclic draw. */
#include "kk_auto.h"

/* ROM 0x04DAD0: init script cursor at A2+4 from A0 and scan forward to end-of-table negative word. */
static int helper_04DAD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0];
    uint32_t a6 = r->a[6];
    uint32_t a1 = a2 + 4u;                                         /* 0x04DAD0 lea.l $4(a2),a1 */
    uint32_t d0 = a0 - a6;                                         /* 0x04DAD4..0x04DAD6 move.l a0,d0 ; sub.l a6,d0 */
    int16_t w;

    r->a[1] = a1;
    wr16(m, a1, (uint16_t)d0);                                     /* 0x04DAD8 move.w d0,(a1) */
    wr8(m, a1 + 4u, rd8(m, a0 + 1u));                              /* 0x04DADA move.b $1(a0),$4(a1) */
    wr8(m, a1 + 5u, 0u);                                           /* 0x04DAE0 clr.b $5(a1) */
    wr16(m, a1 + 2u, 0u);                                          /* 0x04DAE4 clr.w $2(a1) */
    do {
        w = (int16_t)rd16(m, a0);                                  /* 0x04DAE8 tst.w (a0)+ */
        a0 += 2u;
    } while (w >= 0);                                              /* 0x04DAEA bpl.b $4dae8 */
    r->a[0] = a0;
    d0 = a0 - a6;                                                  /* 0x04DAEC..0x04DAEE move.l a0,d0 ; sub.l a6,d0 */
    r->d[0] = d0;
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DAF0 move.w d0,$2(a2) */
    r->a[7] += 4u;                                                 /* 0x04DAF4 rts */
    return 0;
}

int Kk_04DDB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    int rc;

    wr16(m, a2 - 4u, 0x001Au);                                     /* 0x04DDB0 move.w #$1a,-$4(a2) */
    r->a[0] += 8u;                                                 /* 0x04DDB6 lea.l $8(a0),a0 */
    wr32(m, a2 + 0x0Au, 0u);                                       /* 0x04DDBA clr.l $a(a2) */
    wr32(m, a2 + 0x0Eu, 0u);                                       /* 0x04DDBE clr.l $e(a2) */
    wr32(m, a2 + 0x12u, rd32(m, a4 + 4u));                         /* 0x04DDC2 move.l $4(a4),$12(a2) */
    wr32(m, a2 + 0x16u, rd32(m, a4 + 8u));                         /* 0x04DDC8 move.l $8(a4),$16(a2) */

    /* 0x04DDCE bra.w $4deca */
    wr32(m, a2 - 0x0Cu, 0x0004DED8u);                              /* 0x04DECA move.l #$4ded8,-$c(a2) */
    push_long(m, r, 0x0004DED6u);                                  /* 0x04DED2 jsr $4dad0(pc) */
    rc = helper_04DAD0(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[2] = 0u;                                                  /* 0x04DEE4 moveq #0,d2 */
    r->d[3] = 0u;                                                  /* 0x04DEE6 moveq #0,d3 */
    r->d[4] = (uint32_t)rd16(m, a6 + 8u);                          /* 0x04DEE8..0x04DEEA moveq #0,d4 ; move.w $8(a6),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));              /* 0x04DEEE move.w $a(a6),d5 */
    if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                       /* 0x04DEF2..0x04DEF8 btst.b #0,$13a9(a5) ; bne */
        push_long(m, r, 0x0004DF00u);                              /* 0x04DEFC jsr $4daf6(pc) */
        rc = Kk_04DAF6(m, r);
        if (rc < 0) {
            return rc;
        }
    }
    return Kk_04DBA4(m, r);                                    /* 0x04DF00 bra.w $4dba4 */
}
