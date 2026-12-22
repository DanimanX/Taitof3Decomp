/* ROM 0x013042: fighter move code reached through the jump table at 0x012392: one entry per handler: 0x013042
 * (animation 0x49), 0x01305A (animation 0x4A), 0x013072 (animation 0x4B), 0x01308A (animation 0x4C), 0x0130A6
 * (animation 0x4D). */
#include "kk_auto.h"

int Kk_013042(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01305Au: goto L_01305A;
    case 0x013072u: goto L_013072;
    case 0x01308Au: goto L_01308A;
    case 0x0130A6u: goto L_0130A6;
    case 0x0130FAu: goto L_0130FA;
    default: goto L_013042;
    }
L_013042:
    wr16(m, a2 + 0x5Au, 0x0049u);                                      /* 0x013042 move.w #$49, $5a(a2) */
    push_long(m, r, 0x01304Cu);                                        /* 0x013048 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    r->d[0] = 0xFFFD0000u;                                             /* 0x01304C move.l #$fffd0000, d0 */
    r->d[1] = 0x0u;                                                    /* 0x013052 moveq #$0, d1 */
    r->d[7] = set_word(r->d[7], 0x001Eu);                              /* 0x013054..0x013058 move.w #$1e, d7 ; bra.b $130c0 */
    goto L_0130C0;
L_01305A:
    wr16(m, a2 + 0x5Au, 0x004Au);                                      /* 0x01305A move.w #$4a, $5a(a2) */
    push_long(m, r, 0x013064u);                                        /* 0x013060 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    r->d[0] = 0xFFFB0000u;                                             /* 0x013064 move.l #$fffb0000, d0 */
    r->d[1] = 0x0u;                                                    /* 0x01306A moveq #$0, d1 */
    r->d[7] = set_word(r->d[7], 0x0028u);                              /* 0x01306C..0x013070 move.w #$28, d7 ; bra.b $130c0 */
    goto L_0130C0;
L_013072:
    wr16(m, a2 + 0x5Au, 0x004Bu);                                      /* 0x013072 move.w #$4b, $5a(a2) */
    push_long(m, r, 0x01307Cu);                                        /* 0x013078 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    r->d[0] = 0xFFF90000u;                                             /* 0x01307C move.l #$fff90000, d0 */
    r->d[1] = 0x0u;                                                    /* 0x013082 moveq #$0, d1 */
    r->d[7] = set_word(r->d[7], 0x0032u);                              /* 0x013084..0x013088 move.w #$32, d7 ; bra.b $130c0 */
    goto L_0130C0;
L_01308A:
    wr16(m, a2 + 0x5Au, 0x004Cu);                                      /* 0x01308A move.w #$4c, $5a(a2) */
    push_long(m, r, 0x013094u);                                        /* 0x013090 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    r->d[0] = 0xFFFB0000u;                                             /* 0x013094 move.l #$fffb0000, d0 */
    r->d[1] = 0xFFFFF000u;                                             /* 0x01309A move.l #$fffff000, d1 */
    r->d[7] = set_word(r->d[7], 0x03E7u);                              /* 0x0130A0..0x0130A4 move.w #$3e7, d7 ; bra.b $130c0 */
    goto L_0130C0;
L_0130A6:
    wr16(m, a2 + 0x5Au, 0x004Du);                                      /* 0x0130A6 move.w #$4d, $5a(a2) */
    push_long(m, r, 0x0130B0u);                                        /* 0x0130AC jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    r->d[0] = 0xFFF90000u;                                             /* 0x0130B0 move.l #$fff90000, d0 */
    r->d[1] = 0xFFFFF000u;                                             /* 0x0130B6 move.l #$fffff000, d1 */
    r->d[7] = set_word(r->d[7], 0x03E7u);                              /* 0x0130BC move.w #$3e7, d7 */
L_0130C0:
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0130C0 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0130C4 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0130C8 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0130CC clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0130D0 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x0130D4 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0130D8 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0130DE clr.w $54(a2) */
    wr16(m, a2 + 0x6Au, 0x00C4u);                                      /* 0x0130E2 move.w #$c4, $6a(a2) */
    push_long(m, r, 0x0130ECu);                                        /* 0x0130E8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_0130EC:
    if (rd8(m, r->a[4] + 0x06u) != 0u) { r->pc = 0x013100u; return 0; } /* 0x0130EC..0x0130F0 tst.b $6(a4) ; bne.b $13100 */
    push_long(m, r, r->d[1]);                                          /* 0x0130F2 movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x0130FAu);                                        /* 0x0130F6 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0130FA:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x0130FA movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    goto L_0130EC;                                                     /* 0x0130FE bra.b $130ec */
}
