/* ROM 0x15AF30: count down the A4+0xD8 timer; when it expires advance the
 * A4+0xDA script cursor by 0xC and either reload the timer from the entry's
 * +2 word or, on a negative opcode, reset to the table at 0x15AFDC. */
#include "ea_auto.h"

/* 0x15AF6A: point A4+0xDA at the 0x15AFDC table and reload the A4+0xD8 timer
 * with its +2 word (0x30). */
static void s_15af6a(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = 0x0015AFDCu;

    r->a[0] = a0;                                   /* 0x15AF6A lea.l (pc),a0 */
    wr32(m, r->a[4] + 0xDAu, a0);                   /* 0x15AF6E */
    wr16(m, r->a[4] + 0xD8u, rd16(m, a0 + 2u));     /* 0x15AF72 */
    r->a[7] += 4u;                                  /* 0x15AF78 rts */
}

int Ea_15AF30(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0xD8u) - 1u);       /* 0x15AF30 subi.w #1,$D8(a4) */
    wr16(m, a4 + 0xD8u, w);
    if (w != 0u) {                                  /* 0x15AF36 bne $15AF52 */
        r->a[7] += 4u;                              /* 0x15AF52 rts */
        return 0;
    }

    a0 = rd32(m, a4 + 0xDAu) + 0x0Cu;               /* 0x15AF3A addi.l #$C ; 0x15AF42 */
    wr32(m, a4 + 0xDAu, a0);
    if ((int16_t)rd16(m, a0) < 0) {                 /* 0x15AF46 tst.w ; bmi $15AF54 */
        push_long(m, r, 0x15AF58u);                 /* 0x15AF54 bsr 0x15AF6A */
        s_15af6a(m, r);
        a0 = r->a[0];
    } else {
        wr16(m, a4 + 0xD8u, rd16(m, a0 + 2u));      /* 0x15AF4C */
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x15AF52 / 0x15AF58 rts */
    return 0;
}
