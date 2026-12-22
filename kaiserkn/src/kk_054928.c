/* ROM 0x054928: end of the post-match presentation, a task body: in stage 13 closes the curtain and cleans the screen, then sets bit 7 of A5+0x6316 every 61 frames; also entered at 0x05492C */
#include "kk_auto.h"

int Kk_054928(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00054928u: goto L_054928;
    case 0x00054948u: goto L_054948;
    case 0x00054974u: goto L_054974;
    case 0x0005499Cu: goto L_05499C;
    case 0x0005492Cu: goto L_05492C;
    case 0x00054994u: goto L_054994;
    case 0x000549A2u: goto L_0549A2;
    default: goto L_054928;
    }

L_054928:
    push_long(m, r, 0x0005492Cu);                                      /* 0x054928 jsr $559f8(pc) */
    r->pc = 0x000559F8u;
    if (Kk_0559F8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_05492C:
    if (rd16(m, a5 + 0x13A6u) != 0x000Du) goto L_054990;               /* 0x05492C..0x054932 cmpi.w #$d, $13a6(a5) ; bne.w $54990 */
    r->d[0] = set_word(r->d[0], 0xFF03u);                              /* 0x054936 move.w #$ff03, d0 */
    push_long(m, r, 0x00054940u);                                      /* 0x05493A jsr $5c3f8.l */
    r->pc = 0x0005C3F8u;
    if (Kk_05C3F8(m, r) < 0) return -1;
L_054940:
    push_word(m, r, 0x0001u);                                          /* 0x054940 move.w #$1, -(a7) */
    push_long(m, r, 0x00054948u);                                      /* 0x054944 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054948:
    r->a[7] += 2u;                                                     /* 0x054948 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x0003u);                              /* 0x05494A move.w #$3, d0 */
    push_long(m, r, 0x00054954u);                                      /* 0x05494E..0x054954 jsr $5c3f8.l ; bmi.b $5495a */
    r->pc = 0x0005C3F8u;
    if (Kk_05C3F8(m, r) < 0) return -1;
    if ((int32_t)rd32(m, a5 + 0x672Au) < 0) goto L_05495A;
    goto L_054940;                                                     /* 0x054956 bra.w $54940 */
L_05495A:
    push_long(m, r, 0x00054960u);                                      /* 0x05495A jsr $5539e.l */
    if (Kk_05539E(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EB4u, rd32(m, a5 - 0x7EE4u));                      /* 0x054960 move.l -$7ee4(a5), -$7eb4(a5) */
    wr32(m, a5 - 0x7EBCu, rd32(m, a5 - 0x7EECu));                      /* 0x054966 move.l -$7eec(a5), -$7ebc(a5) */
    push_word(m, r, 0x000Au);                                          /* 0x05496C move.w #$a, -(a7) */
    push_long(m, r, 0x00054974u);                                      /* 0x054970 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054974:
    r->a[7] += 2u;                                                     /* 0x054974 addq.l #$2, a7 */
    push_long(m, r, 0x0005497Cu);                                      /* 0x054976 jsr $5fd52.l */
    if (Kk_05FD52(m, r) < 0) return -1;
    push_long(m, r, 0x00054982u);                                      /* 0x05497C jsr $55c0a.l */
    if (Kk_055C0A(m, r) < 0) return -1;
    push_long(m, r, 0x00054988u);                                      /* 0x054982 jsr $5c738.l */
    if (Kk_05C738(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EE4u, 0u);                                         /* 0x054988 clr.l -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, 0u);                                         /* 0x05498C clr.l -$7eec(a5) */
L_054990:
    r->d[5] = set_word(r->d[5], 0x003Cu);                              /* 0x054990 move.w #$3c, d5 */
L_054994:
    push_word(m, r, 0x0001u);                                          /* 0x054994 move.w #$1, -(a7) */
    push_long(m, r, 0x0005499Cu);                                      /* 0x054998 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05499C:
    r->a[7] += 2u;                                                     /* 0x05499C addq.l #$2, a7 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));             /* 0x05499E dbra d5, $54994 */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L_054994;
L_0549A2:
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x80u));     /* 0x0549A2 bset.b #$7, $6316(a5) */
    goto L_054990;                                                     /* 0x0549A8 bra.w $54990 */
}
