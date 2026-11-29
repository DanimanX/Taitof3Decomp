/* ROM 0x15651A: arm an object's animation state and tail-call the shared
 * script dispatcher 0x3A4A.
 *
 *   15651A  (A4+0x5E).w = 0 ; (A4+0x4E).w = 2 ; (A4+0x56).w = 3
 *   15652A  (A4+0x96).w = 0x46
 *   156530  D0 = (A4+0x46).w ; D1 = (A4+0x4A).w ; jsr 0x0BD9F2
 *   15653E  (A4+0xBC).w = D0 ; (A4+0x1C).l = 0x1566DC
 *   15654A  A0 = A4+0x34 ; (A4+0x20).l = A0 ; (A4+0x44).w = 0
 *   156556  jmp 0x3A4A            ; tail call, its rts returns to our caller
 *
 * 0x3A4A installs the four script entry points, points A4+0x20 at the object's
 * own 0x34 scratch block, stores 0x3A7A as the object's dispatch PC and
 * returns. 0x0BD9F2 (Ea_0BD9F2) is already translated. */
#include "ea_auto.h"

/* ROM 0x003A4A: install the default script table and return. */
static void s_3A4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = a4 + 0x34u;

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);          /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);          /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);          /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);          /* 0x003A62 */
    wr32(m, a4 + 0x0020u, a0);                   /* 0x003A66 lea $34(a4),a0 ; 0x003A6E */
    r->a[0] = a0;
    r->a[6] = 0x00003A7Au;                       /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, 0x00003A7Au);          /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                               /* 0x003A78 rts */
}

int Ea_15651A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x005Eu, 0u);                   /* 0x15651A clr.w */
    wr16(m, a4 + 0x004Eu, 0x0002u);              /* 0x15651E */
    wr16(m, a4 + 0x0056u, 0x0003u);              /* 0x156524 */
    wr16(m, a4 + 0x0096u, 0x0046u);              /* 0x15652A */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);   /* 0x156530 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);   /* 0x156534 */
    push_long(m, r, 0x0015653Eu);                /* 0x156538 jsr 0xbd9f2.l */
    Ea_0BD9F2(m, r);

    wr16(m, a4 + 0x00BCu, (uint16_t)(r->d[0] & 0xFFFFu));        /* 0x15653E */
    wr32(m, a4 + 0x001Cu, 0x001566DCu);          /* 0x156542 */
    r->a[0] = a4 + 0x34u;                        /* 0x15654A lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, a4 + 0x34u);           /* 0x15654E */
    wr16(m, a4 + 0x0044u, 0u);                   /* 0x156552 clr.w */

    s_3A4A(m, r);                                /* 0x156556 jmp $3a4a.l */
    return 0;
}
