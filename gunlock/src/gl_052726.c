/* ROM 0x052726: cooperative task that finds boss slot type 0x12 in 0x413008..,
 * waits for its active flags/parts, and periodically spawns effect waves via
 * 0x03A3B8 while yielding each frame via 0x0014F2 until destroyed (0x0016D0). */
#include "gl_auto.h"

/* 0x03A3B8: allocate and initialize a 0x180-byte effect slot */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t nb;

    push_long(m, r, r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x6209u);
    wr8(m, a5 + 0x6209u, nb);
    if ((nb & 0x80u) != 0u) {
        a1 = 0x00418A08u;
        d7 = 0x2Fu;
        for (;;) {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u)
                goto alloc;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        a1 = 0x00414208u;
        d7 = 0x2Fu;
        for (;;) {
            if (rd16(m, a1) == 0u)
                goto alloc;
            a1 += 0x180u;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    }

    /* 0x03A3D6/0x03A3F4 (no capture reaches it yet, not counted) */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;

alloc:
    wr16(m, a1, (uint16_t)r->d[3]);
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu
                            + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u));
    wr32(m, a1 + 8u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;
    return 0;
}

/* 0x0016D0: release the current task and resume the scheduler */
static int finish_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x413000u);
    wr16(m, r->a[6] - 2u, 0u);
    for (;;) {
        r->a[6] += 0x1FEu;
        if (r->a[6] >= 0x413000u) {
            r->a[7] = rd32(m, 0x413004u);
            break;
        }
        /* 0x0014B6..0x0014F0 (no capture reaches it yet, not counted) */
        uint16_t status = rd16(m, r->a[6]);
        r->a[6] += 2u;
        r->d[1] = set_word(r->d[1], status);
        if ((status & 0x8000u) == 0u)
            continue;
        return -1;
    }
    r->sr &= 0xF0FFu;
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;
    r->a[7] += 4u;
    return 0;
}

int Gl_052726(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = 0x00413008u;
    uint16_t d0w, d1w, d2w;

    /* 0x052726..052738 */
    r->a[4] = a4;
    d0w = 3u;
    r->d[0] = 3u;
    for (;;) {
        if (rd16(m, a4) == 0x12u)
            break;
        a4 += 0x300u;
        r->a[4] = a4;
        d0w = (uint16_t)(d0w - 1u);
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            push_long(m, r, 0x00052742u);       /* 0x05273C jsr $16d0.l */
            return finish_task(m, r);
        }
    }

    /* 0x052742..052774 */
    for (;;) {
        push_word(m, r, 1u);                    /* 0x052742 move.w #$1, -(a7) */
        push_long(m, r, 0x0005274Cu);           /* 0x052746 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x0005274Cu)
            return 0;
        r->a[7] += 2u;                          /* 0x05274C addq.l #$2, a7 */

        a4 = r->a[4];
        a5 = r->a[5];
        if (rd8(m, a4 + 0x64u) != 0u || (int16_t)rd16(m, a4 + 0x6Cu) < 0) {
            push_long(m, r, 0x00052742u);
            return finish_task(m, r);
        }
        if (rd8(m, a4 + 0xDFu) != 0u && rd8(m, a4 + 0xFFu) != 0u &&
            rd8(m, a4 + 0x1D5u) == 0x0Fu && rd8(m, a4 + 0x1F5u) == 0x0Fu)
            break;
    }

    /* 0x052776 */
    for (;;) {
        for (;;) {
            push_word(m, r, 1u);                /* 0x052776 move.w #$1, -(a7) */
            push_long(m, r, 0x00052780u);       /* 0x05277A jsr $14f2.l */
            if (Gl_0014F2(m, r) < 0)
                return -1;
            if (r->pc != 0x00052780u)
                return 0;
            r->a[7] += 2u;                      /* 0x052780 addq.l #$2, a7 */

            a4 = r->a[4];
            a5 = r->a[5];
            if (rd8(m, a4 + 0x64u) != 0u || (int16_t)rd16(m, a4 + 0x6Cu) < 0) {
                push_long(m, r, 0x00052742u);
                return finish_task(m, r);
            }
            if ((int32_t)rd32(m, a4 + 0x0Cu) >= (int32_t)0xFFFF0000u)
                break;
        }

        /* 0x052798 moveq #$0, d2 */
        r->d[2] = 0u;
        for (;;) {
            /* 0x05279A..0527B6 */
            d0w = (uint16_t)((uint16_t)(rd16(m, a5 - 0x5CF0u) + 2u) >> 3) + 1u;
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], 0u);
            r->d[3] = 6u;
            r->d[4] = ((uint16_t)r->d[2] == 0u) ? 0x00004000u : 0x00014000u;

            for (;;) {
                d0w = (uint16_t)((uint16_t)r->d[0] - 1u); /* 0x0527B8 subq.w #$1, d0 ; bmi.b $527fe */
                r->d[0] = set_word(r->d[0], d0w);
                if ((int16_t)d0w < 0)
                    break;

                for (;;) {
                    d1w = (uint16_t)((uint16_t)r->d[1] - 1u); /* 0x0527BC subq.w #$1, d1 ; bmi.b $527ce */
                    r->d[1] = set_word(r->d[1], d1w);
                    if ((int16_t)d1w < 0)
                        break;
                    push_word(m, r, 1u);
                    push_long(m, r, 0x000527CAu);
                    if (Gl_0014F2(m, r) < 0)
                        return -1;
                    if (r->pc != 0x000527CAu)
                        return 0;
                    r->a[7] += 2u;
                }

                a4 = r->a[4];
                a5 = r->a[5];
                if (rd8(m, a4 + 0x64u) != 0u || (int16_t)rd16(m, a4 + 0x6Cu) < 0) {
                    push_long(m, r, 0x00052742u);
                    return finish_task(m, r);
                }

                /* 0x0527DE..0527EA */
                d1w = (uint16_t)((uint16_t)(0u - (rd16(m, a5 - 0x5CF0u) >> 1)) + 0x0030u);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000527F0u);
                if (sub_03A3B8(m, r) < 0)
                    return -1;

                /* 0x0527F0..0527FC */
                push_word(m, r, 1u);
                push_long(m, r, 0x000527FAu);
                if (Gl_0014F2(m, r) < 0)
                    return -1;
                if (r->pc != 0x000527FAu)
                    return 0;
                r->a[7] += 2u;
            }

            /* 0x0527FE..05281A */
            d0w = (uint16_t)((uint16_t)(0u - (uint16_t)(rd16(m, a5 - 0x5CF0u) << 1)) + 0x005Au);
            r->d[0] = set_word(r->d[0], d0w);
            for (;;) {
                d0w = (uint16_t)((uint16_t)r->d[0] - 1u);
                r->d[0] = set_word(r->d[0], d0w);
                if ((int16_t)d0w < 0)
                    break;
                push_word(m, r, 1u);
                push_long(m, r, 0x00052818u);
                if (Gl_0014F2(m, r) < 0)
                    return -1;
                if (r->pc != 0x00052818u)
                    return 0;
                r->a[7] += 2u;
            }

            /* 0x05281C..052822 */
            d2w = (uint16_t)((uint16_t)r->d[2] + 1u);
            r->d[2] = set_word(r->d[2], d2w);
            if (d2w >= 2u)
                break;
        }

        /* 0x052826..052848 */
        d0w = rd16(m, a5 - 0x5CF0u);
        d1w = d0w;
        d0w = (uint16_t)(0u - (uint16_t)((d0w << 1) + d1w)) + 0x008Cu;
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        for (;;) {
            d0w = (uint16_t)((uint16_t)r->d[0] - 1u);
            r->d[0] = set_word(r->d[0], d0w);
            if ((int16_t)d0w < 0)
                break;
            push_word(m, r, 1u);
            push_long(m, r, 0x00052846u);
            if (Gl_0014F2(m, r) < 0)
                return -1;
            if (r->pc != 0x00052846u)
                return 0;
            r->a[7] += 2u;
        }
    }
}
