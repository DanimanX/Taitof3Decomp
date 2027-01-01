/* ROM 0x0005D8: test all 128 KiB of Work RAM (0x400000..0x41FFFF) byte-by-byte via 0x0006F8, continuing to 0x0005F2. */
#include "pb_auto.h"

/* Helper 0x0006F8: test D0 bytes of RAM at A0 with byte patterns 0xFF, 0xAA, 0x55, 0x00, returning via jmp (A6). */
static int sub_0006F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];

    do {
        d3 = 3u;                                    /* 0x0006F8 moveq #$3, d3 */
        d1 = 0x000000FFu;                           /* 0x0006FA move.l #$ff, d1 */
        for (;;) {
            wr8(m, 0x004A0000u, 0u);                /* 0x000700 move.b #$0, $4a0000.l */
            d2 = 0u;                                /* 0x000708 moveq #$0, d2 */
            wr8(m, a0, (uint8_t)d1);                /* 0x00070A move.b d1, (a0) */
            d2 = (d2 & 0xFFFFFF00u) | rd8(m, a0);   /* 0x00070C move.b (a0), d2 */
            if ((uint8_t)d2 != (uint8_t)d1) {       /* 0x00070E..0x000710 cmp.b d1, d2 ; beq.b $71e */
                /* 0x000712..0x00071C lea.l $71c(pc), a2 ; jmp $798.l (no capture reaches it yet, not counted) */
                return -1;
            }
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 - 0x55u); /* 0x00071E subi.b #$55, d1 */
            if ((uint16_t)d3 == 0u) {               /* 0x000722 dbra d3, $700 */
                d3 = set_word(d3, 0xFFFFu);
                break;
            }
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u));
        }
        a0 += 1u;                                   /* 0x000726 addq.l #$1, a0 */
        d0 -= 1u;                                   /* 0x000728 subq.l #$1, d0 */
    } while (d0 != 0u);                             /* 0x00072A bne.b $6f8 */

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->pc = r->a[6];                                /* 0x00072C jmp (a6) */
    return 0;
}

int Pb_0005D8(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00400000u;                          /* 0x0005D8 lea.l $400000.l, a0 */
    r->a[1] = 0x00000936u;                          /* 0x0005DE lea.l $936(pc), a1 */
    r->d[0] = 0x00020000u;                          /* 0x0005E2 move.l #$20000, d0 */
    r->a[6] = 0x000005F2u;                          /* 0x0005E8 lea.l $5f2(pc), a6 */
    /* Capture stops at 0x0005F2 (F3_EXIT=0005F2 F3_INJECT_ABORT=1); SP stays at entry SP. */
    return sub_0006F8(m, r);                        /* 0x0005EC jmp $6f8.l */
}
