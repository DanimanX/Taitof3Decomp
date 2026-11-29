/* ROM 0x0017D8: the frame handler prologue — save the interrupted stack in
 * the current task's slot, run the two-flag handshake at A5-0x7D10/0x7D0F and
 * either clear the ready bits of the current task's status word (cold path)
 * or just clear the flag byte (warm path), then call the per-frame service
 * 0x000FE0 and re-enter the scheduler at 0x001830:
 *
 *   0017D8  ori.w #$700,sr
 *   0017DC  movem.l d0-d7/a0-a6,-(a7)
 *   0017E0  movea.l -$7d08(a5),a6 ; 0017E4 move.l a7,(a6)
 *   0017E6  move.b -$7d10(a5),-$7d0f(a5) ; 0017EC bne 0x180e
 *   0017EE  movea.l -$7d04(a5),a4 ; 0017F2 d0.w = (a4)
 *   0017F4  andi.w #$3fff,d0 ; 0017F8 move.w d0,(a4)
 *   0017FA  lea.l $41b444,a7 ; 001800 jsr $0fe0          <- capture exit A
 *   00180E  clr.b -$7d10(a5) ; 001812 jsr $0fe0          <- capture exit B
 *
 * The capture stops at the 0x000FE0 call site (F3_EXIT=1800,1812): 0x000FE0
 * bumps the A5-0x7EBE tick counter, so a full capture of the handler can
 * never be frame-stable. Both handshake branches are hit (the injected call
 * clears the byte, so the next one takes the other path). */
#include "ea_auto.h"

int Ea_0017D8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t a4, d0;
    uint8_t flag;
    int i;

    /* 0x0017D8 ori.w #$700,sr (SR is not compared) */

    /* 0x0017DC movem.l d0-d7/a0-a6,-(a7) */
    r->a[7] = sp - 60u;
    for (i = 0; i < 8; ++i)
        wr32(m, sp - 60u + (uint32_t)i * 4u, r->d[i]);
    for (i = 0; i < 7; ++i)
        wr32(m, sp - 28u + (uint32_t)i * 4u, r->a[i]);

    /* 0x0017E0 movea.l -$7d08(a5),a6 ; 0x0017E4 move.l a7,(a6) */
    r->a[6] = rd32(m, a5 - 0x7D08u);
    wr32(m, r->a[6], r->a[7]);

    /* 0x0017E6 move.b -$7d10(a5),-$7d0f(a5) ; 0x0017EC bne 0x180e */
    flag = rd8(m, a5 - 0x7D10u);
    wr8(m, a5 - 0x7D0Fu, flag);

    if (flag != 0u) {
        /* 0x00180E clr.b -$7d10(a5) ; exit at 0x001812 (jsr $0fe0) */
        wr8(m, a5 - 0x7D10u, 0u);
        return 0;
    }

    /* 0x0017EE movea.l -$7d04(a5),a4 */
    a4 = rd32(m, a5 - 0x7D04u);
    r->a[4] = a4;

    /* 0x0017F2 move.w (a4),d0 ; 0x0017F4 andi.w #$3fff,d0 ;
     * 0x0017F8 move.w d0,(a4) */
    d0 = (r->d[0] & 0xFFFF0000u) | ((uint32_t)rd16(m, a4) & 0x3FFFu);
    r->d[0] = d0;
    wr16(m, a4, (uint16_t)d0);

    r->a[7] = 0x0041B444u;                         /* 0x0017FA lea $41b444,a7 */
    /* exit at 0x001800 (jsr $0fe0) */
    return 0;
}
