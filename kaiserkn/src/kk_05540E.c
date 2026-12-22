/* ROM 0x05540E: music 0x214 and fade 3, then wait 2 frames (yields) */
#include "kk_auto.h"

/* ROM 0x048196: colors of the 4 layers from the 4 digits of D0 */
static int sKk_048196(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->d[4]);                                          /* 0x048196 movem.l d2-d4, -(a7) */
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    r->d[4] = 3u;                                                      /* 0x04819A moveq #$3, d4 */
    r->a[0] = 0x0062B000u;                                             /* 0x04819C lea.l $62b000.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x0481A2 adda.w -$7ef8(a5), a0 */
L_0481A6:
    r->d[0] = set_word(r->d[0], (uint16_t)(((uint16_t)r->d[0] << 4) | ((uint16_t)r->d[0] >> 12))); /* 0x0481A6 rol.w #$4, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x0481A8 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x000Fu)); /* 0x0481AA..0x0481AE andi.w #$f, d1 ; beq.b $481d0 */
    if ((uint16_t)r->d[1] == 0u) goto L_0481D0;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[0]));                     /* 0x0481B0 move.w (a0), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFF0u)); /* 0x0481B2 andi.w #$fff0, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] | (uint16_t)r->d[2])); /* 0x0481B6 or.w d2, d1 */
    r->d[3] = set_word(r->d[3], 0x00DFu);                              /* 0x0481B8 move.w #$df, d3 */
L_0481BC:
    wr16(m, r->a[0], (uint16_t)r->d[1]);                               /* 0x0481BC move.w d1, (a0)+ */
    r->a[0] += 2u;
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));             /* 0x0481BE dbra d3, $481bc */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_0481BC;
    r->a[0] += 0x40u;                                                  /* 0x0481C2 lea.l $40(a0), a0 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));             /* 0x0481C6 dbra d4, $481a6 */
    if ((uint16_t)r->d[4] != 0xFFFFu) goto L_0481A6;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0481CA movem.l (a7)+, d2-d4 */
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0481CE rts  */
    return 0;
L_0481D0:
    r->a[0] += 0x200u;                                                 /* 0x0481D0 lea.l $200(a0), a0 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));             /* 0x0481D4 dbra d4, $481a6 */
    if ((uint16_t)r->d[4] != 0xFFFFu) goto L_0481A6;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0481D8 movem.l (a7)+, d2-d4 */
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0481DC rts  */
    return 0;
}


int Kk_05540E(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x0005540Eu: goto L_05540E;
    case 0x0005542Au: goto L_05542A;
    case 0x00055422u: goto L_055422;
    default: goto L_05540E;
    }

L_05540E:
    r->d[0] = set_word(r->d[0], 0x0214u);                              /* 0x05540E move.w #$214, d0 */
    push_long(m, r, 0x00055418u);                                      /* 0x055412 jsr $48196.l */
    if (sKk_048196(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0003u);                              /* 0x055418 move.w #$3, d0 */
    push_long(m, r, 0x00055422u);                                      /* 0x05541C jsr $5fd28.l */
    if (Kk_05FD28(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_055422:
    push_word(m, r, 0x0002u);                                          /* 0x055422 move.w #$2, -(a7) */
    push_long(m, r, 0x0005542Au);                                      /* 0x055426 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05542A:
    r->a[7] += 2u;                                                     /* 0x05542A addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05542C rts  */
    return 0;
}
