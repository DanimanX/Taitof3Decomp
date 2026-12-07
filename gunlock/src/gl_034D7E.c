/* ROM 0x034D7E: build a 16-word command buffer on the stack from A4 data and
 * constants, then OR 0xB00 into D5 and store the final word. */
#include "gl_auto.h"

int Gl_034D7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];

    /* 0x034D7E  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034D80  move.w #$7700, (a0) */
    wr16(m, a0, 0x7700);

    /* 0x034D84  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034D86  move.w (a4)+, (a0) */
    wr16(m, a0, (uint16_t)rd16(m, a4));
    a4 += 2;

    /* 0x034D88  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034D8A  move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x034D8E  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034D90  move.w (a4)+, (a0) */
    wr16(m, a0, (uint16_t)rd16(m, a4));
    a4 += 2;

    /* 0x034D92  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034D94  move.w #$cf00, (a0) */
    wr16(m, a0, 0xCF00);

    /* 0x034D98  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034D9A  move.w (a4)+, (a0) */
    wr16(m, a0, (uint16_t)rd16(m, a4));
    a4 += 2;

    /* 0x034D9C  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034D9E  move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x034DA2  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034DA4  move.w (a4)+, (a0) */
    wr16(m, a0, (uint16_t)rd16(m, a4));
    a4 += 2;

    /* 0x034DA6  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034DA8  move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x034DAC  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034DAE  move.w (a4)+, (a0) */
    wr16(m, a0, (uint16_t)rd16(m, a4));
    a4 += 2;

    /* 0x034DB0  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034DB2  move.w #$cf00, (a0) */
    wr16(m, a0, 0xCF00);

    /* 0x034DB6  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034DB8  move.w (a4)+, (a0) */
    wr16(m, a0, (uint16_t)rd16(m, a4));
    a4 += 2;

    /* 0x034DBA  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034DBC  move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x034DC0  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034DC2  move.w (a4)+, (a0) */
    wr16(m, a0, (uint16_t)rd16(m, a4));
    a4 += 2;

    /* 0x034DC4  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034DC6  move.w #$7f00, (a0) */
    wr16(m, a0, 0x7F00);

    /* 0x034DCA  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034DCC  move.w (a4)+, (a0) */
    wr16(m, a0, (uint16_t)rd16(m, a4));
    a4 += 2;

    /* 0x034DCE  subq.l #$8, a0 */
    a0 -= 8;

    /* 0x034DD0  ori.w #$b00, d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(r->d[5] | 0x0B00u);

    /* 0x034DD4  move.w d5, (a0) */
    wr16(m, a0, (uint16_t)r->d[5]);

    /* 0x034DD6  move.l d1, -(a0) */
    a0 -= 4;
    wr32(m, a0, r->d[1]);

    /* 0x034DD8  move.w d4, -(a0) */
    a0 -= 2;
    wr16(m, a0, (uint16_t)r->d[4]);

    /* 0x034DDA  move.w (a4), -(a0) */
    a0 -= 2;
    wr16(m, a0, (uint16_t)rd16(m, a4));

    /* 0x034DDC  rts */
    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
