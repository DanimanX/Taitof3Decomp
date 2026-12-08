/* ROM 0x042CB2: advance the six-step spread of a shot fan: for a level below
 * 6 it re-derives the X/Y deltas at A4+0x74/+0x78 from the sine/cosine tables
 * (0x9F76/0x9EF6) times 2*(level+1); at level 6 it reloads both deltas from the
 * long-pair table at 0x42CFC. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0 = sign-extended word from the sine table at 0x9F76, index
 * = low byte of D0. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009F76u;                        /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)      /* 0x009E52..0x009E5C */
              rd16(m, r->a[0] + 2u * (r->d[0] & 0xFFu));
    r->a[7] += 4u;                              /* 0x009E5C rts */
}

/* ROM 0x009E4E: same as 0x009E5E but from the cosine table at 0x9EF6. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009EF6u;                        /* 0x009E4E lea.l $9ef6(pc),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)      /* 0x009E42..0x009E4C */
              rd16(m, r->a[0] + 2u * (r->d[0] & 0xFFu));
    r->a[7] += 4u;                              /* 0x009E4C rts */
}

int Gl_042CB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d1 = rd16(m, a4 + 0x70u);          /* 0x042CB2 move.w $70(a4),d1 */
    int32_t  idx;

    r->d[1] = set_word(r->d[1], d1);

    /* 0x042CB6 cmpi.w #$6,d1 ; 0x042CBA bge.b $42ce6 */
    if ((int16_t)d1 >= 6) {
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x68u)); /* 0x042CE6 move.w $68(a4),d0 */
        idx = (int32_t)(int16_t)(uint16_t)r->d[0];
        wr32(m, a4 + 0x74u, rd32(m, 0x042CFCu + 8u * (uint32_t)idx)); /* 0x042CEA */
        wr32(m, a4 + 0x78u, rd32(m, 0x042D00u + 8u * (uint32_t)idx)); /* 0x042CF2 */
        r->a[7] += 4u;                          /* 0x042CFA rts */
        return 0;
    }

    d1 = (uint16_t)(d1 + 1u);                   /* 0x042CBC addq.w #$1,d1 */
    r->d[1] = set_word(r->d[1], d1);
    d1 = (uint16_t)(d1 + d1);                   /* 0x042CBE add.w d1,d1 */
    r->d[1] = set_word(r->d[1], d1);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u); /* 0x042CC0 move.b $41(a4),d0 */
    push_long(m, r, 0x042CCAu);                 /* 0x042CC4 jsr $9e5e.l */
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d1); /* 0x042CCA muls.w d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6); /* 0x042CCC asr.l #$6,d0 */
    wr32(m, a4 + 0x74u, r->d[0]);               /* 0x042CCE move.l d0,$74(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u); /* 0x042CD2 move.b $41(a4),d0 */
    push_long(m, r, 0x042CDCu);                 /* 0x042CD6 jsr $9e4e.l */
    sGl_009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d1); /* 0x042CDC muls.w d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6); /* 0x042CDE asr.l #$6,d0 */
    wr32(m, a4 + 0x78u, r->d[0]);               /* 0x042CE0 move.l d0,$78(a4) */

    r->a[7] += 4u;                              /* 0x042CE4 rts */
    return 0;
}
