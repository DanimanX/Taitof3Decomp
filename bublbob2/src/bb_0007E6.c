/* ROM 0x0007E6: continuation after the 1-frame Line-A pause at 0x0007E2:
 * unlock the HUD clip (when the ROM boot flag at 0x00000308 asks for it),
 * count the frame in A5-0x72B0 and step the A5+0x22BA sub-state; the state
 * 0 is the captured exit (0x00082E), the others resume at 0x0007CC. */
#include "bb_auto.h"

int Bb_0007E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                              /* 0x0007E6 addq.l #2,a7 */
    if (rd16(m, 0x00000308u) != 0u)             /* 0x0007E8 tst.w $308.l ; beq.b $7fa */
        wr32(m, 0x004403BCu, 0x00FFFFFFu);      /* 0x0007F0 (dead: the boot flag stays 0) */

    /* 0x0007FA addq.l #$1,-0x72b0(a5) */
    wr32(m, a5 - 0x72B0u, rd32(m, a5 - 0x72B0u) + 1u);

    if (rd8(m, a5 + 0x22BAu) == 0u)             /* 0x0007FE tst.b $22ba(a5) ; beq.b $82e */
        return 0;                               /* captured exit 0x00082E */

    if (rd8(m, a5 + 0x22BAu) == 2u) {           /* 0x000804 cmpi.b #$2 ; beq.b $81a */
        wr8(m, a5 + 0x22BAu, 0u);               /* 0x00081A move.b #$0,$22ba(a5) */
        wr8(m, a5 - 0x3269u, 3u);               /* 0x000820 move.b #$3,-0x3269(a5) */
        push_long(m, r, 0x00082Cu);             /* 0x000826 jsr $9b040.l */
        return -1;                              /* 0x09B040 not translated */
    }

    wr8(m, a5 + 0x22BAu, 2u);                   /* 0x00080C move.b #$2,$22ba(a5) */
    push_long(m, r, 0x000818u);                 /* 0x000812 jsr $9b6dc.l */
    return -1;                                  /* 0x09B6DC not translated */
}
