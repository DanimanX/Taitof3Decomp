/* ROM 0x031EE4: Advance a positive-X, positive-Y beam trail sprite and process remaining slots. */
#include "gl_auto.h"

int Gl_031EE4(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint32_t slot = r->a[3], frame = r->a[6];
        r->a[0] -= 8u;                                  /* 0x031EE4 */
        wr16(m, r->a[0], 0x10u | rd8(m, r->a[4] + 0x51u)); /* 0x031EE6..0x031EEC */
        for (unsigned axis = 0; axis < 2; ++axis) {
            uint32_t pos = slot + 4u + 4u * axis;
            int16_t step = rd16(m, frame + 2u + 2u * axis); /* 0x031EEE, 0x031F10 */
            uint32_t value = (uint32_t)(int32_t)step << 8;  /* 0x031EF2..0x031EF4, 0x031F14..0x031F16 */
            value += rd32(m, pos) + rd32(m, pos + 12u);    /* 0x031EF6..0x031EFA, 0x031F18..0x031F1C */
            wr32(m, pos, value);                            /* 0x031EFE, 0x031F20 */
            if (!axis) value -= r->d[6];                    /* 0x031F02 */
            int16_t scale = rd16(m, slot + 12u);
            if (!scale) return -1;
            int64_t q = (int64_t)(int32_t)value / scale;    /* 0x031F04, 0x031F24 */
            if (q >= -32768 && q <= 32767) value = (uint32_t)q;
            value = (value - r->d[1]) & 0xFFFu;             /* 0x031F08..0x031F0A, 0x031F28..0x031F2A */
            wr16(m, r->a[0] -= 2u, value);                  /* 0x031F0E, 0x031F2E */
        }
        wr16(m, r->a[0] -= 2u, rd8(m, slot + 15u));      /* 0x031F30..0x031F36 */
        r->d[0] = (uint16_t)(rd16(m, frame) + r->d[5]); /* 0x031F38, 0x031F3A */
        wr16(m, r->a[0] -= 2u, r->d[0]);                /* 0x031F3C */
        r->a[6] += 6u;                                   /* 0x031F3E */
        wr32(m, slot, r->a[6]);                          /* 0x031F40 */
        if (rd16(m, r->a[6]) & 0x8000u)                 /* 0x031F42, 0x031F44 */
            wr32(m, slot, 0);                            /* 0x031F46 */
        for (;;) {
            r->a[3] += 24u;                              /* 0x031F48 */
            uint16_t count = r->d[7] - 1u;               /* 0x031F4C */
            r->d[7] = set_word(r->d[7], count);
            if (count == 0xFFFFu) {
                r->a[6] = rd32(m, r->a[7]);              /* 0x031F50 */
                r->pc = rd32(m, r->a[7] + 4u) & 0xFFFFFFu;
                r->a[7] += 8u;                           /* 0x031F52 */
                return 0;
            }
            r->d[0] = rd32(m, r->a[3]);                  /* 0x031EAE */
            if (!r->d[0]) continue;                      /* 0x031EB0 */
            r->a[6] = r->d[0];                           /* 0x031EB4 */
            if (r->a[0] > r->a[1]) break;                /* 0x031EB6, 0x031EB8 */
        }
        unsigned offset = rd8(m, r->a[3] + 15u) << 6;   /* 0x031EBC..0x031EC2 */
        r->d[1] = rd16(m, r->a[2] + offset + 2u);        /* 0x031EC4 */
        r->d[0] = rd8(m, r->a[3] + 14u);                 /* 0x031EC8, 0x031ECA */
        switch (r->d[0]) {                               /* 0x031ECE */
        case 0: break;
        case 1: return Gl_031F54(m, r);
        case 2: return Gl_031FC8(m, r);
        case 3: return Gl_03203C(m, r);
        default: return -1;
        }
    }
}
