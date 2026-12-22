#include "kk_auto.h"

/* ROM 0x086AF8: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_086AF8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00086AF8u: goto L086AF8;
    case 0x00086B04u: goto L086B04;
    case 0x00086B0Cu: goto L086B0C;
    case 0x00086B42u: goto L086B42;
    case 0x00086B4Au: goto L086B4A;
    default: return -1;
    }
L086AF8:
    /* 0x086AF8 move.l #$1ff01ff, d2 */ r->d[2] = 0x01FF01FFu;
    /* 0x086AFE tst.b -$7efa(a5) */ take = rd8(m, r->a[5] - 0x7EFAu) != 0u;
    /* 0x086B02 bne.b $86b42 */ if (take) goto L086B42;
L086B04:
    /* 0x086B04 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x086B08 jsr $a86.w */ push_long(m, r, 0x00086B0Cu); r->pc = 0xA86u; return 0;
L086B0C:
    /* 0x086B0C addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x086B0E lea.l $624400.l, a0 */ r->a[0] = 0x00624400u;
    /* 0x086B14 adda.w -$7ef8(a5), a0 */ r->a[0] = r->a[0] + (int16_t)rd16(m, r->a[5] - 0x7EF8u);
    /* 0x086B18 lea.l $4000(a0), a1 */ r->a[1] = r->a[0] + 0x4000u;
    /* 0x086B1C lea.l $6000(a0), a2 */ r->a[2] = r->a[0] + 0x6000u;
    /* 0x086B20 lea.l $41a004.l, a3 */ r->a[3] = 0x0041A004u;
    /* 0x086B26 lea.l $388(a3), a4 */ r->a[4] = r->a[3] + 0x388u;
    /* 0x086B2A lea.l $1c4(a3), a6 */ r->a[6] = r->a[3] + 0x1C4u;
    /* 0x086B2E move.w #$6f, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x6Fu);
L086B32:
    /* 0x086B32 move.l (a3)+, d1 */ r->d[1] = rd32(m, r->a[3]); r->a[3] += 4u;
    /* 0x086B34 move.l (a4)+, (a1)+ */ wr32(m, r->a[1], rd32(m, r->a[4])); r->a[4] += 4u; r->a[1] += 4u;
    /* 0x086B36 and.l d2, d1 */ r->d[1] = r->d[1] & r->d[2];
    /* 0x086B38 move.l d1, (a0)+ */ wr32(m, r->a[0], r->d[1]); r->a[0] += 4u;
    /* 0x086B3A move.l (a6)+, (a2)+ */ wr32(m, r->a[2], rd32(m, r->a[6])); r->a[6] += 4u; r->a[2] += 4u;
    /* 0x086B3C dbra d0, $86b32 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] - 1u); if ((uint16_t)r->d[0] != 0xFFFFu) goto L086B32;
    /* 0x086B40 bra.b $86b04 */ goto L086B04;
L086B42:
    /* 0x086B42 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x086B46 jsr $a86.w */ push_long(m, r, 0x00086B4Au); r->pc = 0xA86u; return 0;
L086B4A:
    /* 0x086B4A addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x086B4C lea.l $624400.l, a0 */ r->a[0] = 0x00624400u;
    /* 0x086B52 move.w -$7ef8(a5), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[5] - 0x7EF8u));
    /* 0x086B56 addi.w #$1c0, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x1C0u);
    /* 0x086B5A adda.w d0, a0 */ r->a[0] = r->a[0] + (int16_t)(uint16_t)r->d[0];
    /* 0x086B5C lea.l $4000(a0), a1 */ r->a[1] = r->a[0] + 0x4000u;
    /* 0x086B60 lea.l $6000(a0), a2 */ r->a[2] = r->a[0] + 0x6000u;
    /* 0x086B64 lea.l $41a1c4.l, a3 */ r->a[3] = 0x0041A1C4u;
    /* 0x086B6A lea.l $388(a3), a4 */ r->a[4] = r->a[3] + 0x388u;
    /* 0x086B6E lea.l $1c4(a3), a6 */ r->a[6] = r->a[3] + 0x1C4u;
    /* 0x086B72 move.w #$6f, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x6Fu);
L086B76:
    /* 0x086B76 move.l -(a3), d1 */ r->a[3] -= 4u; r->d[1] = rd32(m, r->a[3]);
    /* 0x086B78 move.l -(a4), -(a1) */ r->a[4] -= 4u; r->a[1] -= 4u; wr32(m, r->a[1], rd32(m, r->a[4]));
    /* 0x086B7A and.l d2, d1 */ r->d[1] = r->d[1] & r->d[2];
    /* 0x086B7C move.l d1, -(a0) */ r->a[0] -= 4u; wr32(m, r->a[0], r->d[1]);
    /* 0x086B7E move.l -(a6), -(a2) */ r->a[6] -= 4u; r->a[2] -= 4u; wr32(m, r->a[2], rd32(m, r->a[6]));
    /* 0x086B80 dbra d0, $86b76 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] - 1u); if ((uint16_t)r->d[0] != 0xFFFFu) goto L086B76;
    /* 0x086B84 bra.b $86b42 */ goto L086B42;
}
