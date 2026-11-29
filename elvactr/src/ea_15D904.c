/* ROM 0x15D904: initialise a task block at A4 - clear the +0x5E / +0x44
 * words, seed the state words +0x4E (+3), +0x56 (+1), +0x52 (0), +0x54 (+2),
 * point the script field +0x1C at 0x15D956, store the work area A4+0x34 in
 * +0x20, then tail-jump into 0x3A4A, which installs the four step handlers
 * (+0xC..+0x18), re-stores A4+0x34 in +0x20 and arms the object with the
 * re-entry point 0x3A7A before its rts. */
#include "ea_auto.h"

int Ea_15D904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    /* 0x15D904 .. 0x15D930 */
    wr16(m, a4 + 0x005Eu, 0u);
    wr16(m, a4 + 0x004Eu, 3u);
    wr16(m, a4 + 0x0056u, 1u);
    wr16(m, a4 + 0x0052u, 0u);
    wr16(m, a4 + 0x0054u, 2u);
    wr32(m, a4 + 0x001Cu, 0x0015D956u);
    r->a[0] = a4 + 0x34u;                        /* 0x15D928 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);
    wr16(m, a4 + 0x0044u, 0u);

    /* 0x15D934 jmp $3A4A - the object-init tail */
    wr32(m, a4 + 0x000Cu, 0x00003A9Au);          /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);          /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);          /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);          /* 0x003A62 */
    r->a[0] = a4 + 0x34u;                        /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);              /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                       /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);              /* 0x003A76 move.l a6,(a4) */

    r->a[7] = sp + 4u;                           /* 0x003A78 rts */
    return 0;
}
