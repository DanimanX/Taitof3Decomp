/* ROM 0x032DB6: build a command buffer at A0 by writing 16 interleaved
 * word/long entries (decrementing A0 by 8 each step), then OR $0800 into
 * D5 and write the final four fields (D5, D1, D4, and a word from A4). */
#include "gl_auto.h"

int Gl_032DB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];

    /* 0x032DB6 */
    a0 -= 8;
    wr16(m, a0, 0x7400);                           /* 0x032DB8 */

    /* 0x032DBC */
    a0 -= 8;
    a4 -= 2;                                        /* -(a4) pre-decrement */
    wr16(m, a0, (uint16_t)rd16(m, a4));            /* 0x032DBE */

    /* 0x032DC0 */
    a0 -= 8;
    wr16(m, a0, 0xCC00);                           /* 0x032DC2 */

    /* 0x032DC6 */
    a0 -= 8;
    a4 -= 2;                                        /* -(a4) pre-decrement */
    wr16(m, a0, (uint16_t)rd16(m, a4));            /* 0x032DC8 */

    /* 0x032DCA */
    a0 -= 8;
    wr16(m, a0, 0x7C00);                           /* 0x032DCC */

    /* 0x032DD0 */
    a0 -= 8;
    a4 -= 2;                                        /* -(a4) pre-decrement */
    wr16(m, a0, (uint16_t)rd16(m, a4));            /* 0x032DD2 */

    /* 0x032DD4 */
    a0 -= 8;
    wr16(m, a0, 0xCC00);                           /* 0x032DD6 */

    /* 0x032DDA */
    a0 -= 8;
    a4 -= 2;                                        /* -(a4) pre-decrement */
    wr16(m, a0, (uint16_t)rd16(m, a4));            /* 0x032DDC */

    /* 0x032DDE */
    a0 -= 8;
    wr16(m, a0, 0x7C00);                           /* 0x032DE0 */

    /* 0x032DE4 */
    a0 -= 8;
    a4 -= 2;                                        /* -(a4) pre-decrement */
    wr16(m, a0, (uint16_t)rd16(m, a4));            /* 0x032DE6 */

    /* 0x032DE8 */
    a0 -= 8;
    wr16(m, a0, 0xCC00);                           /* 0x032DEA */

    /* 0x032DEE */
    a0 -= 8;
    a4 -= 2;                                        /* -(a4) pre-decrement */
    wr16(m, a0, (uint16_t)rd16(m, a4));            /* 0x032DF0 */

    /* 0x032DFA */
    a0 -= 8;
    wr16(m, a0, 0x7C00);                           /* 0x032DF4 */

    /* 0x032DF8 */
    a0 -= 8;
    a4 -= 2;                                        /* -(a4) pre-decrement */
    wr16(m, a0, (uint16_t)rd16(m, a4));            /* 0x032DFA */

    /* 0x032DFC */
    a0 -= 8;
    r->d[5] |= 0x00000800u;                        /* 0x032DFE ori.w #$800,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                /* 0x032E02 */

    /* 0x032E04: move.l d1,-(a0) — pre-decrement then store long */
    a0 -= 4;
    wr32(m, a0, r->d[1]);

    /* 0x032E06: move.w d4,-(a0) — pre-decrement then store word */
    a0 -= 2;
    wr16(m, a0, (uint16_t)r->d[4]);

    /* 0x032E08: move.w -(a4),-(a0) — pre-decrement A0, read word from A4, store */
    a0 -= 2;
    a4 -= 2;                                        /* -(a4) pre-decrement */
    wr16(m, a0, (uint16_t)rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;                                   /* update A4 register */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
