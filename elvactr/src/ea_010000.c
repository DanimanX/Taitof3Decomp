/* ROM 0x010000: the cold-boot hardware reset (the initial PC at 0x000004
 * points here; the routine is 0x8A bytes and ends in a tail jump into the
 * boot RAM tests at 0x010170):
 *
 *   010000  ori.w #$700,SR        (interrupts off)
 *   010004  A5 = 0x408000         (the F3 global base)
 *   01000A  byte 0x4A0000 = 0     byte 0x4A0006 = 0     byte 0x4A0016 = 0xFF
 *   010022  byte 0x4A0004 = 0     byte 0x4A0014 = 0
 *   010032  word 0x4C0000 = 0x278B  (video timing)
 *   01003A  word 0x66001E = 0x0080
 *   010042  D0 = 0 ; word 0x660000/2/4/6/8/A/C/E/18/1A = 0  (sprite ctrl)
 *   010080  A4 = 0x01008A (PC-relative lea)
 *   010084  jmp 0x010170  (tail call: the RAM test / boot continues there)
 *
 * Only A5, A4 and D0 change in the register file; every store goes to I/O
 * (input ports, video timing, sprite control), so the routine leaves Work RAM
 * untouched. The capture's exit PC is 0x010170, so the tail jump is modelled
 * by leaving PC there. */
#include "ea_auto.h"

int Ea_010000(const f3mem_t *m, f3regs_t *r)
{
    /* 0x010000 ori.w #$700,sr */
    r->sr = (uint16_t)(r->sr | 0x0700u);

    r->a[5] = 0x00408000u;                         /* 0x010004 lea.l $408000.l,a5 */

    wr8(m, 0x004A0000u, 0x00u);                    /* 0x01000A */
    wr8(m, 0x004A0006u, 0x00u);                    /* 0x010012 */
    wr8(m, 0x004A0016u, 0xFFu);                    /* 0x01001A */
    wr8(m, 0x004A0004u, 0x00u);                    /* 0x010022 */
    wr8(m, 0x004A0014u, 0x00u);                    /* 0x01002A */

    wr16(m, 0x004C0000u, 0x278Bu);                 /* 0x010032 */
    wr16(m, 0x0066001Eu, 0x0080u);                 /* 0x01003A */

    r->d[0] = 0u;                                  /* 0x010042 moveq #$0,d0 */
    wr16(m, 0x00660000u, 0x0000u);                 /* 0x010044 */
    wr16(m, 0x00660002u, 0x0000u);                 /* 0x01004A */
    wr16(m, 0x00660004u, 0x0000u);                 /* 0x010050 */
    wr16(m, 0x00660006u, 0x0000u);                 /* 0x010056 */
    wr16(m, 0x00660008u, 0x0000u);                 /* 0x01005C */
    wr16(m, 0x0066000Au, 0x0000u);                 /* 0x010062 */
    wr16(m, 0x0066000Cu, 0x0000u);                 /* 0x010068 */
    wr16(m, 0x0066000Eu, 0x0000u);                 /* 0x01006E */
    wr16(m, 0x00660018u, 0x0000u);                 /* 0x010074 */
    wr16(m, 0x0066001Au, 0x0000u);                 /* 0x01007A */

    r->a[4] = 0x0001008Au;                         /* 0x010080 lea.l $1008a(pc),a4 */

    r->pc = 0x00010170u;                           /* 0x010084 jmp $10170.l */
    return 0;
}
