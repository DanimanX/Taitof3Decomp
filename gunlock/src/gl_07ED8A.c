/* ROM 0x07ED8A: Initialize stage boss laser phase 1 timer and run initial countdown frame. */
#include "gl_auto.h"

/* 0x0B562A (no capture reaches it yet, not counted). */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }
    return -1;
}

int Gl_07ED8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w;

    wr32(m, a4 + 0x04u, 0x0007EDA8u);              /* 0x07ED8A move.l #$7eda8, $4(a4) */
    wr16(m, a4 + 0x100u, 0x0080u);                 /* 0x07ED92 move.w #$80, $100(a4) */
    wr8(m, a4 + 0x96u, 0u);                        /* 0x07ED98 sf.b $96(a4) */
    if (rd8(m, a4 + 0x10Cu) != 0u) {               /* 0x07ED9C tst.b $10c(a4); beq.b $7eda8 */
        /* 0x07EDA2 (no capture reaches it yet, not counted) */
        wr16(m, a4 + 0x100u, 0x0050u);
    }

    d0w = (uint16_t)(rd16(m, a4 + 0x100u) - 1u);   /* 0x07EDA8 subq.w #$1, $100(a4) */
    wr16(m, a4 + 0x100u, d0w);
    if ((int16_t)d0w < 0) {                        /* 0x07EDAC bpl.b $7edd6 */
        /* 0x07EDAE (no capture reaches it yet, not counted) */
        return -1;
    }

    d0w = rd16(m, a4 + 0x100u);                    /* 0x07EDD6 move.w $100(a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                               /* 0x07EDDA bne.w $7ee8a */
        /* 0x07EDDE (no capture reaches it yet, not counted) */
        if (rd8(m, a4 + 0x96u) != 0u) {
            return Gl_08076E(m, r);
        }
        r->a[3] = (rd8(m, a4 + 0x10Cu) != 0u) ? 0x0007EE4Au : 0x0007EE2Au;
        {
            static const uint32_t d6_list[4] = { 10u, 11u, 9u, 12u };
            static const uint32_t ret_list[4] = { 0x07EDFCu, 0x07EE06u, 0x07EE10u, 0x07EE1Au };
            for (int i = 0; i < 4; i++) {
                r->d[6] = d6_list[i];
                r->a[2] = r->a[3] + (uint32_t)(i * 8);
                push_long(m, r, ret_list[i]);
                if (Gl_08309A(m, r) < 0) return -1;
            }
        }
        push_word(m, r, 0x20u);
        push_long(m, r, 0x0007EE24u);
        if (sub_0B562A(m, r) < 0) return -1;
        r->a[7] += 2u;
        return Gl_08076E(m, r);
    }

    if ((int16_t)d0w > 0x0040) {                   /* 0x07EE8A cmpi.w #$40, d0; bgt.w $8076e */
        return Gl_08076E(m, r);
    }

    /* 0x07EE92 (no capture reaches it yet, not counted) */
    if ((int16_t)d0w >= 0x0040) {
        r->d[7] = 3u;
        r->a[3] = a4 + 0x260u;
        push_long(m, r, 0x0007EEA2u);
        if (Gl_083012(m, r) < 0) return -1;
        return Gl_08076E(m, r);
    }
    if (rd8(m, a4 + 0x96u) != 0u) {
        return Gl_08076E(m, r);
    }
    if (d0w == 1u) {
        push_word(m, r, 0x4Fu);
        push_long(m, r, 0x0007EEBEu);
        if (Gl_0B57D2(m, r) < 0) return -1;
        r->a[7] += 2u;
    }
    {
        static const uint32_t d6_list[4] = { 9u, 10u, 11u, 12u };
        static const uint32_t ret_list[4] = { 0x07EECAu, 0x07EED4u, 0x07EEDEu, 0x07EEE8u };
        for (int i = 0; i < 4; i++) {
            r->a[3] = a4 + 0x260u + (uint32_t)(i * 4);
            r->d[6] = d6_list[i];
            push_long(m, r, ret_list[i]);
            if (Gl_083042(m, r) < 0) return -1;
        }
    }
    return Gl_08076E(m, r);
}
