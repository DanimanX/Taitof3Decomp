/* ROM 0x037B62: CPU AI fighter task entry: pop A2, init AI via Kk_02A522, install callbacks, yield in 0x02A596/0x02A8A2, then dispatch action table at 0x037BF4. */
#include "kk_auto.h"

/* ROM 0x02A596: wait a frame via 0x02A8A2 (yields at 0x000A86) until A5+0x13A2 is non-zero. */
static int sKk_02A596(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002A59Au);                                  /* 0x02A596 jsr $2a8a2(pc) */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_037B62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;

    switch (r->pc) {
    case 0x037B62u: goto L_037B62;
    case 0x037B94u: goto L_037B94;
    case 0x037B98u: a2 = r->a[2]; goto L_037B98;
    default: return -1;
    }

L_037B62:
    a2 = rd32(m, r->a[7]);                                         /* 0x037B62 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[2] = a2;

    push_long(m, r, 0x00037B6Au);                                  /* 0x037B64 jsr $2a522.l */
    if (Kk_02A522(m, r) < 0)
        return -1;

    a2 = r->a[2];
    wr32(m, a2 + 0x100u, 0x00038128u);                             /* 0x037B6A move.l #$38128, $100(a2) */
    wr32(m, a2 + 0x104u, 0x000380E2u);                             /* 0x037B72 move.l #$380e2, $104(a2) */
    wr32(m, a2 + 0x108u, 0x00037F58u);                             /* 0x037B7A move.l #$37f58, $108(a2) */
    wr32(m, a2 + 0x10Cu, 0x00037F58u);                             /* 0x037B82 move.l #$37f58, $10c(a2) */
    wr16(m, a2 + 0x11Eu, 0u);                                      /* 0x037B8A clr.w $11e(a2) */

    push_long(m, r, 0x00037B94u);                                  /* 0x037B8E jsr $2a596.l */
    return sKk_02A596(m, r);

L_037B94:
    /* 0x037B94..0x037BF2 (resume point after 0x02A596 returns) */
    a2 = r->a[2];
    wr32(m, a2 + 0x120u, r->a[7]);                                 /* 0x037B94 move.l a7, $120(a2) */
L_037B98:
    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x037B98 movea.l $120(a2), a7 */
    push_long(m, r, 0x00037BA0u);                                  /* 0x037B9C jsr $38128(pc) */
    if (Kk_038128(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x037BA0 beq.w $382f8 (Kk_038128 sets d0=0 on match) */
        r->pc = 0x000382F8u;
        return 0;
    }
    if ((r->d[6] & 0x00001000u) != 0u) {                           /* 0x037BA4..0x037BA8 btst #$c, d6 ; bne.w $38028 */
        r->pc = 0x00038028u;
        return 0;
    }
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                /* 0x037BAC move.b #$ff, $67(a2) */
    push_long(m, r, 0x00037BB8u);                                  /* 0x037BB2 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x037BB8 beq.b $37bc0 */
        push_long(m, r, 0x00037BC0u);                              /* 0x037BBA jsr $2a770.l */
        if (Kk_02A770(m, r) < 0)
            return -1;
    }
    push_long(m, r, 0x00037BC4u);                                  /* 0x037BC0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    {
        uint32_t a5 = r->a[5];
        uint16_t d0w = (uint16_t)(r->d[0] & 0x00FFu);              /* 0x037BC4 andi.w #$ff, d0 */
        uint32_t a0 = 0x00037BF4u;                                 /* 0x037BC8 lea.l $37bf4(pc), a0 */
        int16_t d1s = (int16_t)rd16(m, a5 + 0x13BEu);              /* 0x037BCC move.w $13be(a5), d1 */
        uint16_t d1w = (uint16_t)((d1s >> 3) & 3);                 /* 0x037BD0..0x037BD2 asr.w #3,d1 ; andi.w #3,d1 */
        uint16_t d4w = rd16(m, a5 + 0x13BCu);                      /* 0x037BD6 move.w $13bc(a5), d4 */
        d4w = (uint16_t)(d4w + d4w);                               /* 0x037BDA add.w d4, d4 */
        d4w = (uint16_t)(d4w + d4w);                               /* 0x037BDC add.w d4, d4 */
        d1w = (uint16_t)(d1w + d4w);                               /* 0x037BDE add.w d4, d1 */
        d1w = (uint16_t)(d1w + d1w);                               /* 0x037BE0 add.w d1, d1 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        for (;;) {
            uint16_t wt = rd16(m, (uint32_t)((int32_t)a0 + (int32_t)(int16_t)d1w)); /* 0x037BE2 sub.w (a0,d1.w), d0 */
            int borrow = (d0w < wt);
            d0w = (uint16_t)(d0w - wt);
            if (borrow)                                            /* 0x037BE6 bcs.b $37bee */
                break;
            a0 += 0x24u;                                           /* 0x037BE8 lea.l $24(a0), a0 */
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        r->a[0] = rd32(m, a0 + 0x20u);                             /* 0x037BEE movea.l $20(a0), a0 */
        r->pc = r->a[0];                                           /* 0x037BF2 jmp (a0) */
        return 0;
    }
}
