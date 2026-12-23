/* ROM 0x0209B4: task segment; scroll D3 using 0x001FFA RNG, draw sprite frames from (A3) table via 0x003E34, and yield each frame via jsr $A86. */
#include "kk_auto.h"

/* The callee refused: the ROM writes an error code and hangs at 0x003E26 (D0 not a sprite code) or 0x003E30 (list full) */
static int sprite_error(const f3mem_t *m, f3regs_t *r)
{
    r->pc = (uint16_t)r->d[0] >= 0x1527u ? 0x003E1Eu : 0x003E28u;
    return Kk_003E1E(m, r);
}

int Kk_0209B4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint32_t tmp;
    int i;

    switch (r->pc) {
    case 0x000209B4u:
        goto L_0209B4;
    case 0x00020A0Au:
        goto L_020A0A;
    default:
        return -1;
    }

L_0209B4:
    /* 0x0209B4  moveq #$0, d7 */
    r->d[7] = 0u;
L_0209B6:
    /* 0x0209B6  jsr $1ffa.w */
    push_long(m, r, 0x000209BAu);
    Kk_001FFA(m, r);
    /* 0x0209BA  andi.w #$3, d0 */
    d0w = (uint16_t)(r->d[0] & 0x0003u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x0209BE  beq.b $209b6 */
    if (d0w == 0u)
        goto L_0209B6;
    /* 0x0209C0  swap d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);
    /* 0x0209C2  clr.w d0 */
    r->d[0] &= 0xFFFF0000u;
    /* 0x0209C4  lsr.l #$4, d0 */
    r->d[0] >>= 4;
    /* 0x0209C6  neg.l d0 */
    r->d[0] = 0u - r->d[0];
    /* 0x0209C8  move.l d0, d1 */
    r->d[1] = r->d[0];

L_0209CA:
    /* 0x0209CA  swap d3 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);
    /* 0x0209CC  add.l d1, d3 */
    r->d[3] += r->d[1];
    /* 0x0209CE  swap d3 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);
    /* 0x0209D0  cmpi.w #$60, d7 ; 0x0209D4  beq.b $20a1a */
    if ((r->d[7] & 0xFFFFu) == 0x0060u) {
        push_long(m, r, 0x00020A1Eu);                    /* 0x020A1A jsr $cfe.w (task ends) */
        r->pc = 0x00000CFEu;
        return 0;
    }
    /* 0x0209D6  cmpi.w #$40, d7 ; 0x0209DA  ble.b $209e2 */
    if ((int16_t)(r->d[7] & 0xFFFFu) > 0x0040) {
        /* 0x0209DC  btst.b #$0, d7 ; 0x0209E0  bne.b $20a02 */
        if ((r->d[7] & 1u) != 0u)
            goto L_020A02;
    }

L_0209E2:
    /* 0x0209E2  move.w d6, d0 */
    d0w = (uint16_t)(r->d[6] & 0xFFFFu);
    /* 0x0209E4  lsr.w #$3, d0 */
    d0w >>= 3;
    /* 0x0209E6  add.w d0, d0 */
    d0w = (uint16_t)(d0w + d0w);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x0209E8  move.w (a3, d0.w), d0 */
    d0w = rd16(m, r->a[3] + (uint32_t)(int32_t)(int16_t)d0w);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x0209EC  bpl.b $209f2 */
    if ((d0w & 0x8000u) != 0u) {
        /* 0x0209EE  moveq #$0, d6 */
        r->d[6] = 0u;
        /* 0x0209F0  bra.b $209e2 */
        goto L_0209E2;
    }
    /* 0x0209F2  addi.w #$12b1, d0 */
    d0w = (uint16_t)(d0w + 0x12B1u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x0209F6  movem.l d1-d7, -(a7) */
    for (i = 7; i >= 1; i--)
        push_long(m, r, r->d[i]);
    /* 0x0209FA  jsr $3e34.w */
    push_long(m, r, 0x000209FEu);
    if (Kk_003E34(m, r) < 0) return sprite_error(m, r);
    /* 0x0209FE  movem.l (a7)+, d1-d7 */
    for (i = 1; i <= 7; i++) {
        tmp = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[i] = tmp;
    }

L_020A02:
    /* 0x020A02  move.w #$1, -(a7) */
    push_word(m, r, 1u);
    /* 0x020A06  jsr $a86.w */
    push_long(m, r, 0x00020A0Au);
    r->pc = 0x000A86u;
    return 0;

L_020A0A:
    /* 0x020A0A  addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x020A0C  btst.b #$0, $13a9(a5) ; 0x020A12  bne.b $209e2 */
    if ((rd8(m, r->a[5] + 0x13A9u) & 1u) != 0u)
        goto L_0209E2;
    /* 0x020A14  addq.w #$1, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) + 1u);
    /* 0x020A16  addq.w #$1, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((r->d[7] & 0xFFFFu) + 1u);
    /* 0x020A18  bra.b $209ca */
    goto L_0209CA;
}
