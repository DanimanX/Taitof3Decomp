/* ROM 0x02612A: reset the line RAM blocks in four steps, one frame apart: five from the shadow words, four with 0x80, four from the shadow
 * words, then the palettes of 0x620400-0x620E00. */
#include "kk_auto.h"

/* ROM 0x026242: fill 0xE0 words at A0 + the display offset with D0.w. */
static int sub_026242(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x026242 adda.w -$7ef8(a5), a0 */
    r->d[1] = set_word(r->d[1], 0x00DFu);                              /* 0x026246 move.w #$df, d1 */
L_02624A:
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x02624A move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x02624C dbra d1, $2624a */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_02624A;
    r->a[7] += 4u;                                                     /* 0x026250 rts  */
    return 0;
}

int Kk_02612A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0002612Au: goto L_02612A;
    case 0x00026178u: goto L_026178;
    case 0x000261BAu: goto L_0261BA;
    case 0x000261FCu: goto L_0261FC;
    case 0x0002623Eu: goto L_02623E;
    default: return -1;
    }

L_02612A:
    r->a[0] = 0x00626000u;                                             /* 0x02612A lea.l $626000.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x40DAu));                /* 0x026130 move.w $40da(a5), d0 */
    push_long(m, r, 0x00026138u);                                      /* 0x026134 jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    r->a[0] = 0x00626200u;                                             /* 0x026138 lea.l $626200.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x40DCu));                /* 0x02613E move.w $40dc(a5), d0 */
    push_long(m, r, 0x00026146u);                                      /* 0x026142 jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    r->a[0] = 0x00627200u;                                             /* 0x026146 lea.l $627200.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x40DEu));                /* 0x02614C move.w $40de(a5), d0 */
    push_long(m, r, 0x00026154u);                                      /* 0x026150 jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    r->a[0] = 0x00627400u;                                             /* 0x026154 lea.l $627400.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x40E0u));                /* 0x02615A move.w $40e0(a5), d0 */
    push_long(m, r, 0x00026162u);                                      /* 0x02615E jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    r->a[0] = 0x00627600u;                                             /* 0x026162 lea.l $627600.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x40E2u));                /* 0x026168 move.w $40e2(a5), d0 */
    push_long(m, r, 0x00026170u);                                      /* 0x02616C jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x026170 move.w #$1, -(a7) */
    push_long(m, r, 0x00026178u);                                      /* 0x026174 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026178:
    r->a[7] += 2u;                                                     /* 0x026178 addq.l #$2, a7 */
    r->a[0] = 0x00628000u;                                             /* 0x02617A lea.l $628000.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0080u);                              /* 0x026180 move.w #$80, d0 */
    push_long(m, r, 0x00026188u);                                      /* 0x026184 jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    r->a[0] = 0x00628200u;                                             /* 0x026188 lea.l $628200.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0080u);                              /* 0x02618E move.w #$80, d0 */
    push_long(m, r, 0x00026196u);                                      /* 0x026192 jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    r->a[0] = 0x00628400u;                                             /* 0x026196 lea.l $628400.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0080u);                              /* 0x02619C move.w #$80, d0 */
    push_long(m, r, 0x000261A4u);                                      /* 0x0261A0 jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    r->a[0] = 0x00628600u;                                             /* 0x0261A4 lea.l $628600.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0080u);                              /* 0x0261AA move.w #$80, d0 */
    push_long(m, r, 0x000261B2u);                                      /* 0x0261AE jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0261B2 move.w #$1, -(a7) */
    push_long(m, r, 0x000261BAu);                                      /* 0x0261B6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0261BA:
    r->a[7] += 2u;                                                     /* 0x0261BA addq.l #$2, a7 */
    r->a[0] = 0x0062B000u;                                             /* 0x0261BC lea.l $62b000.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x40E4u));                /* 0x0261C2 move.w $40e4(a5), d0 */
    push_long(m, r, 0x000261CAu);                                      /* 0x0261C6 jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    r->a[0] = 0x0062B200u;                                             /* 0x0261CA lea.l $62b200.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x40E6u));                /* 0x0261D0 move.w $40e6(a5), d0 */
    push_long(m, r, 0x000261D8u);                                      /* 0x0261D4 jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    r->a[0] = 0x0062B400u;                                             /* 0x0261D8 lea.l $62b400.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x40E8u));                /* 0x0261DE move.w $40e8(a5), d0 */
    push_long(m, r, 0x000261E6u);                                      /* 0x0261E2 jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    r->a[0] = 0x0062B600u;                                             /* 0x0261E6 lea.l $62b600.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x40EAu));                /* 0x0261EC move.w $40ea(a5), d0 */
    push_long(m, r, 0x000261F4u);                                      /* 0x0261F0 jsr $26242(pc) */
    if (sub_026242(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0261F4 move.w #$1, -(a7) */
    push_long(m, r, 0x000261FCu);                                      /* 0x0261F8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0261FC:
    r->a[7] += 2u;                                                     /* 0x0261FC addq.l #$2, a7 */
    r->a[0] = 0x00620400u;                                             /* 0x0261FE lea.l $620400.l, a0 */
    r->d[0] = 0u;                                                      /* 0x026204 moveq #$0, d0 */
    push_long(m, r, 0x0002620Cu);                                      /* 0x026206 jsr $29da8.l */
    if (Kk_029DA8(m, r) < 0) return -1;
    r->a[0] = 0x00620600u;                                             /* 0x02620C lea.l $620600.l, a0 */
    r->d[0] = 0u;                                                      /* 0x026212 moveq #$0, d0 */
    push_long(m, r, 0x0002621Au);                                      /* 0x026214 jsr $29da8.l */
    if (Kk_029DA8(m, r) < 0) return -1;
    r->a[0] = 0x00620800u;                                             /* 0x02621A lea.l $620800.l, a0 */
    r->d[0] = 0u;                                                      /* 0x026220 moveq #$0, d0 */
    push_long(m, r, 0x00026228u);                                      /* 0x026222 jsr $29da8.l */
    if (Kk_029DA8(m, r) < 0) return -1;
    r->a[0] = 0x00620E00u;                                             /* 0x026228 lea.l $620e00.l, a0 */
    r->d[0] = 0u;                                                      /* 0x02622E moveq #$0, d0 */
    push_long(m, r, 0x00026236u);                                      /* 0x026230 jsr $29da8.l */
    if (Kk_029DA8(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x026236 move.w #$1, -(a7) */
    push_long(m, r, 0x0002623Eu);                                      /* 0x02623A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_02623E:
    r->a[7] += 2u;                                                     /* 0x02623E addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x026240 rts  */
    return 0;
}
