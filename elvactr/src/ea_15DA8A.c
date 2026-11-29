/* ROM 0x15DA8A: re-arm the actor at A4 as a fresh "moving" body: speed words
 * 8, script 0x15DACE, cursor A4+0x34, free the sub-object at A4+4 (0x0A6954),
 * clear A4+4/0x5E/0x56, then jump to the shared object init 0x003A4A.
 *
 *   15DA8A  A4+0x52 = 8 ; A4+0x54 = 8 ; A4+0x1C = 0x15DACE
 *   15DA9E  A0 = A4+0x34 ; A4+0x20 = A0 ; A4+0x44 = 0
 *   15DAAA  jsr 0x0A6954 ; A4+4 = 0 ; A4+0x4E = 1 ; A4+0x5E = 0 ; A4+0x56 = 0
 *   15DAC8  jmp 0x003A4A: A4+0x0C/0x10/0x14/0x18 = 0x3A9A/0x3AA0/0x3AA6/0x3AAC,
 *           A4+0x20 = A4+0x34, A6 = 0x3A7A, (A4) = 0x3A7A, rts */
#include "ea_auto.h"

/* ROM 0x000A6954: unlink the sub-object at A4+4 and push it back on the free
 * list at A5-0xAE8. */
static void ea_sA6954(const f3mem_t *m, f3regs_t *r);

static void ea_sA6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);            /* 0x0A6954 move.l $4(a4),d0 */

    r->d[0] = d0;
    if (d0 != 0u) {                               /* 0x0A6958 beq 0xA6974 */
        uint32_t a1 = d0;                         /* 0x0A695A movea.l d0,a1 */
        uint32_t a0 = rd32(m, a5 - 0x0AE8u);      /* 0x0A695C */

        wr32(m, a0 - 4u, a1);                     /* 0x0A6960 move.l a1,-(a0) */
        a0 -= 4u;
        wr32(m, a5 - 0x0AE8u, a0);                /* 0x0A6962 */
        wr8(m, a1 + 0x13u, 0u);                   /* 0x0A6966 move.b #0,$13(a1) */
        wr32(m, a4 + 0x04u, 0u);                  /* 0x0A696C move.l #0,$4(a4) */
        r->a[0] = a0;
        r->a[1] = a1;
    }
    r->a[7] = r->a[7] + 4u;                       /* 0x0A6974 rts */
}

int Ea_15DA8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x52u, 8u);                      /* 0x15DA8A */
    wr16(m, a4 + 0x54u, 8u);                      /* 0x15DA90 */
    wr32(m, a4 + 0x1Cu, 0x0015DACEu);             /* 0x15DA96 */
    r->a[0] = a4 + 0x34u;                         /* 0x15DA9E lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                 /* 0x15DAA2 */
    wr16(m, a4 + 0x44u, 0u);                      /* 0x15DAA6 clr.w */

    push_long(m, r, 0x15DAB0u);                   /* 0x15DAAA jsr $a6954.l */
    ea_sA6954(m, r);

    wr32(m, a4 + 0x04u, 0u);                      /* 0x15DAB0 move.l #0,$4(a4) */
    wr16(m, a4 + 0x4Eu, 1u);                      /* 0x15DAB8 */
    wr16(m, a4 + 0x5Eu, 0u);                      /* 0x15DABE clr.w */
    wr16(m, a4 + 0x56u, 0u);                      /* 0x15DAC2 move.w #$0 */

    /* 0x15DAC8 jmp $3a4a.l */
    wr32(m, a4 + 0x0Cu, 0x00003A9Au);             /* 0x003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);             /* 0x003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);             /* 0x003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);             /* 0x003A62 */
    r->a[0] = a4 + 0x34u;                         /* 0x003A6A lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                 /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                        /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, a4, r->a[6]);                         /* 0x003A76 move.l a6,(a4) */
    r->a[7] = r->a[7] + 4u;                       /* 0x003A78 rts */
    return 0;
}
