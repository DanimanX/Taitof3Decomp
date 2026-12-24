/* ROM 0x04DE6A: init cyclic animation script (A2+4) to 0x04DE96, toggle A5+0x5E98 and halve signed byte A2+8 when bit 7 clears, then tick/draw via 0x04DEA2 if A5+0x13A5 bit 0 is clear. */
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

int Kk_04DE6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint8_t b;
    int rc;

    wr32(m, a2 - 0x0Cu, 0x0004DE96u);                              /* 0x04DE6A move.l #$4de96,-$c(a2) */
    push_long(m, r, 0x0004DE76u);                                  /* 0x04DE72 jsr $4dad0(pc) */
    rc = helper_04DAD0(m, r);
    if (rc < 0) {
        return rc;
    }

    b = (uint8_t)~rd8(m, a5 + 0x5E98u);                            /* 0x04DE76 not.b $5e98(a5) */
    wr8(m, a5 + 0x5E98u, b);
    if ((b & 0x80u) == 0u) {                                       /* 0x04DE7A bmi.b $4dea2 */
        int8_t s = (int8_t)rd8(m, a2 + 8u);                        /* 0x04DE7C move.b $8(a2),d0 */
        s = (int8_t)(s >> 1);                                      /* 0x04DE80 asr.b #$1,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)s;
        wr8(m, a2 + 8u, (uint8_t)s);                               /* 0x04DE82 move.b d0,$8(a2) ; 0x04DE86 bra.b $4dea2 */
    }

    if ((rd8(m, a5 + 0x13A5u) & 1u) != 0u) {                       /* 0x04DEA2..0x04DEA8 btst.b #0,$13a5(a5) ; beq.b $4dee4 */
        r->a[7] += 4u;                                             /* 0x04DEAA rts */
        return 0;
    }

    r->d[2] = 0u;                                                  /* 0x04DEE4 moveq #0,d2 */
    r->d[3] = 0u;                                                  /* 0x04DEE6 moveq #0,d3 */
    r->d[4] = (uint32_t)rd16(m, a6 + 8u);                          /* 0x04DEE8..0x04DEEA moveq #0,d4 ; move.w $8(a6),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));              /* 0x04DEEE move.w $a(a6),d5 */
    if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                       /* 0x04DEF2..0x04DEF8 btst.b #0,$13a9(a5) ; bne $4dba4 */
        push_long(m, r, 0x0004DF00u);                              /* 0x04DEFC jsr $4daf6(pc) */
        rc = Kk_04DAF6(m, r);
        if (rc < 0) {
            return rc;
        }
    }
    return Kk_04DBA4(m, r);                                    /* 0x04DF00 bra.w $4dba4 */
}
