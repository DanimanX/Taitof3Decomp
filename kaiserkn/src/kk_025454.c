/* ROM 0x025454: health bar of player 2: D4 = shown value, A4 = fighter (+0x60 health), blinks in colour 0x9200 when low (D6 bit 2) */
#include "kk_auto.h"

int Kk_025454(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061CD88u;                                             /* 0x025454 lea.l $61cd88.l, a0 */
    r->d[2] = set_word(r->d[2], 0x005Eu);                              /* 0x02545A move.w #$5e, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);                    /* 0x02545E move.w d4, d0 */
    {                                                                  /* 0x025460..0x025462 sub.w d2, d0 ; bge.b $25466 */
        const uint16_t s = (uint16_t)r->d[2], d = (uint16_t)r->d[0];
        r->d[0] = set_word(r->d[0], (uint16_t)(d - s));
        if ((int16_t)d >= (int16_t)s) goto L_025466;
    }
    r->d[0] = 0u;                                                      /* 0x025464 moveq #$0, d0 */
L_025466:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x025466 addi.w #$a0, d0 */
    if ((int16_t)rd16(m, r->a[4] + 0x60u) > 34) goto L_025478;         /* 0x02546A..0x025470 cmpi.w #$22, $60(a4) ; bgt.b $25478 */
    if ((r->d[6] & 0x4u) != 0u) goto L_025488;                         /* 0x025472..0x025476 btst.b #$2, d6 ; bne.b $25488 */
L_025478:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x9000u)); /* 0x025478 ori.w #$9000, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x02547C move.w d0, (a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x02547E addi.w #$10, d0 */
    wr16(m, r->a[0] - 0x80u, (uint16_t)r->d[0]);                       /* 0x025482 move.w d0, -$80(a0) */
    goto L_025496;                                                     /* 0x025486 bra.b $25496 */
L_025488:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x9200u)); /* 0x025488 ori.w #$9200, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x02548C move.w d0, (a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x02548E addi.w #$10, d0 */
    wr16(m, r->a[0] - 0x80u, (uint16_t)r->d[0]);                       /* 0x025492 move.w d0, -$80(a0) */
L_025496:
    r->a[0] += 0x2u;                                                   /* 0x025496 lea.l $2(a0), a0 */
    r->d[2] = set_word(r->d[2], 0x0056u);                              /* 0x02549A move.w #$56, d2 */
    r->d[7] = 0xAu;                                                    /* 0x02549E moveq #$a, d7 */
L_0254A0:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);                    /* 0x0254A0 move.w d4, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[2])); /* 0x0254A2 sub.w d2, d0 */
    if ((int16_t)r->d[0] <= 8) goto L_0254AE;                          /* 0x0254A4..0x0254A8 cmpi.w #$8, d0 ; ble.b $254ae */
    r->d[0] = 8u;                                                      /* 0x0254AA moveq #$8, d0 */
    goto L_0254B4;                                                     /* 0x0254AC bra.b $254b4 */
L_0254AE:
    if ((int16_t)r->d[0] >= 0) goto L_0254B4;                          /* 0x0254AE..0x0254B0 tst.w d0 ; bpl.b $254b4 */
    r->d[0] = 0u;                                                      /* 0x0254B2 moveq #$0, d0 */
L_0254B4:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0080u)); /* 0x0254B4 addi.w #$80, d0 */
    if ((int16_t)rd16(m, r->a[4] + 0x60u) > 34) goto L_0254C6;         /* 0x0254B8..0x0254BE cmpi.w #$22, $60(a4) ; bgt.b $254c6 */
    if ((r->d[6] & 0x4u) != 0u) goto L_0254DC;                         /* 0x0254C0..0x0254C4 btst.b #$2, d6 ; bne.b $254dc */
L_0254C6:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x9000u)); /* 0x0254C6 ori.w #$9000, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0254CA move.w d0, (a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x0254CC addi.w #$10, d0 */
    wr16(m, r->a[0] - 0x80u, (uint16_t)r->d[0]);                       /* 0x0254D0 move.w d0, -$80(a0) */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0008u)); /* 0x0254D4..0x0254D6 subq.w #$8, d2 ; bpl.b $254f0 */
    if ((int16_t)r->d[2] >= 0) goto L_0254F0;
    r->d[2] = 0u;                                                      /* 0x0254D8 moveq #$0, d2 */
    goto L_0254F0;                                                     /* 0x0254DA bra.b $254f0 */
L_0254DC:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x9200u)); /* 0x0254DC ori.w #$9200, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0254E0 move.w d0, (a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x0254E2 addi.w #$10, d0 */
    wr16(m, r->a[0] - 0x80u, (uint16_t)r->d[0]);                       /* 0x0254E6 move.w d0, -$80(a0) */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0008u)); /* 0x0254EA..0x0254EC subq.w #$8, d2 ; bpl.b $254f0 */
    if ((int16_t)r->d[2] >= 0) goto L_0254F0;
    r->d[2] = 0u;                                                      /* 0x0254EE moveq #$0, d2 */
L_0254F0:
    r->a[0] += 0x2u;                                                   /* 0x0254F0 lea.l $2(a0), a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x0254F4 dbra d7, $254a0 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0254A0;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);                    /* 0x0254F8..0x0254FA move.w d4, d0 ; bpl.b $25500 */
    if ((int16_t)r->d[0] >= 0) goto L_025500;
    r->d[0] = 0u;                                                      /* 0x0254FC moveq #$0, d0 */
    goto L_025508;                                                     /* 0x0254FE bra.b $25508 */
L_025500:
    if ((int16_t)r->d[0] <= 6) goto L_025508;                          /* 0x025500..0x025504 cmpi.w #$6, d0 ; ble.b $25508 */
    r->d[0] = 6u;                                                      /* 0x025506 moveq #$6, d0 */
L_025508:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A7u)); /* 0x025508 addi.w #$a7, d0 */
    if ((int16_t)rd16(m, r->a[4] + 0x60u) > 34) goto L_02551A;         /* 0x02550C..0x025512 cmpi.w #$22, $60(a4) ; bgt.b $2551a */
    if ((r->d[6] & 0x4u) != 0u) goto L_02552A;                         /* 0x025514..0x025518 btst.b #$2, d6 ; bne.b $2552a */
L_02551A:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x9000u)); /* 0x02551A ori.w #$9000, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x02551E move.w d0, (a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x025520 addi.w #$10, d0 */
    wr16(m, r->a[0] - 0x80u, (uint16_t)r->d[0]);                       /* 0x025524 move.w d0, -$80(a0) */
    goto L_025538;                                                     /* 0x025528 bra.b $25538 */
L_02552A:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x9200u)); /* 0x02552A ori.w #$9200, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x02552E move.w d0, (a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x025530 addi.w #$10, d0 */
    wr16(m, r->a[0] - 0x80u, (uint16_t)r->d[0]);                       /* 0x025534 move.w d0, -$80(a0) */
L_025538:
    r->a[7] += 4u;                                                     /* 0x025538 rts  */
    return 0;
}
