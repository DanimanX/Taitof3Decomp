/* ROM 0x08F102: advance falling sprite object by velocity with gravity, draw via Pb_002A70, and clear (A6) when Y >= 0xE8. */
#include "pb_auto.h"

int Pb_08F102(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd32(m, a4 + 0x10u);                  /* 0x08F102 move.l $10(a4), d0 */
    uint32_t d1 = rd32(m, a4 + 0x14u);                  /* 0x08F106 move.l $14(a4), d1 */

    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);      /* 0x08F10A add.l d0, $8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);      /* 0x08F10E add.l d1, $c(a4) */
    wr32(m, a4 + 0x14u, d1 + 0x00002000u);              /* 0x08F112 addi.l #$2000, $14(a4) */

    push_word(m, r, 0x0000u);                           /* 0x08F11A */
    push_word(m, r, rd16(m, a5 + 0x2FD2u));             /* 0x08F11E */
    push_word(m, r, rd16(m, a4 + 0x0Cu));               /* 0x08F122 */
    push_word(m, r, rd16(m, a4 + 0x08u));               /* 0x08F126 */
    push_word(m, r, 0x0000u);                           /* 0x08F12A */
    push_long(m, r, 0x0002319Cu);                       /* 0x08F12E */
    push_long(m, r, 0x0008F13Au);                       /* 0x08F134 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08F13A lea.l $e(a7), a7 */

    if ((int16_t)rd16(m, a4 + 0x0Cu) < 0x00E8) {        /* 0x08F13E..0x08F144 cmpi.w #$e8, $c(a4) ; blt.b $8f0fa */
        wr32(m, a6, 0x0008F102u);                       /* 0x08F0FA move.l #$8f102, (a6) */
        r->a[7] += 4u;                                  /* 0x08F100 rts */
        return 0;
    }

    /* 0x08F146..0x08F148 (no capture reaches it yet, not counted) */
    wr32(m, a6, 0u);
    r->a[7] += 4u;
    return 0;
}
