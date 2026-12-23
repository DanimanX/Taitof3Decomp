/* ROM 0x016CA6: fighter move code reached through the jump table at 0x016B4C: 0x016CA6. */
#include "kk_auto.h"

int Kk_016CA6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (r->pc == 0x016CB2u) goto L_016CB2;                           /* back from the call, which yielded */
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_016CB8;                     /* 0x016CA6..0x016CAC btst.b #$7, $0(a2) ; bne.b $16cb8 */
    push_long(m, r, 0x016CB2u);                                        /* 0x016CAE jsr $16bea(pc) */
    if (Kk_016BEA(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* yielded inside the callee */
L_016CB2:
    wr16(m, a2 + 0x58u, 0x0006u);                                      /* 0x016CB2 move.w #$6, $58(a2) */
L_016CB8:
    if ((int16_t)rd16(m, a2 + 0x08u) <= 0x48) goto L_016CDC;           /* 0x016CB8..0x016CBE cmpi.w #$48, $8(a2) ; ble.b $16cdc */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x016CC0 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x03u); /* 0x016CC4 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_016CDC;                         /* 0x016CC8 beq.b $16cdc */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x016CCA move.b $67(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[1];    /* 0x016CCE not.b d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((int8_t)(uint8_t)r->d[1] >> 2); /* 0x016CD0 asr.b #$2, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x03u); /* 0x016CD2 andi.b #$3, d1 */
    if ((uint8_t)r->d[1] == 0u) goto L_016CDC;                         /* 0x016CD6 beq.b $16cdc */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & (uint8_t)r->d[0]); /* 0x016CD8 and.b d0, d1 */
    if ((uint8_t)r->d[1] != 0u) { r->pc = 0x016CE6u; return 0; }       /* 0x016CDA bne.b $16ce6 */
L_016CDC:
    r->pc = 0x0058CCu; return 0;                                       /* 0x016CDC jmp $58cc.w */
}
