/* ROM 0x04DDD2: arm stage object handler 0x04DDE0, init anim cursor via 0x04DAD0, then run 0x04DDEC update/draw tail. */
#include "kk_auto.h"

/* ROM 0x04DAD0: init script cursor at A2+4 from A0 and scan forward to end-of-table negative word. */
static int helper_04DAD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0];
    uint32_t a6 = r->a[6];
    uint32_t a1 = a2 + 4u;                                         /* 0x04DAD0 lea.l $4(a2), a1 */
    uint32_t d0 = a0 - a6;                                         /* 0x04DAD4..0x04DAD6 move.l a0, d0 ; sub.l a6, d0 */
    int16_t w;

    r->a[1] = a1;
    wr16(m, a1, (uint16_t)d0);                                     /* 0x04DAD8 move.w d0, (a1) */
    wr8(m, a1 + 4u, rd8(m, a0 + 1u));                              /* 0x04DADA move.b $1(a0), $4(a1) */
    wr8(m, a1 + 5u, 0u);                                           /* 0x04DAE0 clr.b $5(a1) */
    wr16(m, a1 + 2u, 0u);                                          /* 0x04DAE4 clr.w $2(a1) */
    do {
        w = (int16_t)rd16(m, a0);                                  /* 0x04DAE8 tst.w (a0)+ */
        a0 += 2u;
    } while (w >= 0);                                              /* 0x04DAEA bpl.b $4dae8 */
    r->a[0] = a0;
    d0 = a0 - a6;                                                  /* 0x04DAEC..0x04DAEE move.l a0, d0 ; sub.l a6, d0 */
    r->d[0] = d0;
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DAF0 move.w d0, $2(a2) */
    r->a[7] += 4u;                                                 /* 0x04DAF4 rts */
    return 0;
}

int Kk_04DDD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d2, d3;
    uint16_t d7w;
    int32_t vel;
    int rc;

    wr32(m, a2 - 0x0Cu, 0x0004DDE0u);                              /* 0x04DDD2 move.l #$4dde0, -$c(a2) */
    push_long(m, r, 0x0004DDDEu);                                  /* 0x04DDDA jsr $4dad0(pc) */
    rc = helper_04DAD0(m, r);
    if (rc < 0) return rc;

    /* 0x04DDDE bra.b $4ddec */
    r->d[2] = 0u;                                                  /* 0x04DDEC moveq #0, d2 */
    r->d[3] = 0u;                                                  /* 0x04DDEE moveq #0, d3 */
    r->d[4] = (uint32_t)rd16(m, a6 + 8u);                          /* 0x04DDF0..0x04DDF2 moveq #0, d4 ; move.w $8(a6), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));              /* 0x04DDF6 move.w $a(a6), d5 */

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04DDFA..0x04DE00 btst.b #0, $13a9(a5) ; bne.b $4de56 */
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 0x0Au));          /* 0x04DE56 move.w $a(a2), d2 */
        r->d[3] = set_word(r->d[3], rd16(m, a2 + 0x0Eu));          /* 0x04DE5A move.w $e(a2), d3 */
    } else {
        /* 0x04DE02..0x04DE22 update X velocity and position */
        d7w = rd16(m, a2 + 0x12u);
        d7w = (uint16_t)(d7w + (uint16_t)((int16_t)(rd16(m, a2 + 0x16u) - d7w) >> 7));
        wr16(m, a2 + 0x12u, d7w);
        vel = (int32_t)(int16_t)d7w << 8;
        d2 = (uint32_t)(rd32(m, a2 + 0x0Au) + (uint32_t)vel);
        wr32(m, a2 + 0x0Au, d2);
        r->d[2] = (d2 >> 16) | (d2 << 16);

        /* 0x04DE24..0x04DE44 update Y velocity and position */
        d7w = rd16(m, a2 + 0x14u);
        d7w = (uint16_t)(d7w + (uint16_t)((int16_t)(rd16(m, a2 + 0x18u) - d7w) >> 7));
        wr16(m, a2 + 0x14u, d7w);
        vel = (int32_t)(int16_t)d7w << 8;
        r->d[7] = (uint32_t)vel;
        d3 = (uint32_t)(rd32(m, a2 + 0x0Eu) + (uint32_t)vel);
        wr32(m, a2 + 0x0Eu, d3);
        r->d[3] = (d3 >> 16) | (d3 << 16);

        push_long(m, r, 0x0004DE4Au);                              /* 0x04DE46 jsr $4daf6(pc) */
        rc = Kk_04DAF6(m, r);
        if (rc < 0) return rc;
    }

    push_long(m, r, 0x0004DE4Eu);                                  /* 0x04DE4A jsr $4dba4(pc) */
    rc = Kk_04DBA4(m, r);
    if (rc < 0) return rc;

    if ((uint16_t)(r->d[3] & 0xFFFFu) >= 0x0100u) {                /* 0x04DE4E..0x04DE52 cmpi.w #$100, d3 ; bcc.b $4de60 */
        wr32(m, a2 - 0x0Cu, 0x00047AE0u);                          /* 0x04DE60 move.l #$47ae0, -$c(a2) */
    }
    r->pc = rd32(m, r->a[7]);                                      /* the shared routines above set the pc at their own rts */
    r->a[7] += 4u;                                                 /* 0x04DE54/04DE68 rts */
    return 0;
}
