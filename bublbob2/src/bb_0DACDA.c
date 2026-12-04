/* ROM 0x0DACDA: clear the wall-turn state and run the current attack phase. */
#include "bb_auto.h"

/* ROM 0x042694: marshal the dash's effect request (0x54, no extra words). */
static int dispatch_effect(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];

    push_movem(m, r, 0x471Fu); /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u); /* 0x042698 */
    uint16_t command = rd16(m, sp + 4u); /* 0x04269C */
    r->d[0] = set_word(r->d[0], command);
    uint32_t descriptor = 0x0426DEu + command * 8u; /* 0x0426A0 */
    r->a[1] = rd32(m, descriptor); /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u); /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u); /* 0x0426AA */
    r->a[2] = sp + 20u; /* 0x0426AE / 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u); /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu); /* 0x0426B6-0x0426BA */
    /* 0x0426BC-0x0426C4 (no capture reaches it yet, not counted): extra arguments. */

    push_long(m, r, r->a[6]); /* 0x0426C8 */
    push_long(m, r, r->a[1]); /* 0x0426CA */
    push_long(m, r, r->d[1]); /* 0x0426CC */
    push_long(m, r, r->d[2]); /* 0x0426CE */
    push_word(m, r, command); /* 0x0426D0 */
    push_long(m, r, 0x0426D6u); /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x0C78B6u || Bb_0C78B6(m, r) < 0)
        return -1;

    for (int i = 0; i < 5; ++i) /* 0x0426D6-0x0426DC */
        r->d[i] = saved.d[i];
    for (int i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;
    return 0;
}
/* ROM 0x0DAD02: start the attack animation and advance its phase. */
static void start_attack(const f3mem_t *m, uint32_t obj)
{
    wr32(m, obj + 0x26u, 0x0DA7F0u); /* 0x0DAD02 */
    wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DAD0A */
    wr16(m, obj + 0x2Eu, 0u); /* 0x0DAD10 */
    wr8(m, obj + 0x6Eu, (uint8_t)(rd8(m, obj + 0x6Eu) + 1u)); /* 0x0DAD14 */
}

/* 0x0DAD1A-0x0DAD40: wait for the launch flag, then record horizontal speed. */
static void start_dash(const f3mem_t *m, f3regs_t *r, uint32_t obj)
{
    if (!(rd8(m, obj + 2u) & 0x80u)) /* 0x0DAD1A-0x0DAD20 */
        return;

    wr8(m, obj + 0x6Eu, (uint8_t)(rd8(m, obj + 0x6Eu) + 1u)); /* 0x0DAD22 */
    wr32(m, obj + 0x26u, 0x0DA7FCu); /* 0x0DAD26 */
    wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DAD2E */
    wr16(m, obj + 0x2Eu, 0u); /* 0x0DAD34 */
    r->d[0] = r->d[5] << 1; /* 0x0DAD38-0x0DAD3A */
    wr32(m, obj + 0x70u, r->d[0]); /* 0x0DAD3C */
}

/* 0x0DAD42-0x0DADF4: move, decelerate and emit the trailing effect. */
static int dash(const f3mem_t *m, f3regs_t *r, uint32_t obj)
{
    if (rd8(m, obj + 1u) & 2u) { /* 0x0DAD42-0x0DAD48 */
        wr8(m, obj + 0x66u, rd8(m, obj + 0x66u) ^ 1u); /* 0x0DAD4A */
        wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) | 2u); /* 0x0DAD50 */
        wr8(m, obj + 0x6Eu, 0u); /* 0x0DAD56 */
        push_long(m, r, obj); /* 0x0DAD5A */
        push_word(m, r, 1u); /* 0x0DAD5C */
        push_long(m, r, 0x0DAD66u); /* 0x0DAD60 */
        if (Bb_01B308(m, r) < 0)
            return -1;
        r->a[7] += 6u; /* 0x0DAD66 */
        wr8(m, obj + 0x6Cu, (rd8(m, obj + 0x6Du) & 1u) ? 0u : 1u); /* 0x0DAD6A-0x0DAD80 */
        return 0;
    }

    uint32_t speed = rd32(m, obj + 0x70u); /* 0x0DAD82 */
    r->d[0] = rd8(m, obj + 0x66u) ? 0u - speed : speed; /* 0x0DAD86-0x0DAD8C */
    wr32(m, obj + 6u, rd32(m, obj + 6u) + r->d[0]); /* 0x0DAD8E */
    if (speed & 0x80000000u) { /* 0x0DAD92-0x0DAD96 */
        wr8(m, obj + 0x6Eu, (uint8_t)(rd8(m, obj + 0x6Eu) + 1u)); /* 0x0DAD98 */
        wr32(m, obj + 0x70u, 0u); /* 0x0DAD9C */
        wr8(m, obj + 0x6Fu, 0x20u); /* 0x0DADA0 */
        wr32(m, obj + 0x26u, 0x0DA7FCu); /* 0x0DADA6 */
        wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DADAE */
        wr16(m, obj + 0x2Eu, 0u); /* 0x0DADB4 */
        return 0;
    }

    if ((int32_t)speed <= 0x18000) { /* 0x0DADBA-0x0DADC2 */
        uint32_t timer_addr = r->a[5] + 0x6F2Au;
        uint8_t timer = (uint8_t)(rd8(m, timer_addr) - 1u); /* 0x0DADC4 */
        wr8(m, timer_addr, timer);
        if (timer & 0x80u) { /* 0x0DADC8 */
            wr8(m, timer_addr, 8u); /* 0x0DADCA */
            push_word(m, r, 0u); /* 0x0DADD0 */
            push_long(m, r, rd32(m, obj + 6u)); /* 0x0DADD4 */
            push_long(m, r, rd32(m, obj + 0xAu)); /* 0x0DADD8 */
            push_long(m, r, obj); /* 0x0DADDC */
            push_word(m, r, 0x54u); /* 0x0DADDE */
            push_long(m, r, 0x0DADE8u); /* 0x0DADE2 */
            if (dispatch_effect(m, r) < 0)
                return -1;
            r->a[7] += 0x10u; /* 0x0DADE8 */
        }
    }
    wr32(m, obj + 0x70u, rd32(m, obj + 0x70u) - 0x800u); /* 0x0DADEC */
    return 0;
}

/* 0x0DADF6-0x0DAE22: expire the recovery timer and queue a jump. */
static void recover(const f3mem_t *m, uint32_t obj, uint32_t handler)
{
    if (handler == 0x0DADF6u) {
        uint8_t timer = (uint8_t)(rd8(m, obj + 0x6Fu) - 1u); /* 0x0DADF6 */
        wr8(m, obj + 0x6Fu, timer);
        if (!(timer & 0x80u)) /* 0x0DADFA */
            return;
    }
    wr8(m, obj + 0x6Eu, 0u); /* 0x0DADFC */
    uint8_t flags = rd8(m, obj + 0x6Du) | 6u; /* 0x0DAE00-0x0DAE06 */
    wr8(m, obj + 0x6Du, flags);
    wr8(m, obj + 0x6Cu, (flags & 1u) ? 0u : 1u); /* 0x0DAE0C-0x0DAE1C */
}

int Bb_0DACDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    wr8(m, obj + 0x64u, 0u); /* 0x0DACDA */
    r->d[0] = rd8(m, obj + 0x6Eu); /* 0x0DACDE-0x0DACE0 */
    uint32_t handler = rd32(m, 0x0DACEEu + r->d[0] * 4u); /* 0x0DACE4 */
    push_long(m, r, 0x0DACEAu);
    switch (handler) {
    case 0x0DAD02u:
        start_attack(m, obj); /* 0x0DAD02-0x0DAD18 */
        break;
    case 0x0DAD1Au:
        start_dash(m, r, obj);
        break;
    case 0x0DAD42u:
        if (dash(m, r, obj) < 0)
            return -1;
        break;
    case 0x0DADF6u:
    case 0x0DADFCu:
        recover(m, obj, handler);
        break;
    default:
        return -1;
    }
    r->a[7] += 4u; /* 0x0DAD18 / 0x0DAD40 / 0x0DADF4 / 0x0DAE22 */
    r->a[7] += 4u; /* 0x0DACEA nop / 0x0DACEC rts */
    return 0;
}
