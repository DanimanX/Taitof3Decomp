/* ROM 0x097418: bit-bang 10 bytes from stack arg via bit 0 and bit 1 of A5+0x30AE */
#include "kk_auto.h"

int Kk_097418(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1;
    uint32_t d0, d1;
    uint32_t flag_addr = a5 + 0x30AEu;

    /* 0x097418  lea.l $30ae(a5), a0 */
    a0 = flag_addr;
    /* 0x09741C  lea.l $4a0013.l, a1 */
    a1 = 0x004A0013u;
    /* 0x097422  move.w $4(a7), d0 */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, sp + 4u);
    /* 0x097426  moveq #$9, d1 */
    d1 = 9u;

    /* Loop body at 0x097428 */
    for (;;) {
        /* 0x097428  lsr.w #$1, d0 */
        d0 = (d0 >> 1) & 0xFFFFu;

        if (d0 & 1u) {
            /* 0x09742A  bcs.b $97434 — taken */
            /* 0x097434  bset.b #$0, (a0) */
            {
                uint8_t val = rd8(m, a0);
                val |= 0x01u;
                wr8(m, a0, val);
            }
            /* 0x097438  move.b (a0), (a1) */
            wr8(m, a1, rd8(m, a0));
        } else {
            /* 0x09742A  bcs.b — not taken, fall through */
            /* 0x09742C  bclr.b #$0, (a0) */
            {
                uint8_t val = rd8(m, a0);
                val &= (uint8_t)~0x01u;
                wr8(m, a0, val);
            }
            /* 0x097430  move.b (a0), (a1) */
            wr8(m, a1, rd8(m, a0));
            /* 0x097432  bra.b $9743a */
        }

        /* 0x09743A  bclr.b #$1, (a0) */
        {
            uint8_t val = rd8(m, a0);
            val &= (uint8_t)~0x02u;
            wr8(m, a0, val);
        }
        /* 0x09743E  move.b (a0), (a1) */
        wr8(m, a1, rd8(m, a0));
        /* 0x097440  bset.b #$1, (a0) */
        {
            uint8_t val = rd8(m, a0);
            val |= 0x02u;
            wr8(m, a0, val);
        }
        /* 0x097444  move.b (a0), (a1) */
        wr8(m, a1, rd8(m, a0));

        /* 0x097446  dbra d1, $97428 */
        d1 = d1 - 1u;
        if (d1 != 0xFFFFFFFFu) {
            continue;
        }
        break;
    }

    /* 0x09744A  rts */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = d1 & 0xFFFFu;  /* DBRA leaves D1 as 0x0000FFFF, not 0xFFFFFFFF */
    r->a[7] = sp + 4u;
    return 0;
}
