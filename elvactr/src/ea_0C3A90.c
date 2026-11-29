/* ROM 0x0C3A90: allocate the next free slot of the 16-entry, 32-byte-per-slot
 * ring at A4+0x414 whose first byte has bit 7 clear, mark that byte 0xFF (used),
 * bump the count at A4+0x14E and store the slot pointer in the A4+0x190 long
 * table at index = the new count.  D0 = 0xFF on success, or D0 = 0 when the
 * table is already full (count >= 15).  D0/D1/A1 are saved and restored, so
 * only A0 and the Work RAM fields survive the rts. */
#include "ea_auto.h"

int Ea_0C3A90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0;
    uint16_t idx, cnt;

    r->a[7] = sp - 12u;                            /* 0x0C3A90 movem.l d0-d1/a1,-(SP) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, r->a[1]);

    if ((int16_t)rd16(m, a4 + 0x014Eu) >= 0xF) {   /* 0x0C3A94 cmpi.w #$F,$14E(A4) ; bge */
        d0 = 0u;                                   /* 0x0C3AD4 moveq #$0,D0: table full */
    } else {
        idx = rd16(m, a4 + 0x0212u);               /* 0x0C3A9C move.w $212(A4),D0 */
        a0 = a4 + 0x0414u;                         /* 0x0C3AA0 lea $414(A4),A0 */

        for (;;) {
            idx = (uint16_t)((idx + 1u) & 0x000Fu);         /* 0x0C3AA4 addq.w #1,D0 ; 0x0C3AA6 andi.w #$F,D0 */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)(idx << 5); /* 0x0C3AAA move.w D0,D1 ; 0x0C3AAC lsl.w #5,D1 */
            if (!(rd8(m, a0 + (uint32_t)(idx << 5)) & 0x80u)) /* 0x0C3AAE tst.b (A0,D1.w) ; bmi */
                break;
        }

        wr16(m, a4 + 0x0212u, idx);                /* 0x0C3AB4 move.w D0,$212(A4) */
        a0 = a0 + (uint32_t)(idx << 5);            /* 0x0C3AB8 adda.w D1,A0 */
        wr8(m, a0, 0xFFu);                         /* 0x0C3ABA st.b (A0) */

        cnt = (uint16_t)(rd16(m, a4 + 0x014Eu) + 1u);   /* 0x0C3ABC addq.w #1,$14E(A4) */
        wr16(m, a4 + 0x014Eu, cnt);

        d0 = cnt;                                  /* 0x0C3AC0 move.w $14E(A4),D0 */
        wr32(m, a4 + 0x0190u + (uint32_t)((uint16_t)d0 * 4u), a0); /* 0x0C3AC4/AC8 lea $190(A4),A1 ; move.l A0,(A1,D0.w*4) */

        r->d[0] = 0xFFu;                           /* 0x0C3ACC moveq #$FF,D0 */
        r->a[0] = a0;
    }

    /* 0x0C3ACE / 0x0C3AD6 movem.l (SP)+,D0-D1/A1 ; rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                             /* the rts pops the caller's PC */
    return 0;
}
