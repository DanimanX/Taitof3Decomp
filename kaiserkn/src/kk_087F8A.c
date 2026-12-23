/* ROM 0x087F8A, 0x0882DE, 0x088B0C, 0x0892C2, 0x089690, 0x08A294: heads of the ending scenes (scene number in A5+0x45AC, start
 * position in D2/D3 for 0x087578), up to the instruction where the C of each scene starts.
 * 0x088E1E, 0x0893CC, 0x0894AE, 0x0897CE: draw the object at A6-6 with 0x0874BA. 0x08912C: end of the task.
 * Every jsr ends the run: return address pushed, r->pc = callee; the
 * code goes on at that return address. */
#include "kk_auto.h"

int Kk_087F8A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0882DEu: goto L_0882DE;
    case 0x088B0Cu: goto L_088B0C;
    case 0x088E1Eu: goto L_088E1E;
    case 0x08912Cu: goto L_08912C;
    case 0x0892C2u: goto L_0892C2;
    case 0x0893CCu: goto L_0893CC;
    case 0x0894AEu: goto L_0894AE;
    case 0x089690u: goto L_089690;
    case 0x0897CEu: goto L_0897CE;
    case 0x08A294u: goto L_08A294;
    case 0x087FA8u: goto L_087FA8;
    case 0x0882F4u: goto L_0882F4;
    case 0x0892D4u: goto L_0892D4;
    case 0x0896A2u: goto L_0896A2;
    case 0x08A2A8u: goto L_08A2A8;
    case 0x08A2B6u: goto L_08A2B6;
    default: goto L_087F8A;
    }
L_087F8A:
    push_long(m, r, r->a[6]);                                          /* 0x087F8A link.w a6, #$ffe0 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x20u;
    wr8(m, r->a[5] + 0x760Cu, 0u);                                     /* 0x087F8E clr.b $760c(a5) */
    wr16(m, r->a[5] + 0x13A4u, 0x0001u);                               /* 0x087F92 move.w #$1, $13a4(a5) */
    wr16(m, r->a[5] + 0x45ACu, 0x0012u);                               /* 0x087F98 move.w #$12, $45ac(a5) */
    r->d[2] = set_word(r->d[2], 0x01E0u);                              /* 0x087F9E move.w #$1e0, d2 */
    r->d[3] = set_word(r->d[3], 0u);                                   /* 0x087FA2 clr.w d3 */
    push_long(m, r, 0x087FA8u);                                        /* 0x087FA4 jsr $87578(pc) */
    r->pc = 0x087578u;
    return 0;
L_087FA8:
    r->d[0] = 0x1360001Fu;                                             /* 0x087FA8 move.l #$1360001f, d0 */
    r->pc = 0x087FAEu;
    return 0;
L_0882DE:
    wr8(m, r->a[5] + 0x760Cu, 0u);                                     /* 0x0882DE clr.b $760c(a5) */
    wr16(m, r->a[5] + 0x45ACu, 0x0013u);                               /* 0x0882E2 move.w #$13, $45ac(a5) */
    r->d[2] = set_word(r->d[2], 0xFD5Du);                              /* 0x0882E8 move.w #$fd5d, d2 */
    r->d[3] = set_word(r->d[3], 0x0050u);                              /* 0x0882EC move.w #$50, d3 */
    push_long(m, r, 0x0882F4u);                                        /* 0x0882F0 jsr $87578(pc) */
    r->pc = 0x087578u;
    return 0;
L_0882F4:
    r->d[0] = 0x1360001Fu;                                             /* 0x0882F4 move.l #$1360001f, d0 */
    r->pc = 0x0882FAu;
    return 0;
L_088B0C:
    wr8(m, r->a[5] + 0x760Cu, 0u);                                     /* 0x088B0C clr.b $760c(a5) */
    r->pc = 0x088B10u;
    return 0;
L_088E1E:
    r->a[2] = r->a[6] - 0x06u;                                         /* 0x088E1E lea.l -$6(a6), a2 */
    push_long(m, r, 0x088E26u);                                        /* 0x088E22 jsr $874ba(pc) */
    r->pc = 0x0874BAu;
    return 0;
L_08912C:
    push_long(m, r, 0x089130u);                                        /* 0x08912C jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
L_0892C2:
    wr8(m, r->a[5] + 0x760Cu, 0u);                                     /* 0x0892C2 clr.b $760c(a5) */
    wr16(m, r->a[5] + 0x45ACu, 0x0015u);                               /* 0x0892C6 move.w #$15, $45ac(a5) */
    r->d[2] = set_word(r->d[2], 0u);                                   /* 0x0892CC clr.w d2 */
    r->d[3] = set_word(r->d[3], 0u);                                   /* 0x0892CE clr.w d3 */
    push_long(m, r, 0x0892D4u);                                        /* 0x0892D0 jsr $87578(pc) */
    r->pc = 0x087578u;
    return 0;
L_0892D4:
    r->d[0] = set_word(r->d[0], 0x0005u);                              /* 0x0892D4 move.w #$5, d0 */
    r->d[1] = set_word(r->d[1], 0x0105u);                              /* 0x0892D8 move.w #$105, d1 */
    r->pc = 0x0892DCu;
    return 0;
L_0893CC:
    r->a[2] = r->a[6] - 0x06u;                                         /* 0x0893CC lea.l -$6(a6), a2 */
    push_long(m, r, 0x0893D4u);                                        /* 0x0893D0 jsr $874ba(pc) */
    r->pc = 0x0874BAu;
    return 0;
L_0894AE:
    r->a[2] = r->a[6] - 0x06u;                                         /* 0x0894AE lea.l -$6(a6), a2 */
    push_long(m, r, 0x0894B6u);                                        /* 0x0894B2 jsr $874ba(pc) */
    r->pc = 0x0874BAu;
    return 0;
L_089690:
    wr8(m, r->a[5] + 0x760Cu, 0u);                                     /* 0x089690 clr.b $760c(a5) */
    wr16(m, r->a[5] + 0x45ACu, 0x0016u);                               /* 0x089694 move.w #$16, $45ac(a5) */
    r->d[2] = set_word(r->d[2], 0u);                                   /* 0x08969A clr.w d2 */
    r->d[3] = set_word(r->d[3], 0u);                                   /* 0x08969C clr.w d3 */
    push_long(m, r, 0x0896A2u);                                        /* 0x08969E jsr $87578(pc) */
    r->pc = 0x087578u;
    return 0;
L_0896A2:
    r->d[0] = 0x1360001Fu;                                             /* 0x0896A2 move.l #$1360001f, d0 */
    r->pc = 0x0896A8u;
    return 0;
L_0897CE:
    r->a[2] = r->a[6] - 0x06u;                                         /* 0x0897CE lea.l -$6(a6), a2 */
    push_long(m, r, 0x0897D6u);                                        /* 0x0897D2 jsr $874ba(pc) */
    r->pc = 0x0874BAu;
    return 0;
L_08A294:
    wr8(m, r->a[5] + 0x760Cu, 0u);                                     /* 0x08A294 clr.b $760c(a5) */
    wr16(m, r->a[5] + 0x45ACu, 0x001Au);                               /* 0x08A298 move.w #$1a, $45ac(a5) */
    r->d[2] = set_word(r->d[2], 0xFE21u);                              /* 0x08A29E move.w #$fe21, d2 */
    r->d[3] = set_word(r->d[3], 0u);                                   /* 0x08A2A2 clr.w d3 */
    push_long(m, r, 0x08A2A8u);                                        /* 0x08A2A4 jsr $87578(pc) */
    r->pc = 0x087578u;
    return 0;
L_08A2A8:
    r->d[0] = 0x1320001Fu;                                             /* 0x08A2A8 move.l #$1320001f, d0 */
    r->a[0] = 0x08A214u;                                               /* 0x08A2AE lea.l $8a214(pc), a0 */
    push_long(m, r, 0x08A2B6u);                                        /* 0x08A2B2 jsr $87492(pc) */
    r->pc = 0x087492u;
    return 0;
L_08A2B6:
    r->d[0] = 0x1340001Fu;                                             /* 0x08A2B6 move.l #$1340001f, d0 */
    r->pc = 0x08A2BCu;
    return 0;
}
