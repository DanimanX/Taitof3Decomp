/* ROM 0x06B80A: spawn the explosion/shot sprites for a hit at (D0,D1); D2
 * selects the three-sprite (0x4E/0x41) or the four-sprite (0x3E/0x31/0x31)
 * variant, each queued through 0x03A606 and jittered by the A5-0x7F0A random
 * long.  The two 0x31 variants also poke the sound queue 0x0B562A. */
#include "gl_auto.h"

/* ROM 0x03A606: take a free 0x80-byte slot from the 0x41C608 / 0x41DE08 lists
 * and fill it; A1 = 0 and Z set when every slot is busy. */
static int sub_3A606(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b;
    uint32_t a1;
    int i, found = 0;

    push_long(m, r, r->d[7]);                           /* 0x03A606 move.l d7,-(a7) */
    b = (uint8_t)(rd8(m, r->a[5] + 0x620Du) ^ 0xFFu);   /* 0x03A608 not.b $620d(a5) */
    wr8(m, r->a[5] + 0x620Du, b);

    if ((b & 0x80u) != 0u) {                            /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041DE08u;                               /* 0x03A62C lea.l $41de08.l,a1 */
        for (i = 0; i <= 0x2F && !found; i++) {         /* 0x03A632 move.w #$2f,d7 */
            a1 -= 0x80u;                                /* 0x03A636 */
            if (rd16(m, a1) == 0u)                      /* 0x03A63A/0x03A63C */
                found = 1;
        }
        if (!found)                                     /* 0x03A642/0x03A644 */
            a1 = 0u;
    } else {
        a1 = 0x0041C608u;                               /* 0x03A60E lea.l $41c608.l,a1 */
        for (i = 0; i <= 0x2F && !found; i++) {         /* 0x03A614 move.w #$2f,d7 */
            if (rd16(m, a1) == 0u)                      /* 0x03A618/0x03A61A */
                found = 1;
            else
                a1 += 0x80u;                            /* 0x03A61C */
        }
        if (!found)                                     /* 0x03A624/0x03A626 */
            a1 = 0u;
    }

    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A676 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;

    if (a1 != 0u) {
        wr16(m, a1, (uint16_t)r->d[3]);                 /* 0x03A64A move.w d3,(a1) */
        wr32(m, a1 + 4u, rd32(m, 0x0394B4u + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u)); /* 0x03A64C */
        wr32(m, a1 + 8u, r->d[0]);                      /* 0x03A654 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x03A65A */
        wr32(m, a1 + 0x3Cu, 0u);                        /* 0x03A65E */
        wr16(m, a1 + 0x34u, 0u);                        /* 0x03A662 */
        wr16(m, a1 + 0x3Au, 0u);                        /* 0x03A666 */
        wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x03A66A */
        wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x03A670 */
    }
    r->a[7] += 4u;                                      /* 0x03A67A rts */
    return (a1 != 0u);                                  /* 0x03A678 tst.l a1 */
}

/* 0x0B55EA: ship the length-prefixed packet at A5+0x7122 to the 0xC00000 sound
 * port ring, starting at offset D1; D1 advances by the packet length.
 * 0x0B55F0/0x0B55F2 write the length byte, then the payload at D1+1.. . */
static void sub_B55EA(const f3mem_t *m, f3regs_t *r, uint32_t a1, uint16_t *d1p)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint16_t d1 = *d1p;
    uint16_t d0;

    d0 = rd8(m, a2);                                    /* 0x0B55F0 move.b (a2)+,d0 */
    a2 += 1u;
    wr8(m, a1 + d1, (uint8_t)d0);                       /* 0x0B55F2 move.b d0,(a1,d1.w) */
    d0 = (uint16_t)(d0 - 1u);                           /* 0x0B55F6 subq.w #1,d0 */
    for (;;) {
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);           /* 0x0B55FE/0x0B5600 */
        d0 = (uint16_t)(d0 - 1u);                       /* 0x0B5604 dbra d0 */
        if (d0 == 0xFFFFu)
            break;
        wr8(m, a1 + d1, rd8(m, a2));                    /* 0x0B55FA move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }
    *d1p = d1;
}

/* The 0x0B568E command handlers: each builds one or more packets in the
 * A5+0x7122 queue buffer and ships them with a BSR to 0x0B55EA. */
static void q_packet(const f3mem_t *m, f3regs_t *r, uint16_t tag, const uint8_t *b,
                     int n, uint32_t ret, uint32_t a1, uint16_t *d1p)
{
    int i;

    wr16(m, r->a[5] + 0x7122u, tag);                    /* move.w #tag,(a2)+ */
    for (i = 0; i < n; i++)
        wr8(m, r->a[5] + 0x7124u + (uint32_t)i, b[i]);  /* move.b (a0)+/dN,(a2)+ */
    push_long(m, r, ret);                               /* bsr.w $b55ea */
    sub_B55EA(m, r, a1, d1p);
    r->a[7] += 4u;
}

/* ROM 0x0B562A: sound command queue.  The guard chain decides whether the
 * driver accepts the command; the dispatch at 0x0B568E jumps through the ROM
 * handler table by the command byte of the record at (A5+0x709C)[id]. */
static int sub_B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint8_t b[4];
    uint32_t a0;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1 = 0u;
    uint16_t off;
    uint8_t cmd, d0b, d2b;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {         /* 0x0B562A tst.b ; bmi */
        if (rd8(m, a5 - 0x5D50u) == 0u)                 /* 0x0B5630 beq.b $b563c */
            goto done;
        if ((rd8(m, a5 - 0x5CF7u) & 0x80u) == 0u)       /* 0x0B5636 tst.b ; bne.b */
            goto done;                                  /* 0x0B563C rts */
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u)           /* 0x0B563E bmi.b $b563c */
        goto done;

    push_long(m, r, r->a[2]);                           /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    if (rd8(m, a5 + 0x70A0u) == 0u) {                   /* 0x0B5648 bne.b $b5688 */
        d0w = rd16(m, r->a[7] + 0x1Cu);                 /* 0x0B564E move.w $1c(a7),d0 */
        if ((d0w & 0x8000u) == 0u &&                    /* 0x0B5652 bmi.b */
            (int16_t)d0w <= (int16_t)rd16(m, 0x0B5EB4u)) { /* 0x0B5654/0x0B565C */
            /* 0x0B565E..0x0B567A: 0xC00000 sound-port handshake, record lookup */
            d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0B5664/0x0B5668 */
            a0 = rd32(m, a5 + 0x709Cu);                 /* 0x0B566A movea.l $709c(a5),a0 */
            a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x0B566E */
            cmd = rd8(m, a0);                           /* 0x0B5672/0x0B5674 move.b (a0)+,d0 */
            a0 += 1u;
            off = rd16(m, 0x0B568Eu + (uint32_t)cmd * 2u); /* 0x0B5676 word table */
            push_long(m, r, 0x0B5682u);                 /* 0x0B567E jsr $b568e(pc,d0.w) */
            switch (off) {                              /* 0x0B567E jsr $b568e(pc,d0.w) */
            case 0x000A:                                /* 0x0B5698 */
                d0b = rd8(m, a0);
                if ((d0b & 0x80u) == 0u) {
                    wr8(m, a5 + 0x70A2u + d0b, rd8(m, a0)); /* 0x0B569E/0x0B56A2 */
                    b[0] = rd8(m, a0);
                    q_packet(m, r, 0x0381u, b, 1, 0x0B56B4u, a1, &d1); /* 0x0B56AA */
                    b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 1u);
                    q_packet(m, r, 0x0486u, b, 2, 0x0B56C6u, a1, &d1); /* 0x0B56B8 */
                    break;
                }
                /* 0x0B56C8 andi.b #$7f */
                d0b = (uint8_t)(d0b & 0x7Fu);
                wr8(m, a5 + 0x70A2u + d0b, rd8(m, a0)); /* 0x0B56CC/0x0B56D0 */
                d2b = d0b;                              /* 0x0B56D4 move.b d0,d2 */
                b[0] = rd8(m, a0);
                q_packet(m, r, 0x0381u, b, 1, 0x0B56E4u, a1, &d1); /* 0x0B56DA */
                b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 1u);
                q_packet(m, r, 0x0486u, b, 2, 0x0B56F6u, a1, &d1); /* 0x0B56E8 */
                b[0] = d2b; b[1] = rd8(m, a0 + 1u);
                q_packet(m, r, 0x0486u, b, 2, 0x0B5708u, a1, &d1); /* 0x0B56FA */
                break;
            case 0x007C:                                /* 0x0B570A */
                d0b = (uint8_t)(rd8(m, a0) & 0x7Fu);    /* 0x0B570A..0x0B570E */
                wr8(m, a5 + 0x70A2u + d0b, rd8(m, a0)); /* 0x0B5712/0x0B5716 */
                b[0] = rd8(m, a0);
                q_packet(m, r, 0x0381u, b, 1, 0x0B5728u, a1, &d1); /* 0x0B571E */
                b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 1u);
                q_packet(m, r, 0x0486u, b, 2, 0x0B573Au, a1, &d1); /* 0x0B572C */
                b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 2u);
                q_packet(m, r, 0x0488u, b, 2, 0x0B574Cu, a1, &d1); /* 0x0B573A */
                break;
            case 0x00C0: {                              /* 0x0B574E */
                uint32_t a2;
                uint16_t idx;

                d0b = rd8(m, a0);                       /* 0x0B574E moveq/move.b */
                idx = (uint16_t)(((d0b - 1u) << 3) & 0xFFFFu); /* 0x0B5752/0x0B5756 */
                idx = (uint16_t)((idx & 0xFF00u) | ((idx + rd8(m, a0 + 2u)) & 0xFFu)); /* 0x0B5758 add.b */
                push_long(m, r, a5 + 0x7075u + (uint32_t)(int32_t)(int16_t)idx); /* 0x0B575C pea.l */
                d0b = rd8(m, a5 + 0x7075u + (uint32_t)(int32_t)(int16_t)idx);    /* 0x0B5762 */
                if (d0b != 0u) {                        /* 0x0B5768 beq.b */
                    b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 2u); b[2] = d0b;
                    q_packet(m, r, 0x058Fu, b, 3, 0x0B577Eu, a1, &d1); /* 0x0B576E */
                }
                b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 2u);
                b[2] = rd8(m, a0 + 3u); b[3] = rd8(m, a0 + 4u);
                q_packet(m, r, 0x068Du, b, 4, 0x0B5798u, a1, &d1); /* 0x0B5782 */
                b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 2u);
                b[2] = rd8(m, a0 + 5u); b[3] = rd8(m, a0 + 1u);
                q_packet(m, r, 0x068Eu, b, 4, 0x0B57B2u, a1, &d1); /* 0x0B579C */
                a2 = rd32(m, r->a[7]);                  /* 0x0B57B2 movea.l (a7)+,a2 */
                r->a[7] += 4u;
                wr8(m, a2, rd8(m, a0 + 5u));            /* 0x0B57B4 move.b $5(a0),(a2) */
                break;
            }
            case 0x012C: {                              /* 0x0B57BA: port byte stream */
                uint16_t cnt = rd8(m, a0);              /* 0x0B57BA/0x0B57BC */
                uint16_t i2;

                a0 += 1u;
                for (i2 = 0; i2 < cnt; i2++) {          /* 0x0B57CA dbra d0 */
                    wr8(m, a1 + d1, rd8(m, a0));        /* 0x0B57C0 */
                    a0 += 1u;
                    d1 = (uint16_t)((d1 + 1u) & 0x03FFu); /* 0x0B57C4/0x0B57C6 */
                }
                break;
            }
            case 0x0142:                                /* 0x0B57D0: bare rts */
            default:
                break;
            }
            r->a[7] += 4u;                              /* the handler's rts */
            /* 0x0B5682/0x0B5684 add.w d1,d1 ; move.w d1,$480(a1) */
            wr16(m, a1 + 0x480u, (uint16_t)(d1 + d1));
        }
    }

    r->d[0] = rd32(m, sp - 24u);                        /* 0x0B5688 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[1] = rd32(m, sp - 20u);
    r->d[2] = rd32(m, sp - 16u);
    r->a[0] = rd32(m, sp - 12u);
    r->a[1] = rd32(m, sp - 8u);
    r->a[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                  /* 0x0B568C rts */
    return 0;

done:
    r->a[7] = sp + 4u;                                  /* 0x0B563C rts */
    return 0;
}

int Gl_06B80A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4];
    uint32_t a1 = r->a[1];

    if (d2 != 0u) {                                     /* 0x06B80A tst.l d2 ; 0x06B80C beq.b */
        d3 = (d3 & 0xFFFF0000u) | 0x004Eu;              /* 0x06B80E move.w #$4e,d3 */
        d4 = 0u;                                        /* 0x06B812 moveq #$0,d4 */
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3; r->d[4] = d4;
        push_long(m, r, 0x06B81Au);                     /* 0x06B814 jsr $3a606.l */
        if (sub_3A606(m, r) == 0)                       /* 0x06B81A beq.w */
            goto l_06B8D8;
        a1 = r->a[1];
        wr32(m, a1 + 0x18u, 0u);                        /* 0x06B81E */
        wr32(m, a1 + 0x1Cu, 0u);                        /* 0x06B822 */
        wr32(m, a1 + 0x20u, 0u);                        /* 0x06B826 */
        push_word(m, r, 0x0031u);                       /* 0x06B82A move.w #$31,-(a7) */
        push_long(m, r, 0x06B834u);                     /* 0x06B82E jsr $b562a.l */
        if (sub_B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                  /* 0x06B834 addq.l #$2,a7 */
        d3 = rd32(m, a5 - 0x7F0Au);                     /* 0x06B836 move.l -$7f0a(a5),d3 */
        d4 = (d4 & 0xFFFF0000u) | (d3 & 0xFFFFu);       /* 0x06B83A move.w d3,d4 */
        d3 = (d3 << 16) | (d3 >> 16);                   /* 0x06B83C swap d3 */
        d3 = (d3 & 0xFFFF0000u) | (d3 & 0x0FFFu);       /* 0x06B83E andi.w #$fff,d3 */
        d4 = (d4 & 0xFFFF0000u) | (d4 & 0x0FFFu);       /* 0x06B842 andi.w #$fff,d4 */
        d3 = (d3 & 0xFFFF0000u) | (((d3 & 0xFFFFu) - 0x0800u) & 0xFFFFu); /* 0x06B846 */
        d4 = (d4 & 0xFFFF0000u) | (((d4 & 0xFFFFu) - 0x0800u) & 0xFFFFu); /* 0x06B84A */
        d3 = (uint32_t)(int32_t)(int16_t)(d3 & 0xFFFFu); /* 0x06B84E ext.l d3 */
        d4 = (uint32_t)(int32_t)(int16_t)(d4 & 0xFFFFu); /* 0x06B850 ext.l d4 */
        d0 += d3;                                       /* 0x06B852 add.l d3,d0 */
        d1 += d4;                                       /* 0x06B854 add.l d4,d1 */
        d3 = (d3 & 0xFFFF0000u) | 0x0041u;              /* 0x06B856 move.w #$41,d3 */
        d4 = 0u;                                        /* 0x06B85A moveq #$0,d4 */
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3; r->d[4] = d4;
        push_long(m, r, 0x06B862u);                     /* 0x06B85C jsr $3a606.l */
        if (sub_3A606(m, r) == 0)                       /* 0x06B862 beq.b */
            goto l_06B8D8;
        a1 = r->a[1];
        wr32(m, a1 + 0x18u, 0u);                        /* 0x06B864 */
        wr32(m, a1 + 0x1Cu, 0u);                        /* 0x06B868 */
        wr32(m, a1 + 0x20u, 0u);                        /* 0x06B86C */
        goto l_06B8D8;                                  /* 0x06B870 bra.b */
    }

    d3 = (d3 & 0xFFFF0000u) | 0x003Eu;                  /* 0x06B872 move.w #$3e,d3 */
    d4 = 0u;                                            /* 0x06B876 moveq #$0,d4 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3; r->d[4] = d4;
    push_long(m, r, 0x06B87Eu);                         /* 0x06B878 jsr $3a606.l */
    if (sub_3A606(m, r) == 0)                           /* 0x06B87E beq.b */
        goto l_06B8D8;
    a1 = r->a[1];
    wr32(m, a1 + 0x18u, 0u);                            /* 0x06B880 */
    wr32(m, a1 + 0x1Cu, 0u);                            /* 0x06B884 */
    wr32(m, a1 + 0x20u, 0u);                            /* 0x06B888 */
    push_word(m, r, 0x0031u);                           /* 0x06B88C move.w #$31,-(a7) */
    push_long(m, r, 0x06B896u);                         /* 0x06B890 jsr $b562a.l */
    if (sub_B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                      /* 0x06B896 addq.l #$2,a7 */
    d3 = rd32(m, a5 - 0x7F0Au);                         /* 0x06B898 */
    d4 = (d4 & 0xFFFF0000u) | (d3 & 0xFFFFu);           /* 0x06B89C move.w d3,d4 */
    d3 = (d3 << 16) | (d3 >> 16);                       /* 0x06B89E swap d3 */
    d3 = (d3 & 0xFFFF0000u) | (d3 & 0x0FFFu);           /* 0x06B8A0 */
    d4 = (d4 & 0xFFFF0000u) | (d4 & 0x0FFFu);           /* 0x06B8A4 */
    d3 = (d3 & 0xFFFF0000u) | (((d3 & 0xFFFFu) - 0x0800u) & 0xFFFFu); /* 0x06B8A8 */
    d4 = (d4 & 0xFFFF0000u) | (((d4 & 0xFFFFu) - 0x0800u) & 0xFFFFu); /* 0x06B8AC */
    d3 = (uint32_t)(int32_t)(int16_t)(d3 & 0xFFFFu);    /* 0x06B8B0 ext.l d3 */
    d4 = (uint32_t)(int32_t)(int16_t)(d4 & 0xFFFFu);    /* 0x06B8B2 ext.l d4 */
    d0 += d3;                                           /* 0x06B8B4 */
    d1 += d4;                                           /* 0x06B8B6 */
    d2 += 0x00000100u;                                  /* 0x06B8B8 addi.l #$100,d2 */
    d3 = (d3 & 0xFFFF0000u) | 0x0031u;                  /* 0x06B8BE move.w #$31,d3 */
    d4 = 0u;                                            /* 0x06B8C2 moveq #$0,d4 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3; r->d[4] = d4;
    push_long(m, r, 0x06B8CAu);                         /* 0x06B8C4 jsr $3a606.l */
    if (sub_3A606(m, r) == 0)                           /* 0x06B8CA beq.b */
        goto l_06B8D8;
    a1 = r->a[1];
    wr32(m, a1 + 0x18u, 0u);                            /* 0x06B8CC */
    wr32(m, a1 + 0x1Cu, 0u);                            /* 0x06B8D0 */
    wr32(m, a1 + 0x20u, 0u);                            /* 0x06B8D4 */

l_06B8D8:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                                  /* 0x06B8D8 rts */
    return 0;
}
