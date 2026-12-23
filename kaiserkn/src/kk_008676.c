/* ROM 0x008676: menu item with a list of texts at A1 (shift, mask, texts, 0xFF): step the bits of A5+0x3156 / 0x3160 with left and right and print the text; Z on entry = the item is selected. An empty text means that the value does not exist (0x0086CC): no list of the game has one */
#include "kk_auto.h"

int Kk_008676(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00008676u: goto L_008676;
    case 0x00008678u: goto L_008678;
    default: return -1;
    }

L_008676:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->sr & 0x1Fu));            /* 0x008676 move.w ccr, d0 */
L_008678:
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x3160u));                /* 0x008678 move.w $3160(a5), d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x00867C swap d2 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x3156u));                /* 0x00867E move.w $3156(a5), d2 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, r->a[1]);               /* 0x008682 move.b (a1)+, d4 */
    r->a[1] += 1u;
    { const uint32_t n = r->d[4] & 31u; r->d[2] = (r->d[2] >> n) | (r->d[2] << ((32u - n) & 31u)); } /* 0x008684 ror.l d4, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[2]);                    /* 0x008686 move.w d2, d3 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[1]);               /* 0x008688 move.b (a1), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)~((uint8_t)r->d[1]);  /* 0x00868A not.b d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[2] & (uint8_t)r->d[1]); /* 0x00868C and.b d1, d2 */
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | (r->d[0] & 0x1Fu));         /* 0x00868E..0x008690 move.w d0, ccr ; bne.b $86b8 */
    if ((~r->sr & 4u) != 0u) goto L_0086B8;
    push_long(m, r, 0x00008696u);                                      /* 0x008692 jsr $93ac(pc) */
    if (Kk_0093AC(m, r) < 0) return -1;
    if ((r->d[0] & 0x4u) != 0u) goto L_00869E;                         /* 0x008696..0x00869A btst.b #$2, d0 ; bne.b $869e */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + 0x01u); /* 0x00869C addq.b #$1, d3 */
L_00869E:
    if ((r->d[0] & 0x8u) != 0u) goto L_0086A6;                         /* 0x00869E..0x0086A2 btst.b #$3, d0 ; bne.b $86a6 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] - 0x01u); /* 0x0086A4 subq.b #$1, d3 */
L_0086A6:
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] & rd8(m, r->a[1])); /* 0x0086A6 and.b (a1), d3 */
    r->d[1] = r->d[2];                                                 /* 0x0086A8 move.l d2, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] | (uint8_t)r->d[3]); /* 0x0086AA or.b d3, d1 */
    { const uint32_t n = r->d[4] & 31u; r->d[1] = (r->d[1] << n) | (r->d[1] >> ((32u - n) & 31u)); } /* 0x0086AC rol.l d4, d1 */
    wr16(m, a5 + 0x3156u, (uint16_t)r->d[1]);                          /* 0x0086AE move.w d1, $3156(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x0086B2 swap d1 */
    wr16(m, a5 + 0x3160u, (uint16_t)r->d[1]);                          /* 0x0086B4 move.w d1, $3160(a5) */
L_0086B8:
    r->a[2] = r->a[1];                                                 /* 0x0086B8 movea.l a1, a2 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[3];              /* 0x0086BA move.b d3, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & rd8(m, r->a[1])); /* 0x0086BC..0x0086BE and.b (a1)+, d1 ; beq.b $86da */
    r->a[1] += 1u;
    if ((uint8_t)r->d[1] == 0u) goto L_0086DA;
L_0086C0:
    r->a[1] += 1u;                                                     /* 0x0086C0..0x0086C2 tst.b (a1)+ ; bne.b $86c0 */
    if (rd8(m, r->a[1] - 1u) != 0u) goto L_0086C0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] - 0x01u); /* 0x0086C4..0x0086C6 subq.b #$1, d1 ; bne.b $86c0 */
    if ((uint8_t)r->d[1] != 0u) goto L_0086C0;
    if (rd8(m, r->a[1]) != 0u) goto L_0086DA;                          /* 0x0086C8..0x0086CA tst.b (a1) ; bne.b $86da */
    r->a[1] = r->a[2];                                                 /* 0x0086CC movea.l a2, a1 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + 0x01u); /* 0x0086CE addq.b #$1, d3 */
    if ((r->d[0] & 0x4u) == 0u) goto L_0086A6;                         /* 0x0086D0..0x0086D4 btst.b #$2, d0 ; beq.b $86a6 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] - 0x02u); /* 0x0086D6 subq.b #$2, d3 */
    goto L_0086A6;                                                     /* 0x0086D8 bra.b $86a6 */
L_0086DA:
    r->d[6] = set_word(r->d[6], 0x8500u);                              /* 0x0086DA move.w #$8500, d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[1]);               /* 0x0086DE..0x0086E0 move.b (a1)+, d6 ; beq.b $86e6 */
    r->a[1] += 1u;
    if ((uint8_t)r->d[6] == 0u) goto L_0086E6;
    r->a[0] -= 2u;                                                     /* 0x0086E2 move.w d6, -(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[6]);
    goto L_0086DA;                                                     /* 0x0086E4 bra.b $86da */
L_0086E6:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0086E6 rts  */
    return 0;
}
