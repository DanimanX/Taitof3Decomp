/* ROM 0x006CDE: clear several memory blocks and initialize tables at 0x614000, 0x62a400, 0x628400, 0x624400, and zero out four A5-relative fields. */
#include "ea_auto.h"

int Ea_006CDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t i;

    r->a[7] = sp - 20u;                            /* 0x006CDE movem.l */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, a0);
    wr32(m, r->a[7] + 16u, a1);

    a0 = 0x614000u;                                /* 0x006CE2 lea.l */
    d0 = 0x7ffu;                                   /* 0x006CE8 move.w */
    d1 = 0u;                                       /* 0x006CEC moveq */
    for (i = 0; i < 0x800u; i++) {                 /* 0x006CEE..0x006CF0 dbra */
        wr32(m, a0 + i * 4u, d1);
    }

    a0 = 0x62a400u;                                /* 0x006CF4 lea.l */
    d0 = 0xffu;                                    /* 0x006CFA move.w */
    for (i = 0; i < 0x100u; i++) {                 /* 0x006CFE..0x006D00 dbra */
        wr16(m, a0 + i * 2u, d1);
    }

    a0 = 0x628400u;                                /* 0x006D04 lea.l */
    a1 = 0x624400u;                                /* 0x006D0A lea.l */
    d0 = 0xffu;                                    /* 0x006D10 move.w */
    d1 = 0x80u;                                    /* 0x006D14 move.w */
    d2 = 0u;                                       /* 0x006D18 move.w */
    for (i = 0; i < 0x100u; i++) {                 /* 0x006D1C..0x006D20 dbra */
        wr16(m, a0 + i * 2u, d1);
        wr16(m, a1 + i * 2u, d2);
    }

    wr16(m, a5 - 0x7f02u, d2);                     /* 0x006D24 */
    wr16(m, a5 - 0x7efeu, d2);                     /* 0x006D28 */
    wr16(m, a5 - 0x7edau, d2);                     /* 0x006D2C */
    wr16(m, a5 - 0x7ed6u, d2);                     /* 0x006D30 */

    d0 = rd32(m, r->a[7] + 0u);                    /* 0x006D34 movem.l */
    d1 = rd32(m, r->a[7] + 4u);
    d2 = rd32(m, r->a[7] + 8u);
    a0 = rd32(m, r->a[7] + 12u);
    a1 = rd32(m, r->a[7] + 16u);
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->a[0] = a0; r->a[1] = a1;
    r->a[7] = sp + 4u;                             /* the rts pops the caller's PC */
    return 0;
}
