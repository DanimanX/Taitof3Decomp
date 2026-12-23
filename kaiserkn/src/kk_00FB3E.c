/* ROM 0x00FB3E: start fighter move 0x4F (anim + SFX 0x81, clear velocities) and step it until the
 * 0x0066DE animation yields at 0x006906. */
#include "kk_auto.h"

int Kk_00FB3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x004Fu);                       /* 0x00FB3E, 0x00FB44 */
    for (;;) {
        push_long(m, r, 0x00FB60u);                     /* 0x00FB5C */
        if (Kk_0066D0(m, r) < 0) return -1;
        push_long(m, r, r->d[0]);                       /* 0x00FB60 */
        r->d[0] = set_word(r->d[0], 0x0081u);           /* 0x00FB64 */
        push_long(m, r, 0x00FB6Eu);                     /* 0x00FB68 */
        if (Kk_007C16(m, r) < 0) return -1;
        r->d[0] = rd32(m, r->a[7]);                     /* 0x00FB6E */
        r->a[7] += 4u;
        wr32(m, a2 + 0x34u, 0u);                        /* 0x00FB72..0x00FB7E */
        wr32(m, a2 + 0x38u, 0u);
        wr32(m, a2 + 0x3Cu, 0u);
        wr32(m, a2 + 0x40u, 0u);
        wr16(m, a2 + 0x5Cu, 5u);                        /* 0x00FB82 */
        wr16(m, a2 + 0x62u, 0u);
        wr16(m, a2 + 0x9Au, 0u);
        wr16(m, a2 + 0x10u, 0x000Bu);                   /* 0x00FB90 */
        wr16(m, a2 + 0x54u, 0u);
        push_long(m, r, 0x00FB9Eu);                     /* 0x00FB9A */
        if (Kk_0076F0(m, r) < 0) return -1;

        while (rd16(m, a2 + 0x5Eu) == 0u) {             /* 0x00FB9E */
            uint32_t sp;
            uint16_t side;
            wr32(m, a2 + 0x34u, 0u);                    /* 0x00FBA4 */
            side = rd16(m, a2 + 0x58u);
            if (side == 1u)                             /* 0x00FBA8..0x00FBB8 */
                wr32(m, a2 + 0x34u, (rd8(m, a2 + 0x0Cu) & 1u) ? 0xFFFF6000u : 0x0000A000u);
            else if (side == 2u)                        /* 0x00FBBA..0x00FBC8 */
                wr32(m, a2 + 0x34u, (rd8(m, a2 + 0x0Cu) & 1u) ? 0x0000A000u : 0xFFFF6000u);
            sp = r->a[7];
            push_long(m, r, 0x00FBE0u);                 /* 0x00FBDC */
            if (Kk_0066DE(m, r) < 0) {
                if (r->a[7] != sp - 4u) return -1;
                push_word(m, r, 1u);                    /* 0x006902 */
                push_long(m, r, 0x0000690Au);           /* 0x006906 */
                r->pc = 0x000A86u;
                return 0;
            }
        }

        wr16(m, a2 + 0x5Cu, 0u);                        /* 0x00FBE2 (no capture reaches it yet) */
        wr16(m, a2 + 0x5Eu, 0u);
        {
            uint32_t idx = (uint32_t)(int32_t)(int16_t)(rd16(m, a2 + 0x5Au) - 0x4Eu);
            r->d[1] = set_word(r->d[1], rd8(m, 0x00FC15u + idx));
            r->d[0] = set_word(r->d[0], rd8(m, 0x00FC10u + idx));
        }
        push_long(m, r, 0x00FC06u);                     /* 0x00FC02 */
        if (Kk_0078C0(m, r) < 0) return -1;
        if (r->d[0] & 0x8000u) { r->pc = 0x0000EE56u; return 0; } /* 0x00FC06..0x00FC08 tst.w d0 ; bmi.w $ee56 */
    }
}
