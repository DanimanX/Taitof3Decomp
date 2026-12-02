/* ROM 0x0C7B6C: move the effect upward, spawn its trail and notify its parent when it leaves the screen. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA, base SP+0xC) with bit 7 of byte 0 clear gets bytes
 * 0-3 and 0xF cleared; its address goes to SP+4 and its index to SP+8.
 * d0-d2/a0 are saved and restored. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);         /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                          /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 btst #7,(a0) */
            wr8(m, a0, 0u);                    /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);              /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);    /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 adda.w d1,a0 */
        d2 += 1u;                              /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

static uint32_t allocate_effect(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t args = r->a[7] - 12u;

    wr32(m, args + 8u, r->a[5] - 0x60B8u);
    wr16(m, args + 6u, 0x40u);
    wr16(m, args + 4u, 0x2Bu);
    wr32(m, args, 0u);
    r->a[7] = args;
    push_long(m, r, ret);
    h_0174B2(m, r);
    r->a[7] += 12u;
    return rd32(m, args);
}

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

/* ROM 0x0C78B6: allocate the stationary effect triggered by the trail. */
static int spawn_stationary(const f3mem_t *m, f3regs_t *r)
{

    uint32_t sp = r->a[7];
    push_movem(m, r, 0x4103u); /* 0x0C78B6 */
    uint32_t parent = r->a[0] = rd32(m, sp + 0x12u); /* 0x0C78BA */
    uint32_t effect = r->a[6] = allocate_effect(m, r, 0x0C78D6u); /* 0x0C78BE–0x0C78D6 */
    if (!effect) { /* 0x0C78DC–0x0C78EA */
        wr8(m, parent + 0x2u, rd8(m, parent + 0x2u) | 0x20u);
        goto done;
    }

    wr8(m, effect + 0x0u, 0x8Cu); /* 0x0C78EE */
    wr8(m, effect + 0x1u, 0u); /* 0x0C78F2 */
    wr8(m, effect + 0x2u, 0u); /* 0x0C78F8 */
    wr16(m, effect + 0x4u, 0u); /* 0x0C78FE */
    wr16(m, effect + 0x10u, 0u); /* 0x0C7904 */
    wr16(m, effect + 0x12u, 0u); /* 0x0C790A */
    wr16(m, effect + 0x18u, 0x1717u); /* 0x0C7910 */
    wr16(m, effect + 0x16u, 0u); /* 0x0C7916 */
    wr8(m, effect + 0xEu, 0u); /* 0x0C791C */
    wr8(m, effect + 0x1u, rd8(m, effect + 0x1u) | 0x80u); /* 0x0C7922 */
    wr32(m, effect + 0x38u, 0x0C35ACu); /* 0x0C7928 */
    wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C7930 */
    wr16(m, effect + 0x3Cu, 0u); /* 0x0C7936 */
    wr32(m, effect + 0x30u, parent); /* 0x0C793C */
    wr32(m, effect + 0x34u, rd32(m, sp + 0xEu)); /* 0x0C7940 */
    wr8(m, effect + 0x14u, rd8(m, sp + 5u)); /* 0x0C7946 */
    wr8(m, effect + 0x22u, 0u); /* 0x0C794C */
    animate(m, r, 0x0C795Au); /* 0x0C7952–0x0C795A */
    wr32(m, effect + 0x6u, rd32(m, sp + 0xAu)); /* 0x0C795E */
    wr32(m, effect + 0xAu, rd32(m, sp + 6u)); /* 0x0C7964 */
done:
    /* 0x0C796A restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x042694: dispatch the effect command through its ROM descriptor. */
static int dispatch_effect(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x471Fu); /* 0x042694 */

    r->a[6] = rd32(m, sp + 6u); /* 0x042698 */
    uint16_t command = rd16(m, sp + 4u);
    r->d[0] = set_word(r->d[0], command); /* 0x04269C */
    uint32_t descriptor = 0x0426DEu + (uint32_t)((int32_t)(int16_t)command * 8); /* 0x0426A0 */
    r->a[1] = rd32(m, descriptor); /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u); /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u); /* 0x0426AA */
    uint16_t count = rd16(m, sp + 18u); /* 0x0426AE–0x0426B8 */
    uint32_t extra = sp + 20u;
    r->a[2] = extra;
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], 18u + 2u * count); /* 0x0426B2–0x0426C4 */
    for (uint32_t i = count; i > 0; --i) /* 0x0426BA–0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));

    push_long(m, r, r->a[6]); /* 0x0426C8 */
    push_long(m, r, r->a[1]); /* 0x0426CA */
    push_long(m, r, r->d[1]); /* 0x0426CC */
    push_long(m, r, r->d[2]); /* 0x0426CE */
    push_word(m, r, command); /* 0x0426D0 */
    push_long(m, r, 0x0426D6u); /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x0C78B6u || spawn_stationary(m, r) < 0)
        return -1;

    /* 0x0426D6–0x0426DC discard arguments and restore the caller's registers. */
    for (int i = 0; i < 5; ++i)
        r->d[i] = saved.d[i];
    for (int i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;
    return 0;
}

int Bb_0C7B6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0300u); /* 0x0C7B6C */
    uint32_t effect = r->a[6];

    uint32_t parent = r->a[0] = rd32(m, effect + 0x30u); /* 0x0C7B70 */
    if ((int16_t)rd16(m, effect + 0xAu) <= -16) { /* 0x0C7B74–0x0C7B7A */
        wr8(m, parent + 0x2u, rd8(m, parent + 0x2u) | 0x20u); /* 0x0C7B7C */
        wr32(m, effect, 0u); /* 0x0C7B82–0x0C7B84 */
    } else {
        r->d[0] = rd32(m, effect + 0x2Cu); /* 0x0C7B86 */
        wr32(m, effect + 0xAu, rd32(m, effect + 0xAu) - r->d[0]); /* 0x0C7B8A */
        uint8_t timer = (uint8_t)(rd8(m, effect + 0x23u) - 1u);
        wr8(m, effect + 0x23u, timer); /* 0x0C7B8E */
        if (timer & 0x80u) { /* 0x0C7B92 */
            wr8(m, effect + 0x23u, 8u); /* 0x0C7B94 */
            r->d[0] = rd32(m, effect + 0xAu) + 0x13880u; /* 0x0C7B9A–0x0C7B9E */
            push_word(m, r, 0u); 
            push_long(m, r, rd32(m, effect + 6u));
            push_long(m, r, r->d[0]);
            push_long(m, r, effect);
            push_word(m, r, 0x54u); /* 0x0C7BA4–0x0C7BB4 */
            push_long(m, r, 0x0C7BBAu);
            if (dispatch_effect(m, r) < 0)
                return -1;
            r->a[7] += 16u; /* 0x0C7BBA */
        }
        animate(m, r, 0x0C7BC6u); /* 0x0C7BBE–0x0C7BC6 */
    }
    /* 0x0C7BCA restore saved registers and return. */
    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    return 0;
}
