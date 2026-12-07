/* ROM 0x0AAF90: rebase three 16-bit "screen/scroll" coordinates from the work-RAM
 * table at A5-0x2968 (0x405698) into the A4 block at +0x08/+0x0C/+0x10, adding
 * 0x200 and masking with 0xFC00 (i.e. snap to a 0x400-aligned value). */
#include "gl_auto.h"

int Gl_0AAF90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t v;

    /* 0x00AAF90  move.w -$2968(a5),d0   (0x405698) ; move.w zero-extends D0 */
    v = rd16(m, a5 - 0x2968u);
    /* 0x00AAF94  addi.w #$200,d0        (low word only) */
    v = (v + 0x0200u) & 0xFFFFu;
    /* 0x00AAF98  andi.w #$fc00,d0       (low word only) */
    v = v & 0xFC00u;
    r->d[0] = v;
    /* 0x00AAF9C  move.w d0,$8(a4) */
    wr16(m, a4 + 0x0008u, v);

    /* 0x00AAFA0  move.w -$2964(a5),d0   (0x40569C) */
    v = rd16(m, a5 - 0x2964u);
    /* 0x00AAFA4  addi.w #$200,d0 */
    v = (v + 0x0200u) & 0xFFFFu;
    /* 0x00AAFA8  andi.w #$fc00,d0 */
    v = v & 0xFC00u;
    r->d[0] = v;
    /* 0x00AAFAC  move.w d0,$c(a4) */
    wr16(m, a4 + 0x000Cu, v);

    /* 0x00AAFB0  move.w -$2960(a5),d0   (0x4056A0) */
    v = rd16(m, a5 - 0x2960u);
    /* 0x00AAFB4  addi.w #$200,d0 */
    v = (v + 0x0200u) & 0xFFFFu;
    /* 0x00AAFB8  andi.w #$fc00,d0 */
    v = v & 0xFC00u;
    r->d[0] = v;
    /* 0x00AAFBC  move.w d0,$10(a4) */
    wr16(m, a4 + 0x0010u, v);

    /* 0x00AAFC0  rts */
    r->a[7] = sp + 4u;
    return 0;
}
