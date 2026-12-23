/* ROM 0x027494: task segment: trigger sound command 0x020B via 0x096ED4, initialize
 * A5+0x40E2..0x40EA, yield 1 frame at 0x000A86, then set A5+0x40ED and exit via 0x000CFE. */
#include "kk_auto.h"

/* ROM 0x096ED4: dispatch sound table command (SP+4) into DPRAM 0xC00000. */
static int sKk_096ED4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint16_t arg0 = rd16(m, sp + 4u);                             /* 0x096ED8 move.w $20(a7), d0 */
    uint32_t a1 = 0x00C00000u;                                     /* 0x096EDC lea.l $c00000.l, a1 */
    uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);         /* 0x096EE2..0x096EE6 */
    uint32_t tbl = rd32(m, a5 + 0x761Cu);                          /* 0x096EE8 movea.l $761c(a5), a0 */
    uint32_t a0 = rd32(m, tbl + (uint32_t)((int32_t)(int16_t)arg0 * 4)); /* 0x096EEC */
    uint8_t type = rd8(m, a0);                                     /* 0x096EF0..0x096EF2 moveq #0,d0 ; move.b (a0)+,d0 */
    uint16_t disp = rd16(m, 0x00096F0Cu + (uint32_t)type * 2u);    /* 0x096EF4 move.w $96f0c(pc,d0.w*2),d0 */
    uint32_t target = (uint32_t)(0x00096F0C + (int32_t)(int16_t)disp);

    r->a[7] = sp - 28u;                                            /* 0x096ED4 movem.l d0-d2/a0-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);
    wr32(m, r->a[7] + 24u, r->a[3]);

    r->a[0] = a0 + 1u;
    r->a[1] = a1;
    r->d[0] = (uint32_t)disp;
    r->d[1] = set_word(r->d[1], d1w);

    push_long(m, r, 0x00096F00u);                                  /* 0x096EFC jsr $96f0c(pc,d0.w) */
    if (target == 0x00096F16u) {
        if (Kk_096F16(m, r) < 0) {
            return -1;
        }
    } else if (target == 0x00096F4Eu) {
        if (Kk_096F4E(m, r) < 0) {
            return -1;
        }
    } else if (target == 0x00096F8Au) {
        r->a[7] += 4u;                                             /* 0x096F8A rts */
    } else {
        return -1; /* not counted: impossible, the table holds only the handlers above */
    }

    d1w = (uint16_t)((uint16_t)r->d[1] << 1);                      /* 0x096F00 add.w d1, d1 */
    wr16(m, a1 + 0x0480u, d1w);                                    /* 0x096F02 move.w d1, $480(a1) */

    r->d[0] = rd32(m, sp - 28u + 0u);                              /* 0x096F06 movem.l (a7)+, d0-d2/a0-a3 */
    r->d[1] = rd32(m, sp - 28u + 4u);
    r->d[2] = rd32(m, sp - 28u + 8u);
    r->a[0] = rd32(m, sp - 28u + 12u);
    r->a[1] = rd32(m, sp - 28u + 16u);
    r->a[2] = rd32(m, sp - 28u + 20u);
    r->a[3] = rd32(m, sp - 28u + 24u);
    r->a[7] = sp + 4u;                                             /* 0x096F0A rts */
    return 0;
}

int Kk_027494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (r->pc == 0x0274C6u) {
        goto L_0274C6;
    }

    push_word(m, r, 0x020Bu);                                       /* 0x027494 move.w #$20b, -(a7) */
    push_long(m, r, 0x0002749Eu);                                   /* 0x027498 jsr $96ed4.l */
    if (sKk_096ED4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                  /* 0x02749E addq.l #$2, a7 */
    wr16(m, a5 + 0x40E4u, 0x5002u);                                 /* 0x0274A0 move.w #$5002, $40e4(a5) */
    wr16(m, a5 + 0x40E6u, 0x5005u);                                 /* 0x0274A6 move.w #$5005, $40e6(a5) */
    wr16(m, a5 + 0x40E8u, 0x5008u);                                 /* 0x0274AC move.w #$5008, $40e8(a5) */
    wr16(m, a5 + 0x40EAu, 0x5006u);                                 /* 0x0274B2 move.w #$5006, $40ea(a5) */
    wr16(m, a5 + 0x40E2u, 0x0000u);                                 /* 0x0274B8 move.w #$0, $40e2(a5) */
    push_word(m, r, 1u);                                            /* 0x0274BE move.w #$1, -(a7) */
    push_long(m, r, 0x000274C6u);                                   /* 0x0274C2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0274C6:
    r->a[7] += 2u;                                                  /* 0x0274C6 addq.l #$2, a7 */
    wr8(m, a5 + 0x40EDu, 0xFFu);                                    /* 0x0274C8 st.b $40ed(a5) */
    push_long(m, r, 0x000274D0u);                                   /* 0x0274CC jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
