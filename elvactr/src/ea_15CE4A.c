/* ROM 0x15CE4A: re-arm the object at A4 as a running task — set the +0x5E
 * bit 14 "active" flag, release the A4+4 block, clear +4/+0x4E/+0x56/+0x44,
 * install state 0x15D2D8 with its +0x20 pointer at A4+0x34 and hand over to
 * the task arming tail 0x003A4A, which fills the four +0x0C..+0x18 slots and
 * re-enters the object at 0x003A7A.
 *
 *   15CE4A  bfset A4+0x5E{14:1}
 *   15CE50  jsr 0x0A6954            (free the A4+4 block)
 *   15CE56  A4+4 = 0 ; A4+0x4E = 0 ; A4+0x56 = 0
 *   15CE6A  A4+0x1C = 0x15D2D8 ; A4+0x20 = A4+0x34 ; A4+0x44 = 0
 *   15CE7E  jmp 0x003A4A */
#include "ea_auto.h"

/* 0x0A6954: give the block at A4+4 back to the free list at A5-0xAE8, clear
 * its +0x13 flag and A4+4.  D0, A0 and A1 change. */
static void s_A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);                 /* 0x0A6954 */
    uint32_t a1, a0;

    if (d0 == 0u)                                      /* 0x0A6958 beq */
        return;
    a1 = d0;                                           /* 0x0A695A */
    a0 = rd32(m, a5 - 0x0AE8u);                        /* 0x0A695C */
    a0 -= 4u;                                          /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a0, a1);
    wr32(m, a5 - 0x0AE8u, a0);                         /* 0x0A6962 */
    wr8(m, a1 + 0x13u, 0u);                            /* 0x0A6966 */
    wr32(m, a4 + 0x04u, 0u);                           /* 0x0A696C */
    r->a[0] = a0;
    r->a[1] = a1;
}

/* 0x003A4A: fill the object's four dispatch slots at +0x0C..+0x18, point
 * +0x20 at its +0x34 block and arm it on the tail at 0x003A7A (A6).  Ends
 * with rts, so it pops this call's return address. */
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

static int ea_15ce4a_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x005Eu,                              /* 0x15CE4A bfset {14:1} */
         (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x0002u));
    push_long(m, r, 0x15CE56u);                        /* 0x15CE50 jsr $a6954 */
    s_A6954(m, r);
    wr32(m, a4 + 0x04u, 0u);                           /* 0x15CE56 */
    wr16(m, a4 + 0x4Eu, 0u);                           /* 0x15CE5E */
    wr16(m, a4 + 0x56u, 0u);                           /* 0x15CE64 */
    wr32(m, a4 + 0x1Cu, 0x0015D2D8u);                  /* 0x15CE6A */
    r->a[0] = a4 + 0x34u;                              /* 0x15CE72 lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x15CE76 */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x15CE7A clr.w */
    s_3A4A(m, r);                                      /* 0x15CE7E jmp $3a4a */
    return 0;
}

/* 0x15CE4A leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_15CE4A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_15ce4a_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
