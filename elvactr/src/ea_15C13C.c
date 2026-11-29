/* ROM 0x15C13C: enter task state 0x15C188 on the object at A4 — set the
 * +0x1C state and its +0x20 work pointer at A4+0x34, clear +0x44, then run the
 * shared "group 3" arming block at 0x15C166: clear the whole +0x5E flag word,
 * set the +0x4E group to 3 and the +0x56/+0x52/+0x54 counters to 1/0/2, and
 * hand over to 0x003A4A.  (The sibling entry at 0x15C152 jumps there with
 * state 0x15C21C.)
 *
 *   15C13C  A4+0x1C = 0x15C188 ; A4+0x20 = A4+0x34 ; A4+0x44 = 0
 *   15C150  bra 0x15C166
 *   15C166  A4+0x5E = 0 ; A4+0x4E = 3 ; A4+0x56 = 1 ; A4+0x52 = 0 ;
 *           A4+0x54 = 2 ; jmp 0x003A4A */
#include "ea_auto.h"

/* 0x003A4A: fill the object's four dispatch slots at +0x0C..+0x18, point
 * +0x20 at its +0x34 block and arm it on the tail at 0x003A7A (A6). */
static void s_3A4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0Cu, 0x00003A9Au);                  /* 0x003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);                  /* 0x003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);                  /* 0x003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);                  /* 0x003A62 */
    r->a[0] = a4 + 0x34u;                              /* 0x003A6A lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                             /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, a4, r->a[6]);                              /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                     /* 0x003A78 rts */
}

int Ea_15C13C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x1Cu, 0x0015C188u);                  /* 0x15C13C */
    r->a[0] = a4 + 0x34u;                              /* 0x15C144 lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x15C148 */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x15C14C clr.w */
    /* 0x15C150 bra 0x15C166 */
    wr16(m, a4 + 0x5Eu, 0u);                           /* 0x15C166 clr.w */
    wr16(m, a4 + 0x4Eu, 3u);                           /* 0x15C16A */
    wr16(m, a4 + 0x56u, 1u);                           /* 0x15C170 */
    wr16(m, a4 + 0x52u, 0u);                           /* 0x15C176 */
    wr16(m, a4 + 0x54u, 2u);                           /* 0x15C17C */
    s_3A4A(m, r);                                      /* 0x15C182 jmp $3a4a */
    return 0;
}
