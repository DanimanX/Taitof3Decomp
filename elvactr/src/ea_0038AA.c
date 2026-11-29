/* ROM 0x0038AA: sweep the 64 object slots of the table at 0x403090 (stride
 * 0xE8) and return every in-use slot (pointer at +4) to the free list headed
 * by A5-0xAE8, then clear the word at A5+0x1C10. */
#include "ea_auto.h"

/* 0x0A6954: push (A4+4) onto the free list at A5-0xAE8, clearing the slot. */
static void Sub_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);             /* 0x0A6954 move.l $4(a4),d0 */

    r->d[0] = d0;
    if (d0 == 0u) {                                /* 0x0A6958 beq.b $A6974 */
        r->a[7] += 4u;                             /* 0x0A6974 rts */
        return;
    }
    r->a[1] = d0;                                  /* 0x0A695A movea.l d0,a1 */
    r->a[0] = rd32(m, a5 - 0x0AE8u) - 4u;          /* 0x0A695C/0x0A6960 */
    wr32(m, r->a[0], r->a[1]);                     /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a5 - 0x0AE8u, r->a[0]);                /* 0x0A6962 */
    wr8(m, r->a[1] + 0x13u, 0u);                   /* 0x0A6966 move.b #0,$13(a1) */
    wr32(m, a4 + 0x04u, 0u);                       /* 0x0A696C move.l #0,$4(a4) */
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

int Ea_0038AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2 = 0x003Fu;                         /* 0x0038B0 move.w #$3F,d2 */

    r->a[4] = 0x00403090u;                         /* 0x0038AA lea $403090.l,a4 */
    r->d[1] = 0u;                                  /* 0x0038B4 moveq #0,d1 */

    for (;;) {
        if (rd32(m, r->a[4] + 0x04u) != 0u) {      /* 0x0038B6 tst.l $4(a4) */
            push_long(m, r, 0x0038C4u);            /* 0x0038BE jsr $A6954 */
            Sub_0A6954(m, r);
        }
        r->a[4] += 0x00E8u;                        /* 0x0038C4 lea $E8(a4),a4 */
        if (--d2 != 0xFFFFu)                       /* 0x0038C8 dbra d2,$38B6 */
            continue;
        break;
    }

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    wr16(m, a5 + 0x1C10u, 0u);                     /* 0x0038CC move.w #0,$1C10(a5) */
    r->a[7] += 4u;                                 /* 0x0038D2 rts */
    return 0;
}
