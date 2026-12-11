/* ROM 0x0740DA: initialize and step sub-object slot A3, spawn projectile every 4th frame, ramp velocities, and branch to 0x0741E2. */
#include "gl_auto.h"

/* 0x03A606: allocate one of 0x30 0x80-byte records from 0x41C608 / 0x41DE08. */
static int s03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7;
    uint8_t nb;

    push_long(m, r, r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x620Du);
    wr8(m, a5 + 0x620Du, nb);
    if ((nb & 0x80u) != 0u) {
        r->a[1] = 0x0041DE08u;
        d7 = 0x002Fu;
        for (;;) {
            r->a[1] -= 0x80u;
            if (rd16(m, r->a[1]) == 0u)
                goto found;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        r->a[1] = 0x0041C608u;
        d7 = 0x002Fu;
        for (;;) {
            if (rd16(m, r->a[1]) == 0u)
                goto found;
            r->a[1] += 0x80u;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;

found:
    wr16(m, r->a[1], (uint16_t)r->d[3]);
    wr32(m, r->a[1] + 4u,
         rd32(m, 0x0394B4u + (uint32_t)(uint16_t)r->d[3] * 4u));
    wr32(m, r->a[1] + 0x08u, r->d[0]);
    wr32(m, r->a[1] + 0x0Cu, r->d[1]);
    wr32(m, r->a[1] + 0x10u, r->d[2]);
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    wr32(m, r->a[1] + 0x3Cu, 0u);
    wr16(m, r->a[1] + 0x34u, 0u);
    wr16(m, r->a[1] + 0x3Au, 0u);
    wr16(m, r->a[1] + 0x24u, 0x07FFu);
    wr16(m, r->a[1] + 0x26u, 0x07FFu);
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 1;
}

int Gl_0740DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;
    uint16_t w;

    /* 0x0740DA move.l #$74114,$4(a3) */
    wr32(m, a3 + 0x0004u, 0x00074114u);
    /* 0x0740E2 move.l #$ffffff40,$14(a3) ; 0x0740EA move.l #$ffffff40,$18(a3) */
    wr32(m, a3 + 0x0014u, 0xFFFFFF40u);
    wr32(m, a3 + 0x0018u, 0xFFFFFF40u);
    /* 0x0740F2 move.l $20(a4),$1c(a3) ; 0x0740F8 move.w $17e(a4),$2(a3) */
    wr32(m, a3 + 0x001Cu, rd32(m, a4 + 0x0020u));
    wr16(m, a3 + 0x0002u, rd16(m, a4 + 0x017Eu));
    /* 0x0740FE movem.l $170(a4),d0-d1 ; 0x074104 move.l $10(a4),d2 ; 0x074108 addi.l #$300,d2 */
    d0 = rd32(m, a4 + 0x0170u);
    d1 = rd32(m, a4 + 0x0174u);
    d2 = rd32(m, a4 + 0x0010u) + 0x00000300u;
    /* 0x07410E movem.l d0-d2,$8(a3) */
    wr32(m, a3 + 0x0008u, d0);
    wr32(m, a3 + 0x000Cu, d1);
    wr32(m, a3 + 0x0010u, d2);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    /* 0x074114 move.b $73(a4),d0 ; 0x074118 andi.w #$3,d0 ; 0x07411C bne.b $74156 */
    w = (uint16_t)(((uint16_t)(r->d[0] & 0xFF00u) | rd8(m, a4 + 0x0073u)) & 0x03u);
    r->d[0] = set_word(r->d[0], w);
    if (w == 0u) {
        /* 0x07411E..0x074130 */
        d0 = (uint32_t)((int32_t)(int16_t)((int16_t)(int8_t)rd8(m, a5 - 0x7F0Au) << 6));
        d1 = (uint32_t)((int32_t)(int16_t)((int16_t)(int8_t)rd8(m, a5 - 0x7F09u) << 6));
        /* 0x074132..0x07413A */
        d0 += rd32(m, a3 + 0x0008u);
        d1 += rd32(m, a3 + 0x000Cu);
        d2 = rd32(m, a3 + 0x0010u);
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        /* 0x07413E moveq #$1e,d3 ; 0x074140 moveq #$0,d4 ; 0x074142 jsr $3a606.l */
        r->d[3] = 0x0000001Eu;
        r->d[4] = 0u;
        push_long(m, r, 0x00074148u);
        if (s03A606(m, r) != 0) {
            /* 0x07414A..0x074152 */
            wr32(m, r->a[1] + 0x0018u, 0u);
            wr32(m, r->a[1] + 0x001Cu, 0u);
            wr32(m, r->a[1] + 0x0020u, 0u);
        }
    }

    /* 0x074156 addi.l #$4,$14(a3) ; 0x07415E cmpi.l #$ffffff80,$14(a3) ; 0x074166 ble.b $74170 */
    d0 = rd32(m, a3 + 0x0014u) + 4u;
    wr32(m, a3 + 0x0014u, d0);
    if ((int32_t)d0 > -0x0080) {
        /* 0x074168 (no capture reaches it yet, not counted) */
        wr32(m, a3 + 0x0014u, 0xFFFFFF80u);
    }

    /* 0x074170 addi.l #$4,$18(a3) ; 0x074178 cmpi.l #$ffffff80,$18(a3) ; 0x074180 ble.w $741e2 */
    d0 = rd32(m, a3 + 0x0018u) + 4u;
    wr32(m, a3 + 0x0018u, d0);
    if ((int32_t)d0 > -0x0080) {
        /* 0x074184 (no capture reaches it yet, not counted) */
        wr32(m, a3 + 0x0018u, 0xFFFFFF80u);
        wr32(m, a3 + 0x0004u, 0x00074198u);
    }

    /* 0x074180 / 0x074194 -> 0x0741E2 */
    return Gl_0741E2(m, r);
}
