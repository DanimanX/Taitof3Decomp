#include "kk_auto.h"

/* ROM 0x08A09A: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_08A09A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x0008A09Au: goto L08A09A;
    case 0x0008A0A0u: goto L08A0A0;
    case 0x0008A0A8u: goto L08A0A8;
    case 0x0008A0B0u: goto L08A0B0;
    case 0x0008A0B8u: goto L08A0B8;
    case 0x0008A0C0u: goto L08A0C0;
    case 0x0008A0C8u: goto L08A0C8;
    case 0x0008A100u: goto L08A100;
    case 0x0008A112u: goto L08A112;
    case 0x0008A116u: goto L08A116;
    case 0x0008A11Eu: goto L08A11E;
    case 0x0008A122u: goto L08A122;
    case 0x0008A134u: goto L08A134;
    case 0x0008A138u: goto L08A138;
    case 0x0008A140u: goto L08A140;
    default: return -1;
    }
L08A09A:
    /* 0x08A09A lea.l $8a05a(pc), a1 */ r->a[1] = 0x0008A05Au;
    /* 0x08A09E bra.b $8a0ce */ goto L08A0CE;
L08A0A0:
    /* 0x08A0A0 move.w #$2a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x2Au);
    /* 0x08A0A4 jsr $a86.w */ push_long(m, r, 0x0008A0A8u); r->pc = 0xA86u; return 0;
L08A0A8:
    /* 0x08A0A8 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A0AA lea.l $8a06a(pc), a1 */ r->a[1] = 0x0008A06Au;
    /* 0x08A0AE bra.b $8a0ce */ goto L08A0CE;
L08A0B0:
    /* 0x08A0B0 move.w #$3a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x3Au);
    /* 0x08A0B4 jsr $a86.w */ push_long(m, r, 0x0008A0B8u); r->pc = 0xA86u; return 0;
L08A0B8:
    /* 0x08A0B8 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A0BA lea.l $8a07a(pc), a1 */ r->a[1] = 0x0008A07Au;
    /* 0x08A0BE bra.b $8a0ce */ goto L08A0CE;
L08A0C0:
    /* 0x08A0C0 move.w #$4c, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x4Cu);
    /* 0x08A0C4 jsr $a86.w */ push_long(m, r, 0x0008A0C8u); r->pc = 0xA86u; return 0;
L08A0C8:
    /* 0x08A0C8 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A0CA lea.l $8a08a(pc), a1 */ r->a[1] = 0x0008A08Au;
L08A0CE:
    /* 0x08A0CE link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x08A0D2 move.l #$1a00000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x01A00000u);
    /* 0x08A0DA move.w (a1)+, -$1c(a6) */ wr16(m, r->a[6] - 0x1Cu, rd16(m, r->a[1])); r->a[1] += 2u;
    /* 0x08A0DE clr.w -$1a(a6) */ wr16(m, r->a[6] - 0x1Au, 0u);
    /* 0x08A0E2 move.w (a1)+, -$16(a6) */ wr16(m, r->a[6] - 0x16u, rd16(m, r->a[1])); r->a[1] += 2u;
    /* 0x08A0E6 move.w (a1)+, -$18(a6) */ wr16(m, r->a[6] - 0x18u, rd16(m, r->a[1])); r->a[1] += 2u;
    /* 0x08A0EA move.w (a1)+, -$14(a6) */ wr16(m, r->a[6] - 0x14u, rd16(m, r->a[1])); r->a[1] += 2u;
    /* 0x08A0EE clr.w -$12(a6) */ wr16(m, r->a[6] - 0x12u, 0u);
    /* 0x08A0F2 movea.l (a1)+, a0 */ r->a[0] = rd32(m, r->a[1]); r->a[1] += 4u;
    /* 0x08A0F4 move.l (a1)+, -$10(a6) */ wr32(m, r->a[6] - 0x10u, rd32(m, r->a[1])); r->a[1] += 4u;
    /* 0x08A0F8 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A0FC jsr $87514(pc) */ push_long(m, r, 0x0008A100u); r->pc = 0x00087514u; return 0;
L08A100:
    /* 0x08A100 subi.l #$20000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) - 0x00020000u);
    /* 0x08A108 move.l -$20(a6), d0 */ r->d[0] = rd32(m, r->a[6] - 0x20u);
    /* 0x08A10C cmp.l -$14(a6), d0 */ take = (int32_t)(r->d[0]) <= (int32_t)(rd32(m, r->a[6] - 0x14u));
    /* 0x08A110 ble.b $8a122 */ if (take) goto L08A122;
L08A112:
    /* 0x08A112 jsr $8a144(pc) */ push_long(m, r, 0x0008A116u); r->pc = 0x0008A144u; return 0;
L08A116:
    /* 0x08A116 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A11A jsr $a86.w */ push_long(m, r, 0x0008A11Eu); r->pc = 0xA86u; return 0;
L08A11E:
    /* 0x08A11E addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A120 bra.b $8a100 */ goto L08A100;
L08A122:
    /* 0x08A122 move.l -$14(a6), -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x14u));
    /* 0x08A128 movea.l -$10(a6), a0 */ r->a[0] = rd32(m, r->a[6] - 0x10u);
    /* 0x08A12C lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A130 jsr $87514(pc) */ push_long(m, r, 0x0008A134u); r->pc = 0x00087514u; return 0;
L08A134:
    /* 0x08A134 jsr $8a144(pc) */ push_long(m, r, 0x0008A138u); r->pc = 0x0008A144u; return 0;
L08A138:
    /* 0x08A138 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A13C jsr $a86.w */ push_long(m, r, 0x0008A140u); r->pc = 0xA86u; return 0;
L08A140:
    /* 0x08A140 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A142 bra.b $8a134 */ goto L08A134;
}
