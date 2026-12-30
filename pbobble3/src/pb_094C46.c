/* ROM 0x094C46: enqueue attract/gameplay palette list (0x0962C8), assign player character indices (0x094E10), start BGM 0xB5 (0x08CAE8), and advance state. */
#include "pb_auto.h"

/* 0x003E42 (no capture reaches it yet, not counted): stop an active FM/PSG voice slot tracked at A5-0x1B54[ch&0x7F] via 0x0486 and 0x0382 packets. */
static int Pb_003E42_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint32_t d0 = rd8(m, a0) & 0x7Fu;               /* 0x003E42-0x003E46 moveq #$0, d0 ; move.b (a0), d0 ; andi.b #$7f, d0 */
    uint8_t d2b;

    a2 = a5 - 0x1B54u;                              /* 0x003E4A lea.l -$1b54(a5), a2 */
    d2b = rd8(m, a2 + d0);                          /* 0x003E4E move.b (a2, d0.w), d2 */
    r->d[0] = d0;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
    r->a[2] = a2;

    if (d2b != 0u) {                                /* 0x003E52 beq.b $3e78 */
        wr8(m, a2 + d0, 0u);                        /* 0x003E54 clr.b (a2, d0.w) */

        a2 = a5 - 0x1AD4u;                          /* 0x003E58 lea.l -$1ad4(a5), a2 */
        wr16(m, a2, 0x0486u);                       /* 0x003E5C move.w #$486, (a2)+ */
        a2 += 2u;
        wr8(m, a2, d2b);                            /* 0x003E60 move.b d2, (a2)+ */
        a2 += 1u;
        wr8(m, a2, 0u);                             /* 0x003E62 move.b #$0, (a2)+ */
        a2 += 1u;
        r->a[2] = a2;
        push_long(m, r, 0x00003E6Au);               /* 0x003E66 bsr.w $3c32 */
        if (Pb_003C32(m, r) < 0) {
            return -1;
        }

        a2 = a5 - 0x1AD4u;                          /* 0x003E6A lea.l -$1ad4(a5), a2 */
        wr16(m, a2, 0x0382u);                       /* 0x003E6E move.w #$382, (a2)+ */
        a2 += 2u;
        wr8(m, a2, d2b);                            /* 0x003E72 move.b d2, (a2)+ */
        a2 += 1u;
        r->a[2] = a2;
        push_long(m, r, 0x00003E78u);               /* 0x003E74 bsr.w $3c32 */
        if (Pb_003C32(m, r) < 0) {
            return -1;
        }
    }

    r->a[7] += 4u;                                  /* 0x003E78 rts */
    return 0;
}

/* ROM 0x003E00: stop sound command slot arg0 via dispatch table at 0x003E38. */
static int Pb_003E00_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t save_sp = sp - 24u;
    uint32_t a0, a1;
    uint16_t idx, d1w;
    int16_t disp;
    uint32_t target;

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    idx = rd16(m, save_sp + 0x1Cu);                 /* 0x003E04 move.w $1c(a7), d0 */
    a1 = 0x00C00000u;                               /* 0x003E08 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);   /* 0x003E0E-0x003E12 move.w $480(a1), d1 ; lsr.w #$1, d1 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x003E18 movea.l (a0, d0.w*4), a0 */

    r->d[0] = rd8(m, a0);                           /* 0x003E1C-0x003E1E moveq #$0, d0 ; move.b (a0)+, d0 */
    a0 += 1u;
    disp = (int16_t)rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2)); /* 0x003E20 */
    r->d[0] = (uint16_t)disp;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->a[0] = a0;
    r->a[1] = a1;

    target = (uint32_t)((int32_t)0x00003E38u + (int32_t)disp);
    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch (target) {
    case 0x00003E42u:
        if (Pb_003E42_helper(m, r) < 0) {
            return -1;
        }
        break;
    case 0x00003E7Au:
        if (Pb_003E7A(m, r) < 0) {
            return -1;
        }
        break;
    case 0x00003EAAu:
        /* 0x003EAA (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    wr16(m, a1 + 0x0480u, (uint16_t)(r->d[1] + r->d[1])); /* 0x003E2C-0x003E2E add.w d1, d1 ; move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

/* ROM 0x08CAE8: switch active BGM id at A5+0x2EDE to word arg0 (stopping previous via 0x003E00 and starting new via Pb_003C72). */
static int Pb_08CAE8_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x08CAE8 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 8u;
    uint16_t d0w, d1w;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                              /* 0x08CAEC movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0w = rd16(m, a6_frame + 8u);                   /* 0x08CAF0 move.w $8(a6), d0 */
    d1w = rd16(m, a5 + 0x2EDEu);                    /* 0x08CAF4 move.w $2ede(a5), d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;

    if ((int16_t)d1w >= 0) {                        /* 0x08CAF8 bmi.b $8cb0a */
        if (d0w == d1w) {                           /* 0x08CAFA-0x08CAFC cmp.w d1, d0 ; beq.b $8cb1a */
            goto done;
        }
        push_word(m, r, d1w);                       /* 0x08CAFE move.w d1, -(a7) */
        push_long(m, r, 0x0008CB06u);               /* 0x08CB00 jsr $3e00.l */
        if (Pb_003E00_helper(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                              /* 0x08CB06 lea.l $2(a7), a7 */
    }

    wr16(m, a5 + 0x2EDEu, d0w);                     /* 0x08CB0A move.w d0, $2ede(a5) */
    push_word(m, r, d0w);                           /* 0x08CB0E move.w d0, -(a7) */
    push_long(m, r, 0x0008CB16u);                   /* 0x08CB10 jsr $3c72.l */
    if (Pb_003C72(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                  /* 0x08CB16 lea.l $2(a7), a7 */

done:
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08CB1A movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08CB1E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08CB20 rts */
    return 0;
}

/* ROM 0x094E10: initialize P1/P2 character slots A5+0x3038/A5+0x303A from cursor bytes 0x41F858/0x41F859 and mode flags. */
static int Pb_094E10_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x00094EB4u;                      /* 0x094E1C lea.l $94eb4(pc), a0 */
    uint32_t d0 = r->d[0];
    uint32_t d1 = (r->d[1] & 0xFFFF0000u);          /* 0x094E22 move.w #$0, d1 */
    uint32_t d2 = (r->d[2] & 0xFFFF0000u) | 7u;     /* 0x094E26 move.w #$7, d2 */
    uint32_t d7 = 0u;                               /* 0x094E20 moveq #$0, d7 */
    uint16_t mode;

    mode = rd16(m, a5 + 0x302Cu);                   /* 0x094E10 move.w $302c(a5), -$3f0(a5) */
    wr16(m, a5 - 0x03F0u, mode);
    wr16(m, a5 + 0x3036u, 7u);                      /* 0x094E16 move.w #$7, $3036(a5) */

    d0 = (d0 & 0xFFFF0000u) | mode;                 /* 0x094E2A move.w $302c(a5), d0 */
    if ((d0 & 0x01u) != 0u) {                       /* 0x094E2E-0x094E32 btst #$0, d0 ; beq.w $94e5a */
        if ((rd8(m, a5 + 0x303Eu) & 0x01u) == 0u) { /* 0x094E36-0x094E3C btst.b #$0, $303e(a5) ; bne.w $94e5a */
            d7 = (d7 & 0xFFFFFF00u) | rd8(m, 0x0041F858u); /* 0x094E40 move.b $41f858.l, d7 */
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 << 1); /* 0x094E46 lsl.w #$1, d7 */
            d1 = (d1 & 0xFFFF0000u) | rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d7); /* 0x094E48 */
            if ((rd8(m, a5 + 0x303Cu) & 0x01u) != 0u) { /* 0x094E4C-0x094E52 btst.b #$0, $303c(a5) ; beq.b $94e5a */
                wr8(m, a5 - 0x03EFu, (uint8_t)(rd8(m, a5 - 0x03EFu) & ~0x01u)); /* 0x094E54 bclr.b #$0, -$3ef(a5) */
            }
        }
    }

    if ((d0 & 0x02u) != 0u) {                       /* 0x094E5A-0x094E5E btst #$1, d0 ; beq.w $94e86 */
        if ((rd8(m, a5 + 0x303Eu) & 0x02u) == 0u) { /* 0x094E62-0x094E68 btst.b #$1, $303e(a5) ; bne.w $94e86 */
            d7 = (d7 & 0xFFFFFF00u) | rd8(m, 0x0041F859u); /* 0x094E6C move.b $41f859.l, d7 */
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 << 1); /* 0x094E72 lsl.w #$1, d7 */
            d2 = (d2 & 0xFFFF0000u) | rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d7); /* 0x094E74 */
            if ((rd8(m, a5 + 0x303Cu) & 0x02u) != 0u) { /* 0x094E78-0x094E7E btst.b #$1, $303c(a5) ; beq.b $94e86 */
                wr8(m, a5 - 0x03EFu, (uint8_t)(rd8(m, a5 - 0x03EFu) & ~0x02u)); /* 0x094E80 bclr.b #$1, -$3ef(a5) */
            }
        }
    }

    if ((uint16_t)d0 == 3u && (uint16_t)d1 == (uint16_t)d2) { /* 0x094E86-0x094E8E cmpi.w #$3, d0 ; bne ; cmp.w d1, d2 ; bne */
        if ((rd8(m, a5 + 0x303Eu) & 0x01u) != 0u) { /* 0x094E90-0x094E96 btst.b #$0, $303e(a5) ; beq.w $94ea0 */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u); /* 0x094E9A subq.w #$1, d1 */
        } else {
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 1u); /* 0x094EA0 addq.w #$1, d2 */
        }
    }

    d1 = (d1 & 0xFFFF0000u) | ((uint16_t)d1 & 7u);  /* 0x094EA2 andi.w #$7, d1 */
    d2 = (d2 & 0xFFFF0000u) | ((uint16_t)d2 & 7u);  /* 0x094EA6 andi.w #$7, d2 */
    wr16(m, a5 + 0x3038u, (uint16_t)d1);            /* 0x094EAA move.w d1, $3038(a5) */
    wr16(m, a5 + 0x303Au, (uint16_t)d2);            /* 0x094EAE move.w d2, $303a(a5) */

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[7] = d7;
    r->a[7] = sp + 4u;                              /* 0x094EB2 rts */
    return 0;
}

int Pb_094C46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[0] = 0x000962C8u;                          /* 0x094C46 lea.l $962c8(pc), a0 */
    push_long(m, r, 0x00094C50u);                   /* 0x094C4A jsr $8ab8c.l */
    if (Pb_08AB8C(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00094C54u);                   /* 0x094C50 bsr.w $94e10 */
    if (Pb_094E10_helper(m, r) < 0) {
        return -1;
    }

    push_word(m, r, 0x00B5u);                       /* 0x094C54 move.w #$b5, -(a7) */
    push_long(m, r, 0x00094C5Eu);                   /* 0x094C58 jsr $8cae8.l */
    if (Pb_08CAE8_helper(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                  /* 0x094C5E lea.l $2(a7), a7 */

    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x094C62 addq.w #$1, -$3f8(a5) */
    r->a[7] += 4u;                                  /* 0x094C66 rts */
    return 0;
}
