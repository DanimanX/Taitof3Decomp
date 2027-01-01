/* ROM 0x06416E: execute one object bytecode command from A3 on object A4 via jump table. */
#include "pb_auto.h"

/* ROM 0x064314: if D0.l == 0x40EE, reset object delay counter A4+0x44 to 1. */
static int pb_064314(const f3mem_t *m, f3regs_t *r)
{
    if (r->d[0] == 0x000040EEu) {                   /* 0x064314 cmpi.l #$40ee, d0 */
        wr16(m, r->a[4] + 0x44u, 1u);               /* 0x06431C move.w #$1, $44(a4) */
    }                                               /* 0x06431A bne.b $64322 */
    r->a[7] += 4u;                                  /* 0x064322 rts */
    return 0;
}

int Pb_06416E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint16_t d0w = rd16(m, a3);                     /* 0x06416E move.w (a3)+, d0 */
    uint16_t off;
    uint32_t target;

    a3 += 2u;
    off = rd16(m, 0x0006417Cu + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x064170 move.w $6417c(pc, d0.w*2), d0 */
    r->d[0] = set_word(r->d[0], off);
    /* 0x064174 nop */
    /* 0x064176 nop */
    target = 0x0006417Cu + (uint32_t)(int32_t)(int16_t)off; /* 0x064178 jmp $6417c(pc, d0.w) */

    /* DATA 0x06417C-0x0641AF: 26-word PC-relative jump table read by 0x064170 and jumped via 0x064178 */
    switch (target) {
    case 0x000641B0u: {
        uint32_t a0 = rd32(m, a3);                  /* 0x0641B0 movea.l (a3)+, a0 */
        a3 += 4u;
        wr32(m, a4 + 0x1Cu, a3);                    /* 0x0641B2 move.l a3, $1c(a4) */
        r->a[0] = a0;
        r->a[3] = a3;
        push_long(m, r, 0x000641B8u);               /* 0x0641B6 jsr (a0) */
        if (a0 == 0x00040010u) {
            if (Pb_040010(m, r) < 0) return -1;
        } else {
            return -1;
        }
        a3 = rd32(m, a4 + 0x1Cu);                   /* 0x0641B8 movea.l $1c(a4), a3 */
        break;                                      /* 0x0641BC bra.w $642fc */
    }
    case 0x000641C0u:
        r->d[0] = rd32(m, a3);                      /* 0x0641C0 move.l (a3)+, d0 */
        a3 += 4u;
        push_long(m, r, 0x000641C6u);               /* 0x0641C2 bsr.w $64314 */
        pb_064314(m, r);
        wr32(m, a4 + 0x0Cu, r->d[0]);               /* 0x0641C6 move.l d0, $c(a4) */
        break;                                      /* 0x0641CA bra.w $642fc */
    case 0x000641CEu:
        r->d[0] = rd32(m, a3);                      /* 0x0641CE move.l (a3)+, d0 */
        a3 += 4u;
        push_long(m, r, 0x000641D4u);               /* 0x0641D0 bsr.w $64314 */
        pb_064314(m, r);
        wr32(m, a4 + 0x10u, r->d[0]);               /* 0x0641D4 move.l d0, $10(a4) */
        break;                                      /* 0x0641D8 bra.w $642fc */
    case 0x000641DCu:
        r->d[0] = rd32(m, a3);                      /* 0x0641DC move.l (a3)+, d0 */
        a3 += 4u;
        push_long(m, r, 0x000641E2u);               /* 0x0641DE bsr.w $64314 */
        pb_064314(m, r);
        wr32(m, a4 + 0x14u, r->d[0]);               /* 0x0641E2 move.l d0, $14(a4) */
        break;                                      /* 0x0641E6 bra.w $642fc */
    case 0x000641EAu:
        r->d[0] = rd32(m, a3);                      /* 0x0641EA move.l (a3)+, d0 */
        a3 += 4u;
        push_long(m, r, 0x000641F0u);               /* 0x0641EC bsr.w $64314 */
        pb_064314(m, r);
        wr32(m, a4 + 0x18u, r->d[0]);               /* 0x0641F0 move.l d0, $18(a4) */
        break;                                      /* 0x0641F4 bra.w $642fc */
    case 0x000641F8u:
        a3 = rd32(m, a3);                           /* 0x0641F8 movea.l (a3), a3 */
        break;                                      /* 0x0641FA bra.w $642fc */
    case 0x000641FEu:
        wr16(m, a4 + 0x70u, rd16(m, a3));           /* 0x0641FE move.w (a3)+, $70(a4) */
        a3 += 2u;
        wr16(m, a4 + 0x72u, rd16(m, a3));           /* 0x064202 move.w (a3)+, $72(a4) */
        a3 += 2u;
        wr16(m, a4 + 0x74u, rd16(m, a3));           /* 0x064206 move.w (a3)+, $74(a4) */
        a3 += 2u;
        break;                                      /* 0x06420A bra.w $642fc */
    case 0x0006420Eu:
        wr16(m, a4 + 0x96u, rd16(m, a3));           /* 0x06420E move.w (a3)+, $96(a4) */
        a3 += 2u;
        (void)rd16(m, a3);                          /* 0x064212 tst.w (a3)+ */
        a3 += 2u;
        break;                                      /* 0x064214 bra.w $642fc */
    case 0x00064218u:
        wr16(m, a4 + 0x76u, rd16(m, a3));           /* 0x064218 move.w (a3)+, $76(a4) */
        a3 += 2u;
        wr16(m, a4 + 0x78u, rd16(m, a3));           /* 0x06421C move.w (a3)+, $78(a4) */
        a3 += 2u;
        break;                                      /* 0x064220 bra.w $642fc */
    case 0x00064224u: {
        uint32_t d0 = rd32(m, a3);                  /* 0x064224 move.l (a3)+, d0 */
        uint32_t a0;
        a3 += 4u;
        r->d[0] = d0;
        a0 = rd32(m, a4 + 0x20u) - 4u;              /* 0x064226..0x06422A movea.l $20(a4), a0 ; move.l a3, -(a0) */
        wr32(m, a0, a3);
        wr32(m, a4 + 0x20u, a0);                    /* 0x06422C move.l a0, $20(a4) */
        r->a[0] = a0;
        a3 = d0;                                    /* 0x064230 movea.l d0, a3 */
        break;                                      /* 0x064232 bra.w $642fc */
    }
    case 0x00064236u: {
        uint32_t a0 = rd32(m, a4 + 0x20u);          /* 0x064236 movea.l $20(a4), a0 */
        a3 = rd32(m, a0);                           /* 0x06423A movea.l (a0)+, a3 */
        a0 += 4u;
        wr32(m, a0 - 4u, 0u);                       /* 0x06423C clr.l -$4(a0) */
        wr32(m, a4 + 0x20u, a0);                    /* 0x064240 move.l a0, $20(a4) */
        r->a[0] = a0;
        break;                                      /* 0x064244 bra.w $642fc */
    }
    case 0x00064248u:
        wr16(m, a4 + 0x44u, rd16(m, a3));           /* 0x064248 move.w (a3)+, $44(a4) */
        a3 += 2u;
        goto L_064262;                              /* 0x06424C bra.b $64262 */
    case 0x0006424Eu: {
        uint16_t sub_val;
        int16_t res;
        wr16(m, a4 + 0x44u, rd16(m, a3));           /* 0x06424E move.w (a3)+, $44(a4) */
        a3 += 2u;
        sub_val = rd16(m, a4 + 0xB2u);              /* 0x064252 move.w $b2(a4), d0 */
        r->d[0] = set_word(r->d[0], sub_val);
        res = (int16_t)(rd16(m, a4 + 0x44u) - sub_val); /* 0x064256 sub.w d0, $44(a4) */
        wr16(m, a4 + 0x44u, (uint16_t)res);
        if (res <= 0) {                             /* 0x06425A bgt.b $64262 */
            wr16(m, a4 + 0x44u, 1u);                /* 0x06425C move.w #$1, $44(a4) */
        }
    L_064262:
        a3 += 2u;                                   /* 0x064262 lea.l $2(a3), a3 */
        wr32(m, a4 + 0x08u, rd32(m, a3));           /* 0x064266 move.l (a3)+, $8(a4) */
        a3 += 4u;
        break;                                      /* 0x06426A bra.w $642fc */
    }
    case 0x0006426Eu:                               /* 0x06426E bra.w $642fc */
    case 0x00064272u:                               /* 0x064272 bra.w $642fc */
    case 0x000642BCu:                               /* 0x0642BC bra.w $642fc */
        break;
    case 0x00064276u:
        wr16(m, a4 + 0x86u, rd16(m, a3));           /* 0x064276 move.w (a3)+, $86(a4) */
        a3 += 2u;
        wr16(m, a4 + 0x88u, rd16(m, a3));           /* 0x06427A move.w (a3)+, $88(a4) */
        a3 += 2u;
        wr16(m, a4 + 0x8Au, rd16(m, a3));           /* 0x06427E move.w (a3)+, $8a(a4) */
        a3 += 2u;
        break;                                      /* 0x064282 bra.w $642fc */
    case 0x000642C0u:
        push_word(m, r, rd16(m, a3));               /* 0x0642C0 move.w (a3), -(a7) */
        r->a[3] = a3;
        push_long(m, r, 0x000642C8u);               /* 0x0642C2 jsr $2ff8.l */
        if (Pb_002FF8(m, r) < 0) return -1;
        r->a[7] += 2u;                              /* 0x0642C8 lea.l $2(a7), a7 */
        a3 = r->a[3] + 2u;                          /* 0x0642CC addq.w #$2, a3 */
        break;                                      /* 0x0642CE bra.b $642fc */
    case 0x00064286u: {
        uint16_t v0 = rd16(m, a3);                  /* 0x064286 move.w (a3)+, d0 */
        uint16_t v1;
        a3 += 2u;
        v1 = rd16(m, a3);                           /* 0x064288 move.w (a3)+, d1 */
        a3 += 2u;
        if (rd16(m, a4 + 0xACu) != 0u) {            /* 0x06428A tst.w $ac(a4) */
            v0 = v1;                                /* 0x064290 move.w d1, d0 */
        }                                           /* 0x06428E beq.b $64292 */
        r->d[1] = set_word(r->d[1], v1);
        wr16(m, a4 + 0x46u, (uint16_t)(rd16(m, a4 + 0x46u) + v0)); /* 0x064292 add.w d0, $46(a4) */
        v0 = rd16(m, a3);                           /* 0x064296 move.w (a3)+, d0 */
        a3 += 2u;
        r->d[0] = set_word(r->d[0], v0);
        wr16(m, a4 + 0x4Au, (uint16_t)(rd16(m, a4 + 0x4Au) + v0)); /* 0x064298 add.w d0, $4a(a4) */
        break;                                      /* 0x06429C bra.w $642fc */
    }
    case 0x000642A0u:
        wr16(m, a4 + 0x7Au, rd16(m, a3));           /* 0x0642A0 move.w (a3)+, $7a(a4) */
        a3 += 2u;
        wr16(m, a4 + 0x7Cu, rd16(m, a3));           /* 0x0642A4 move.w (a3)+, $7c(a4) */
        a3 += 2u;
        wr16(m, a4 + 0x7Eu, rd16(m, a3));           /* 0x0642A8 move.w (a3)+, $7e(a4) */
        a3 += 2u;
        break;                                      /* 0x0642AC bra.w $642fc */
    case 0x000642B0u:
        wr16(m, a4 + 0x80u, rd16(m, a3));           /* 0x0642B0 move.w (a3)+, $80(a4) */
        a3 += 2u;
        wr16(m, a4 + 0x82u, rd16(m, a3));           /* 0x0642B4 move.w (a3)+, $82(a4) */
        a3 += 2u;
        break;                                      /* 0x0642B8 bra.w $642fc */
    case 0x000642D0u:
        wr16(m, a4 + 0x52u, rd16(m, a3));           /* 0x0642D0 move.w (a3)+, $52(a4) */
        a3 += 2u;
        if (rd16(m, a4 + 0xACu) != 0u) {            /* 0x0642D4 tst.w $ac(a4) */
            wr16(m, a4 + 0x52u, rd16(m, a3));       /* 0x0642DA move.w (a3), $52(a4) */
        }                                           /* 0x0642D8 beq.b $642de */
        a3 += 2u;                                   /* 0x0642DE addq.w #$2, a3 */
        wr16(m, a4 + 0x54u, rd16(m, a3));           /* 0x0642E0 move.w (a3)+, $54(a4) */
        a3 += 2u;
        break;                                      /* 0x0642E4 bra.b $642fc */
    case 0x000642E6u: {
        uint16_t v0 = rd16(m, a3);                  /* 0x0642E6 move.w (a3)+, d0 */
        a3 += 2u;
        if (rd16(m, a4 + 0xACu) != 0u) {            /* 0x0642E8 tst.w $ac(a4) */
            v0 = (uint16_t)(-(int16_t)v0);          /* 0x0642EE neg.w d0 */
        }                                           /* 0x0642EC beq.b $642f0 */
        r->d[0] = set_word(r->d[0], v0);
        wr16(m, a4 + 0xE6u, v0);                    /* 0x0642F0 move.w d0, $e6(a4) */
        wr16(m, a4 + 0xE8u, rd16(m, a3));           /* 0x0642F4 move.w (a3)+, $e8(a4) */
        a3 += 2u;
        wr16(m, a4 + 0xE4u, rd16(m, a3));           /* 0x0642F8 move.w (a3)+, $e4(a4) */
        a3 += 2u;
        break;
    }
    default:
        return -1;
    }

    wr32(m, a4 + 0x1Cu, a3);                        /* 0x0642FC move.l a3, $1c(a4) */
    r->a[3] = a3;
    if ((rd8(m, a4 + 0x5Fu) & 0x04u) != 0u) {       /* 0x064300 bftst $5e(a4){13:1} */
        uint16_t cnt = rd16(m, a4 + 0x44u);         /* 0x064308 move.w $44(a4), d0 */
        r->d[0] = set_word(r->d[0], cnt);
        if ((int16_t)cnt > 0) {                     /* 0x06430C ble.b $64312 */
            wr16(m, a4 + 0xB6u, (uint16_t)(rd16(m, a4 + 0xB6u) + cnt)); /* 0x06430E add.w d0, $b6(a4) */
        }
    }                                               /* 0x064306 beq.b $64312 */
    r->a[7] += 4u;                                  /* 0x064312 rts */
    return 0;
}
