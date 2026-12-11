/* ROM 0x073D04: initialize and step sub-object slot A3: set initial velocities, ramp down X velocity, decay Z velocity, spawn projectile every 4th frame, and tail-jump to 0x029BD8. */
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

int Gl_073D04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;
    uint16_t w;

    /* 0x073D04 move.l #$73d42,$4(a3) */
    wr32(m, a3 + 0x0004u, 0x00073D42u);
    /* 0x073D0C move.l #$ffffff60,$14(a3) ; 0x073D14 move.l #$ffffff60,$18(a3) */
    wr32(m, a3 + 0x0014u, 0xFFFFFF60u);
    wr32(m, a3 + 0x0018u, 0xFFFFFF60u);
    /* 0x073D1C move.l $20(a4),$1c(a3) */
    wr32(m, a3 + 0x001Cu, rd32(m, a4 + 0x0020u));
    /* 0x073D22 move.w $14e(a4),d0 ; 0x073D26 lsl.w #$8,d0 ; 0x073D28 move.w d0,$2(a3) */
    w = (uint16_t)(rd16(m, a4 + 0x014Eu) << 8);
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a3 + 0x0002u, w);
    /* 0x073D2C movem.l $140(a4),d0-d1 ; 0x073D32 move.l $10(a4),d2 ; 0x073D36 addi.l #$100,d2 */
    d0 = rd32(m, a4 + 0x0140u);
    d1 = rd32(m, a4 + 0x0144u);
    d2 = rd32(m, a4 + 0x0010u) + 0x00000100u;
    /* 0x073D3C movem.l d0-d2,$8(a3) */
    wr32(m, a3 + 0x0008u, d0);
    wr32(m, a3 + 0x000Cu, d1);
    wr32(m, a3 + 0x0010u, d2);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    /* 0x073D42 subi.l #$8,$14(a3) ; 0x073D4A cmpi.l #$fffffee0,$14(a3) ; 0x073D52 bge.b $73dc4 */
    d0 = rd32(m, a3 + 0x0014u) - 8u;
    wr32(m, a3 + 0x0014u, d0);
    if ((int32_t)d0 < -0x0120) {
        /* 0x073D54 (no capture reaches it yet, not counted) */
        wr32(m, a3 + 0x0014u, 0xFFFFFEE0u);
        wr32(m, a3 + 0x0004u, 0x00073D66u);
    }

    /* 0x073DC4 subi.l #$10,$1c(a3) ; 0x073DCC bpl.b $73dd2 ; 0x073DCE clr.l $1c(a3) */
    d0 = rd32(m, a3 + 0x001Cu) - 0x10u;
    wr32(m, a3 + 0x001Cu, d0);
    if ((int32_t)d0 < 0)
        wr32(m, a3 + 0x001Cu, 0u);

    /* 0x073DD2 movem.l $14(a3),d0-d2 ; 0x073DD8..0x073DE0 add.l dn,$n(a3) */
    d0 = rd32(m, a3 + 0x0014u);
    d1 = rd32(m, a3 + 0x0018u);
    d2 = rd32(m, a3 + 0x001Cu);
    wr32(m, a3 + 0x0008u, rd32(m, a3 + 0x0008u) + d0);
    wr32(m, a3 + 0x000Cu, rd32(m, a3 + 0x000Cu) + d1);
    wr32(m, a3 + 0x0010u, rd32(m, a3 + 0x0010u) + d2);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    /* 0x073DE4 move.b $73(a4),d0 ; 0x073DE8 andi.w #$3,d0 ; 0x073DEC bne.b $73e26 */
    w = (uint16_t)(rd8(m, a4 + 0x0073u) & 0x03u);
    r->d[0] = set_word(r->d[0], w);
    if (w == 0u) {
        /* 0x073DEE..0x073E00 */
        d0 = -(uint32_t)((uint16_t)rd8(m, a5 - 0x7F0Au) << 5);
        d1 = -(uint32_t)((uint16_t)rd8(m, a5 - 0x7F09u) << 5);
        /* 0x073E02..0x073E0A */
        d0 += rd32(m, a3 + 0x0008u);
        d1 += rd32(m, a3 + 0x000Cu);
        d2 = rd32(m, a3 + 0x0010u);
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        /* 0x073E0E moveq #$1e,d3 ; 0x073E10 moveq #$0,d4 ; 0x073E12 jsr $3a606.l */
        r->d[3] = 0x0000001Eu;
        r->d[4] = 0u;
        push_long(m, r, 0x00073E18u);
        if (s03A606(m, r) != 0) {
            /* 0x073E1A..0x073E22 */
            wr32(m, r->a[1] + 0x0018u, 0u);
            wr32(m, r->a[1] + 0x001Cu, 0u);
            wr32(m, r->a[1] + 0x0020u, 0u);
        }
    }

    /* 0x073E26 lea.l $c39de.l,a0 ; 0x073E2C movem.l $8(a3),d0-d2 */
    r->a[0] = 0x000C39DEu;
    r->d[0] = rd32(m, a3 + 0x0008u);
    r->d[1] = rd32(m, a3 + 0x000Cu);
    r->d[2] = rd32(m, a3 + 0x0010u);
    /* 0x073E32 move.w $46(a4),d3 ; 0x073E36 moveq #$0,d5 ; 0x073E38 move.b $2(a3),d5 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[5] = rd8(m, a3 + 0x0002u);
    /* 0x073E3C jmp $29bd8.l */
    return Gl_029BD8(m, r);
}
