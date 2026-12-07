/* ROM 0x1569FC: enter task state 0x156BAC on the object at A4 — point its
 * +0x1C state at 0x156BAC, its +0x20 work pointer at A4+0x34, zero +0x44,
 * then run the shared arming tail at 0x156A7E: free the A4+4 block, clear +4,
 * set the +0x4E group to 4, clear the whole +0x5E flag word and +0x56, and
 * hand over to 0x003A4A.  (The sibling entries at 0x156A12/0x156A28/... jump
 * here with other state addresses.)
 *
 *   1569FC  A4+0x1C = 0x156BAC ; A4+0x20 = A4+0x34 ; A4+0x44 = 0
 *   156A10  bra 0x156A7E
 *   156A7E  jsr 0x0A6954 ; A4+4 = 0 ; A4+0x4E = 4 ; A4+0x5E = 0 ;
 *           A4+0x56 = 0 ; jmp 0x003A4A */
#include "ea_auto.h"

/* 0x0A6954: give the block at A4+4 back to the free list at A5-0xAE8, clear
 * its +0x13 flag and A4+4.  D0, A0 and A1 change. */
static void s_A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);                 /* 0x0A6954 */
    uint32_t a1, a0;

    r->d[0] = d0;
    if (d0 == 0u) {                                    /* 0x0A6958 beq */
        r->a[7] += 4u;                                 /* 0x0A6974 rts */
        return;
    }
    a1 = d0;                                           /* 0x0A695A */
    a0 = rd32(m, a5 - 0x0AE8u);                        /* 0x0A695C */
    a0 -= 4u;                                          /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a0, a1);
    wr32(m, a5 - 0x0AE8u, a0);                         /* 0x0A6962 */
    wr8(m, a1 + 0x13u, 0u);                            /* 0x0A6966 */
    wr32(m, a4 + 0x04u, 0u);                           /* 0x0A696C */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x0A6974 rts */
}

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

int Ea_1569FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x1Cu, 0x00156BACu);                  /* 0x1569FC */
    r->a[0] = a4 + 0x34u;                              /* 0x156A04 lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x156A08 */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x156A0C clr.w */
    /* 0x156A10 bra 0x156A7E */
    push_long(m, r, 0x156A84u);                        /* 0x156A7E jsr $a6954 */
    s_A6954(m, r);
    wr32(m, a4 + 0x04u, 0u);                           /* 0x156A84 */
    wr16(m, a4 + 0x4Eu, 4u);                           /* 0x156A8C */
    wr16(m, a4 + 0x5Eu, 0u);                           /* 0x156A92 clr.w */
    wr16(m, a4 + 0x56u, 0u);                           /* 0x156A96 */
    s_3A4A(m, r);                                      /* 0x156A9C jmp $3a4a */
    return 0;
}
