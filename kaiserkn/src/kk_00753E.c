/* ROM 0x00753E: check command motion input sequence on fighter A2 and trigger move 0x42 when matched. */
#include "kk_auto.h"

/* ROM 0x007408: compare high nibbles of A2+0x66 and A2+0x67 (bits 6..4), returning non-zero in D0.w if changed. */
static int sub_007408(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w = (uint16_t)((rd8(m, a2 + 0x66u) >> 4) & 7u);    /* 0x007408..0x007414 */
    uint16_t d1w = (uint16_t)((rd8(m, a2 + 0x67u) >> 4) & 7u);    /* 0x00740C..0x007418 */

    d0w ^= d1w;                                                    /* 0x00741C eor.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->a[7] += 4u;                                                 /* 0x00741E rts */
    return 0;
}

int Kk_00753E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00007542u);                                  /* 0x00753E jsr $7408(pc) */
    sub_007408(m, r);
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x007542 beq.b $752a */
        r->a[7] += 4u;                                             /* 0x00752A rts */
        return 0;
    }

    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0];         /* 0x007544 move.w d0,d7 */
    r->a[0] = 0x00007534u;                                         /* 0x007546 lea.l $7534(pc),a0 */
    r->a[1] = 0x00007539u;                                         /* 0x00754A lea.l $7539(pc),a1 */
    push_long(m, r, 0x00007552u);                                  /* 0x00754E jsr $7802(pc) */
    Kk_007802(m, r);
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x007552..0x007554 tst.w d0 ; bmi.b $752a */
        r->a[7] += 4u;                                             /* 0x00752A rts */
        return 0;
    }

    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));           /* 0x007556 bset.b #$5,$1(a2) */
    wr16(m, a2 + 0x58u, 0x0042u);                                  /* 0x00755C move.w #$42,$58(a2) */
    r->a[7] += 4u;                                                 /* 0x007562 rts */
    return 0;
}
