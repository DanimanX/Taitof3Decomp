/* ROM 0x0E90AE: boot/config thunk of the init table at 0x0E904E:
 * jsr 0x0EC944 ; rts. The callee is translated below.
 *
 * Capture: injected call (hook 0x01B6E0) with F3_EEPROM=1; every pair took the
 * success path of 0x0EC944 (the 0x0EC97C checks pass, 0x0ECA60 sees
 * 0xFFFFE != 2, exit at 0x0ECAC2). Its EEPROM-error paths (0x0ECAC6,
 * 0x0ECADE, 0x0ECB58, 0x0ECB7E) print through Line-A $A008 or call
 * 0x0ECC02/0x0ECC70 and are reported as undecompiled (return -1). */
#include "bb_auto.h"

/* ROM 0x0EC944: read the 64 EEPROM words into A5-0x7E60 (0x0ECBA2), validate
 * the "TAITO" header, the version byte at 0x000FFFFE, the "CQ8O" id and the
 * checksum (0x0ECBE4), then split the two sound bytes into A5-0x7DA4/-0x7DA0
 * (high nibbles) plus A5-0x7DA1/-0x7D9D (low nibbles), A5-0x7D9C/-0x7D98 and
 * A5-0x7D99/-0x7D95, set the two volume pointers A5-0x7DAE/-0x7DAA and hand
 * the last byte & 0x3F to 0x0F4624. */
static int h_0EC944(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a2, a0, d0, d1;
    int i, eq = 1;

    r->a[7] = sp - 4u;                         /* 0x0EC944 link.w a6,#$fffe */
    wr32(m, r->a[7], r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] = r->a[6] - 2u;
    wr16(m, r->a[6] - 2u, 0u);                 /* 0x0EC948 clr.w -2(a6) */
    push_long(m, r, 0x000EC950u);              /* 0x0EC94C jsr $ecba2(pc) */
    if (Bb_0ECBA2(m, r) < 0)
        return -1;
    d0 = r->d[0];
    d0 = (d0 & 0xFFFFFF00u) | ((rd8(m, a5 - 0x7E56u) & 0x80u) ? 0x00u : 0xFFu); /* 0x0EC950 tst.b -$7e56(a5) ; 0x0EC954 spl.b d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(d0 & 0xFFu);           /* 0x0EC956 ext.w d0 */
    wr16(m, a5 - 0x8000u, (uint16_t)d0);       /* 0x0EC958 move.w d0,-$8000(a5) */
    r->d[0] = d0;
    a2 = a5 - 0x7E60u;                         /* 0x0EC95C lea.l -$7e60(a5),a2 */
    a0 = 0x000EC920u;                          /* 0x0EC960 lea.l $ec920(pc),a0 */
    d0 = 4u;                                   /* 0x0EC964 moveq #$4,d0 */
    d1 = r->d[1];
    for (i = 0; i < 5; i++) {                  /* 0x0EC966 cmpm.b (a2)+,(a0)+ ; 0x0EC968 dbne d0,$ec966 */
        uint8_t x = rd8(m, a2), y = rd8(m, a0);

        a2++; a0++;
        if (x != y) {                          /* mismatch: dbne falls out with d0 = 4-i, Z clear */
            eq = 0;
            d0 = (uint32_t)(4 - i);
            break;
        }
        d0 = (i == 4) ? 0x0000FFFFu : (uint32_t)(3 - i);
    }
    r->d[0] = d0;
    r->a[2] = a2;
    r->a[0] = a0;
    if (!eq)                                   /* 0x0EC96C bne.w $ecac6 */
        return -1;
    d0 = rd16(m, 0x000FFFFEu);                 /* 0x0EC970 move.w $ffffe.l,d0 */
    r->d[0] = d0;
    if ((uint8_t)d0 != rd8(m, a2))             /* 0x0EC976 cmp.b (a2)+,d0 ; 0x0EC978 bne.w $ecade */
        return -1;
    a2++;
    r->a[2] = a2;
    push_long(m, r, 0x000EC980u);              /* 0x0EC97C jsr $ecbe4(pc) */
    if (Bb_0ECBE4(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[6] != 0u)               /* 0x0EC980 tst.w d6 ; 0x0EC982 bne.w $ecade */
        return -1;
    d0 = rd32(m, 0x000EC926u);                 /* 0x0EC986 move.l $ec926(pc),d0 = "CQ8O" */
    r->d[0] = d0;
    if (d0 != rd32(m, a2))                     /* 0x0EC98A cmp.l (a2)+,d0 ; 0x0EC98C bne.w $ecb58 */
        return -1;
    a2 += 4u;
    r->d[1] = d1;
    d0 = rd32(m, 0x00000338u);                 /* 0x0EC990 move.l $338.l,d0 */
    r->d[0] = d0;
    d1 = (d0 >> 4) & 0x0000000Fu;              /* 0x0EC996 bfextu d0{24:4},d1 */
    r->d[1] = d1;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) << 8); /* 0x0EC99A lsl.w #$8,d1 */
    r->d[1] = d1;
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) & 0x000Fu); /* 0x0EC99C andi.w #$f,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) | (d1 & 0xFFFFu)); /* 0x0EC9A0 or.w d1,d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 != rd16(m, a5 - 0x7E4Eu)) /* 0x0EC9A2 cmp.w -$7e4e(a5),d0 ; 0x0EC9A6 bne.w $ecb7e */
        return -1;
    a2 += 2u;                                  /* 0x0EC9AA addq.l #$2,a2 */
    d0 = rd8(m, a2); a2++;                     /* 0x0EC9AC move.b (a2)+,d0 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0;    /* 0x0EC9AE move.w d0,d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) >> 4); /* 0x0EC9B0 lsr.w #$4,d1 */
    d1 = (d1 & 0xFFFFFF00u) | ((d1 & 0xFFu) & 0x0Fu);          /* 0x0EC9B2 andi.b #$f,d1 */
    wr16(m, a5 - 0x7DA4u, (uint16_t)d1);       /* 0x0EC9B6 move.w d1,-$7da4(a5) */
    r->d[1] = d1;
    d0 = (d0 & 0xFFFFFF00u) | ((d0 & 0xFFu) & 0x0Fu);          /* 0x0EC9BA andi.b #$f,d0 */
    wr8(m, a5 - 0x7DA1u, (uint8_t)d0);         /* 0x0EC9BE move.b d0,-$7da1(a5) */
    r->d[0] = d0;
    d0 = rd8(m, a2); a2++;                     /* 0x0EC9C2 move.b (a2)+,d0 */
    if (rd16(m, 0x000FFFFEu) == 2u) {          /* 0x0EC9C4 cmpi.w #$2,$ffffe.l */
        /* 0x0EC9CE-0x0ECA10 (no capture reaches it yet, not counted): the
         * two-slot layout, picked by bits 3-5 of A5-0x7E56 == 4 */
        uint16_t slot = (uint16_t)((rd16(m, a5 - 0x7E56u) & 0x38u) >> 3); /* 0x0EC9CE-0x0EC9D6 */

        r->d[1] = (d1 & 0xFFFF0000u) | slot;
        d1 = r->d[1];
        wr32(m, a5 - 0x7DA0u, rd32(m, a5 - 0x7DA4u)); /* 0x0EC9DE / 0x0EC9F8 move.l -$7da4(a5),-$7da0(a5) */
        wr32(m, a5 - 0x7DAEu, slot == 4u ? 0x0040022Eu : 0x0040022Cu); /* 0x0EC9E4 / 0x0EC9FE */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) >> 12 | ((d0 & 0xFFFFu) << 4)); /* 0x0EC9EC / 0x0ECA06 ror.w #$4,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) & 0x000Fu); /* 0x0EC9EE / 0x0ECA08 andi.w #$f,d0 */
        wr16(m, a5 - 0x7DA6u, (uint16_t)d0);   /* 0x0EC9F2 / 0x0ECA0C move.w d0,-$7da6(a5) */
        r->d[0] = d0;
    } else {
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0; /* 0x0ECA12 move.w d0,d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) >> 4); /* 0x0ECA14 lsr.w #$4,d1 */
        d1 = (d1 & 0xFFFFFF00u) | ((d1 & 0xFFu) & 0x0Fu);          /* 0x0ECA16 andi.b #$f,d1 */
        wr16(m, a5 - 0x7DA0u, (uint16_t)d1);   /* 0x0ECA1A move.w d1,-$7da0(a5) */
        r->d[1] = d1;
        d0 = (d0 & 0xFFFFFF00u) | ((d0 & 0xFFu) & 0x0Fu);          /* 0x0ECA1E andi.b #$f,d0 */
        wr8(m, a5 - 0x7D9Du, (uint8_t)d0);     /* 0x0ECA22 move.b d0,-$7d9d(a5) */
        r->d[0] = d0;
        wr32(m, a5 - 0x7DAEu, 0x0040022Eu);    /* 0x0ECA26 move.l #$40022e,-$7dae(a5) */
    }
    d0 = rd8(m, a2); a2++;                     /* 0x0ECA2E move.b (a2)+,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) & 0x003Fu); /* 0x0ECA30 andi.w #$3f,d0 */
    r->d[0] = d0;
    for (i = 0; i < 4; i++)                    /* 0x0ECA34-0x0ECA3A move.w d0,-(a7) x4 */
        push_word(m, r, (uint16_t)d0);
    push_long(m, r, 0x000ECA42u);              /* 0x0ECA3C jsr $f4624.l */
    if (Bb_0F4624(m, r) < 0)
        return -1;
    r->a[7] += 8u;                             /* 0x0ECA42 addq.l #$8,a7 */
    a2 = a5 - 0x7E4Au;                         /* 0x0ECA44 lea.l -$7e4a(a5),a2 */
    d0 = rd8(m, a2); a2++;                     /* 0x0ECA48 move.b (a2)+,d0 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0;    /* 0x0ECA4A move.w d0,d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) >> 4); /* 0x0ECA4C lsr.w #$4,d1 */
    d1 = (d1 & 0xFFFFFF00u) | ((d1 & 0xFFu) & 0x0Fu);          /* 0x0ECA4E andi.b #$f,d1 */
    wr16(m, a5 - 0x7D9Cu, (uint16_t)d1);       /* 0x0ECA52 move.w d1,-$7d9c(a5) */
    r->d[1] = d1;
    d0 = (d0 & 0xFFFFFF00u) | ((d0 & 0xFFu) & 0x0Fu);          /* 0x0ECA56 andi.b #$f,d0 */
    wr8(m, a5 - 0x7D99u, (uint8_t)d0);         /* 0x0ECA5A move.b d0,-$7d99(a5) */
    r->d[0] = d0;
    d0 = rd8(m, a2); a2++;                     /* 0x0ECA5E move.b (a2)+,d0 */
    if (rd16(m, 0x000FFFFEu) == 2u) {          /* 0x0ECA60 cmpi.w #$2,$ffffe.l */
        /* 0x0ECA6A-0x0ECA9E (no capture reaches it yet, not counted) */
        uint16_t slot = (uint16_t)((rd16(m, a5 - 0x7E56u) & 0x38u) >> 3);

        r->d[1] = (d1 & 0xFFFF0000u) | slot;
        d1 = r->d[1];
        wr32(m, a5 - 0x7D98u, rd32(m, a5 - 0x7D9Cu)); /* 0x0ECA7A / 0x0ECA90 move.l -$7d9c(a5),-$7d98(a5) */
        wr32(m, a5 - 0x7DAAu, slot == 4u ? 0x00400232u : 0x00400230u); /* 0x0ECA80 / 0x0ECA96 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) >> 12 | ((d0 & 0xFFFFu) << 4)); /* 0x0ECA88 / 0x0ECA9E ror.w #$4,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) & 0x000Fu); /* 0x0ECA8A / 0x0ECAA0 andi.w #$f,d0 */
        wr16(m, a5 - 0x7DA6u, (uint16_t)d0);   /* 0x0ECA6C... move.w d0,-$7da6(a5) */
        r->d[0] = d0;
    } else {
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0; /* 0x0ECAA6 move.w d0,d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) >> 4); /* 0x0ECAA8 lsr.w #$4,d1 */
        d1 = (d1 & 0xFFFFFF00u) | ((d1 & 0xFFu) & 0x0Fu);          /* 0x0ECAAA andi.b #$f,d1 */
        wr16(m, a5 - 0x7D98u, (uint16_t)d1);   /* 0x0ECAAE move.w d1,-$7d98(a5) */
        r->d[1] = d1;
        d0 = (d0 & 0xFFFFFF00u) | ((d0 & 0xFFu) & 0x0Fu);          /* 0x0ECAB2 andi.b #$f,d0 */
        wr8(m, a5 - 0x7D95u, (uint8_t)d0);     /* 0x0ECAB6 move.b d0,-$7d95(a5) */
        r->d[0] = d0;
        wr32(m, a5 - 0x7DAAu, 0x00400232u);    /* 0x0ECABA move.l #$400232,-$7daa(a5) */
    }
    r->a[2] = a2;
    r->a[7] = r->a[6];                         /* 0x0ECAC2 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                             /* 0x0ECAC4 rts */
    return 0;
}

int Bb_0E90AE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000E90B4u);              /* 0x0E90AE jsr $ec944.l */
    if (h_0EC944(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0E90B4 rts */
    return 0;
}
