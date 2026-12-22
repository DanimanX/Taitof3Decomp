/* ROM 0x01C554: fighter dash/slide state routine (triggers SFX 0xB8/0xBC via Kk_007C16, spawns task 0x26 via Kk_000CC4 every 8 ticks, yields inside 0x0066DE at 0x000A86, exits to 0x01B8B8). */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_01C554(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01C56Eu: goto L_01C56E;
    case 0x01C5DAu: goto L_01C5DA;
    default: goto L_01C554;
    }
L_01C554:
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01C554 clr.w $54(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x01C558 move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x01C55E move.w #$30, $a8(a2) */
L_01C564:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_01C570;                  /* 0x01C564..0x01C568 tst.b $6(a4) ; bne.b $1c570 */
    push_long(m, r, 0x01C56Eu);                                        /* 0x01C56A jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01C56E:
    goto L_01C564;                                                     /* 0x01C56E bra.b $1c564 */
L_01C570:
    if (play_sound(m, r, 0xB8u, 0x01C57Eu) < 0) return -1;             /* 0x01C570..0x01C57E jsr $7c16.l, sound 0xB8 */
    if (play_sound(m, r, 0xBCu, 0x01C590u) < 0) return -1;             /* 0x01C582..0x01C590 jsr $7c16.l, sound 0xBC */
    wr32(m, a2 + 0x34u, r->d[7]);                                      /* 0x01C594 move.l d7, $34(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01C5A4;             /* 0x01C598..0x01C59E btst.b #$0, $c(a2) ; beq.b $1c5a4 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01C5A0 neg.l $34(a2) */
L_01C5A4:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01C5DC;                      /* 0x01C5A4..0x01C5A8 tst.w $5e(a2) ; bne.b $1c5dc */
    if (rd32(m, a2 + 0x34u) == 0u) goto L_01C5BC;                      /* 0x01C5AA..0x01C5AE tst.l $34(a2) ; beq.b $1c5bc */
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_01C5BC;               /* 0x01C5B0..0x01C5B6 cmpi.b #$2, $6(a4) ; bne.b $1c5bc */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01C5B8 clr.l $34(a2) */
L_01C5BC:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x01C5BC move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x01C5C0 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_01C5D6;                        /* 0x01C5C4 bne.b $1c5d6 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x01C5C6 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x01C5CA move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x01C5CC move.w #$26, -(a7) */
    push_long(m, r, 0x01C5D4u);                                        /* 0x01C5D0 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01C5D4 addq.l #$6, a7 */
L_01C5D6:
    push_long(m, r, 0x01C5DAu);                                        /* 0x01C5D6 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01C5DA:
    goto L_01C5A4;                                                     /* 0x01C5DA bra.b $1c5a4 */
L_01C5DC:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01C5DC..0x01C5E0 clr.w $5e(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
}
