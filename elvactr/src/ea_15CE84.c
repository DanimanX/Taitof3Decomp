/* ROM 0x15CE84: (re)start the object in "shut down" state: set bits 14-15 of
 * the flag word at A4+0x5E, release the sub-object at A4+0x4 via 0x0A6954,
 * clear A4+0x4/0x4E/0x56/0x44, install the 0x15D75A state table, then tail-jump
 * into 0x003A4A to publish the four stub handler pointers and the A4 block. */
#include "ea_auto.h"

/* ROM 0x0A6954: unlink the sub-object whose pointer sits at A4+0x4: push it on
 * the A5-0xAE8 free list, clear its "live" byte 0x13 and the field itself. */
static void s_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x0004u);               /* 0x0A6954 */
    uint32_t a0;

    r->d[0] = d0;
    if (d0 == 0u) {                                    /* 0x0A6958 beq */
        r->a[7] += 4u;                                 /* 0x0A6974 rts */
        return;
    }
    r->a[1] = d0;                                      /* 0x0A695A movea.l d0,a1 */
    a0 = rd32(m, a5 - 0x0AE8u);                        /* 0x0A695C */
    a0 -= 4u;                                          /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a0, d0);
    wr32(m, a5 - 0x0AE8u, a0);                         /* 0x0A6962 */
    wr8(m, d0 + 0x0013u, 0u);                          /* 0x0A6966 */
    wr32(m, a4 + 0x0004u, 0u);                         /* 0x0A696C */
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x0A6974 rts */
}

int Ea_15CE84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x15CE84 bfset $5e(a4){14:1}: offset 14 of the byte at A4+0x5E is bit 1
     * of the next byte, width 1 -> bit 1 of the word at A4+0x5E. */
    wr8(m, a4 + 0x005Fu, (uint8_t)(rd8(m, a4 + 0x005Fu) | 0x02u));

    push_long(m, r, 0x15CE90u);                        /* 0x15CE8A jsr $a6954.l */
    s_0A6954(m, r);

    wr32(m, a4 + 0x0004u, 0u);                         /* 0x15CE90 */
    wr16(m, a4 + 0x004Eu, 0u);                         /* 0x15CE98 */
    wr16(m, a4 + 0x0056u, 0u);                         /* 0x15CE9E */
    wr32(m, a4 + 0x001Cu, 0x15D75Au);                  /* 0x15CEA4 */
    a0 = a4 + 0x0034u;                                 /* 0x15CEAC lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, a0);                         /* 0x15CEB0 */
    wr16(m, a4 + 0x0044u, 0u);                         /* 0x15CEB4 */

    /* 0x15CEB8 jmp $3a4a.l (tail jump: 0x003A4A returns to our caller) */
    wr32(m, a4 + 0x000Cu, 0x003A9Au);                  /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x003AA0u);                  /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x003AA6u);                  /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x003AACu);                  /* 0x003A62 */
    wr32(m, a4 + 0x0020u, a0);                         /* 0x003A6A */
    wr32(m, a4 + 0x0000u, 0x003A7Au);                  /* 0x003A72 lea.l $3a7a(pc),a6 ; 0x003A76 */

    r->a[0] = a0;
    r->a[6] = 0x003A7Au;
    r->a[7] += 4u;                                     /* 0x003A78 rts */
    return 0;
}
