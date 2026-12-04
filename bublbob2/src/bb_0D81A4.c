/* ROM 0x0D81A4: tick the attack delay, emit an effect every eight ticks,
 * and advance the attack when the delay expires. */
#include "bb_auto.h"

/* ROM 0x042694: dispatch effect type 2 with no additional word arguments. */
static int dispatch_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    f3regs_t saved = *r;
    push_movem(m, r, 0x471Fu);                                    /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                                   /* 0x042698 */
    uint16_t type = rd16(m, sp + 4u);                             /* 0x04269C */
    r->d[0] = set_word(r->d[0], type);
    r->a[0] = 0x0426DEu + (uint32_t)((int16_t)type * 8);           /* 0x0426A0 */
    r->a[1] = rd32(m, r->a[0]);                                   /* 0x0426A4 */
    r->a[0] += 4u;
    r->d[1] = rd32(m, sp + 14u);                                  /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                                  /* 0x0426AA */
    r->a[2] = sp + 20u;                                           /* 0x0426AE-0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u);
    uint16_t extra = rd16(m, sp + 18u);
    r->d[3] = set_word(r->d[3], (uint16_t)(extra - 1u));           /* 0x0426B8 */
    if (extra != 0u || rd32(m, r->a[0]) != 0x0C6D50u)
        return -1;                                               /* 0x0426BA / 0x0426D2 */

    push_long(m, r, r->a[6]);                                     /* 0x0426C8 */
    push_long(m, r, r->a[1]);                                     /* 0x0426CA */
    push_long(m, r, r->d[1]);                                     /* 0x0426CC */
    push_long(m, r, r->d[2]);                                     /* 0x0426CE */
    push_word(m, r, type);                                        /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                                   /* 0x0426D2 */
    if (Bb_0C6D50(m, r) < 0)
        return -1;

    for (unsigned i = 0; i < 5; ++i)                             /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                                            /* 0x0426DC */
    return 0;
}

static int spawn_attack_effect(const f3mem_t *m, f3regs_t *r, uint32_t return_pc)
{
    uint32_t actor = r->a[6];
    push_word(m, r, 0u);                                         /* 0x0D81C2 / 0x0D81FE */
    push_long(m, r, rd32(m, actor + 6u));                         /* 0x0D81C6 / 0x0D8202 */
    push_long(m, r, rd32(m, actor + 0xAu));                       /* 0x0D81CA / 0x0D8206 */
    push_long(m, r, actor);                                      /* 0x0D81CE / 0x0D820A */
    push_word(m, r, 2u);                                         /* 0x0D81D0 / 0x0D820C */
    push_long(m, r, return_pc);                                  /* 0x0D81D4 / 0x0D8210 */
    if (dispatch_effect(m, r) < 0)
        return -1;
    r->a[7] += 16u;                                              /* 0x0D81DA / 0x0D8216 */
    return 0;
}

int Bb_0D81A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    uint8_t timer = (uint8_t)(rd8(m, actor + 0x6Fu) - 1u);         /* 0x0D81A4 */
    wr8(m, actor + 0x6Fu, timer);
    if (timer & 0x80u) {                                         /* 0x0D81A8 */
        wr8(m, actor + 0x6Fu, 0x60u);                            /* 0x0D81AA */
        wr8(m, actor + 0x6Eu, (uint8_t)(rd8(m, actor + 0x6Eu) + 1u)); /* 0x0D81B0 */
    } else {
        r->d[0] = timer & 7u;                                    /* 0x0D81B6-0x0D81BC */
        if (r->d[0] == 0u && spawn_attack_effect(m, r, 0x0D81DAu) < 0) /* 0x0D81C0-0x0D81DA */
            return -1;
    }
    r->a[7] += 4u;                                                /* 0x0D81DE */
    return 0;
}
