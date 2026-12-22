/* ROM 0x037850: AI aggressiveness check via Kk_02AE04; on miss set cooldown A2+0x11E from difficulty table 0x037B5A and exit to 0x0367D6. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_037850(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03787Au: goto L_03787A;
    case 0x03788Cu: goto L_03788C;
    case 0x0378AEu: goto L_0378AE;
    case 0x0378BCu: goto L_0378BC;
    default: goto L_037850;
    }

L_037850:
    push_long(m, r, 0x037856u);                                        /* 0x037850 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_037B4A;                        /* 0x037856 beq.w $37b4a */
    if (rd16(m, r->a[3] + 0x56u) != 4u) goto L_037890;                 /* 0x03785A cmpi.w #$4, $56(a3); 0x037860 bne.b $37890 */
L_037862:
    if ((uint16_t)r->d[2] <= 0x42u) goto L_037890;                     /* 0x037862 cmpi.w #$42, d2; 0x037866 bls.b $37890 */
    push_long(m, r, 0x03786Eu);                                        /* 0x037868 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x03786E move.w #$1, $58(a2) */
    push_long(m, r, 0x03787Au);                                        /* 0x037874 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_03787A:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xFu) goto L_037862;               /* 0x03787A cmpi.w #$f, $5c(a3); 0x037880 bne.b $37862 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x037882 move.w #$33, d0 */
    push_long(m, r, 0x03788Cu);                                        /* 0x037886 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_03788C:
    return leave(r, 0x0367D6u);                                        /* 0x03788C bra.w $367d6 */
L_037890:
    push_long(m, r, 0x037894u);                                        /* 0x037890 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x037894 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0378B2;                        /* 0x037898 beq.b $378b2 */
    if ((uint16_t)r->d[0] == 3u) goto L_0378B2;                        /* 0x03789A cmpi.w #$3, d0; 0x03789E beq.b $378b2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x0378A0 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1Cu));          /* 0x0378A4 addi.w #$1c, d0 */
    push_long(m, r, 0x0378AEu);                                        /* 0x0378A8 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_0378AE:
    return leave(r, 0x0367D6u);                                        /* 0x0378AE bra.w $367d6 */
L_0378B2:
    r->d[0] = set_word(r->d[0], 0x3Bu);                                /* 0x0378B2 move.w #$3b, d0 */
    push_long(m, r, 0x0378BCu);                                        /* 0x0378B6 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_0378BC:
    return leave(r, 0x0367D6u);                                        /* 0x0378BC bra.w $367d6 */
L_037B4A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x037B4A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x037B4E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x037B5Au + (uint32_t)(int16_t)r->d[0])); /* 0x037B50 move.w $37b5a(pc, d0.w), $11e(a2) */
    return leave(r, 0x0367D6u);                                        /* 0x037B56 bra.w $367d6 */
}
