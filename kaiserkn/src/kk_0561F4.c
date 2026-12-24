/* ROM 0x0561F4: compute quote/message index from A0+0x56, queue text script via 0x05C6D8, and set A5-0x7EBC to 0x78. */
#include "kk_auto.h"

/* ROM 0x0561B8: compute ending/quote table index from D0 (negative D0 adds 0x58). */
static int helper_0561B8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    if ((int32_t)r->d[0] >= 0) {                                   /* 0x0561B8..0x0561BA tst.l d0 ; bmi.b $561ee */
        /* 0x0561BC (not counted: impossible, D0 is a constant whose sign does not lead here) */
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0058u)); /* 0x0561EE addi.w #$58,d0 */
    r->a[7] += 4u;                                                 /* 0x0561F2 rts */
    return 0;
}

/* ROM 0x05C6D8: dispatch text script setup via 0x056CE4 (when ROM 0x1FFFFE != 1). */
static int helper_05C6D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    uint32_t a0;
    uint16_t d0w;

    if (rd16(m, 0x001FFFFEu) == 1u) {                              /* 0x05C6D8..0x05C6E0 cmpi.w #$1,$1ffffe.l ; bne.w $56ce4 */
        /* 0x05C6E4 (not counted: impossible, the region word of this ROM is 3) */
        return -1;
    }

    r->a[7] -= 32u;                                                /* 0x056CE4 movem.l d1-d4/a0-a3,-(a7) */
    sp = r->a[7];
    wr32(m, sp + 0u, r->d[1]);
    wr32(m, sp + 4u, r->d[2]);
    wr32(m, sp + 8u, r->d[3]);
    wr32(m, sp + 12u, r->d[4]);
    wr32(m, sp + 16u, r->a[0]);
    wr32(m, sp + 20u, r->a[1]);
    wr32(m, sp + 24u, r->a[2]);
    wr32(m, sp + 28u, r->a[3]);

    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x056CE8..0x056CEA tst.w d0 ; bmi.w $56e58 */
        /* 0x056CEE (not counted: impossible, D0 is a constant whose sign does not lead here) */
        return -1;
    }

    wr32(m, a5 - 0x7EA8u, 0u);                                     /* 0x056E58 move.l #$0,-$7ea8(a5) */
    wr32(m, a5 - 0x7EACu, 0u);                                     /* 0x056E60 move.l #$0,-$7eac(a5) */
    a0 = a5 + 0x670Eu;                                             /* 0x056E68 lea.l $670e(a5),a0 */
    d0w = (uint16_t)((r->d[0] & 0x00FFu) << 3);                    /* 0x056E70..0x056E78 andi.w #$ff,d0 ; add.w d0,d0 x3 */
    r->d[0] = set_word(r->d[0], d0w);
    wr32(m, a0 + 0u, rd32(m, 0x00056EA8u + d0w));                  /* 0x056E7A move.l (a1,d0.w),(a0) */
    wr32(m, a0 + 0x12u, rd32(m, 0x00056EA8u + d0w + 4u));          /* 0x056E7E move.l $4(a1,d0.w),$12(a0) */
    wr16(m, a0 + 6u, 0xD100u);                                     /* 0x056E84 move.w #$d100,$6(a0) */
    wr32(m, a0 + 8u, 0x0061C442u);                                 /* 0x056E8A move.l #$61c442,$8(a0) */
    wr16(m, a0 + 0x0Cu, 0u);                                       /* 0x056E92 move.w #$0,$c(a0) */
    wr8(m, a0 + 0x0Eu, 0u);                                        /* 0x056E98 move.b #$0,$e(a0) */
    wr8(m, a0 + 4u, 2u);                                           /* 0x056E9E move.b #$2,$4(a0) */

    sp = r->a[7];                                                  /* 0x056EA4..0x056D04 bra.w $56d04 ; movem.l (a7)+,d1-d4/a0-a3 */
    r->d[1] = rd32(m, sp + 0u);
    r->d[2] = rd32(m, sp + 4u);
    r->d[3] = rd32(m, sp + 8u);
    r->d[4] = rd32(m, sp + 12u);
    r->a[0] = rd32(m, sp + 16u);
    r->a[1] = rd32(m, sp + 20u);
    r->a[2] = rd32(m, sp + 24u);
    r->a[3] = rd32(m, sp + 28u);
    r->a[7] = sp + 32u + 4u;                                       /* 0x056D08 rts */
    return 0;
}

int Kk_0561F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    int rc;

    if (r->pc == 0x056222u) goto L_056222;
    r->d[0] = set_word(0x80000000u, rd16(m, r->a[0] + 0x56u));     /* 0x0561F4..0x0561FA move.l #$80000000,d0 ; move.w $56(a0),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x56u));         /* 0x0561FE move.w $56(a1),d1 */
    push_long(m, r, 0x00056208u);                                  /* 0x056202 jsr $561b8.l */
    rc = helper_0561B8(m, r);
    if (rc < 0) {
        return rc;
    }

    r->a[0] = a5 + 0x6335u;                                        /* 0x056208 lea.l $6335(a5),a0 */
    d0w = (uint16_t)r->d[0];
    wr16(m, r->a[0] + 3u, d0w);                                    /* 0x05620C move.w d0,$3(a0) */
    d0w = (uint16_t)((d0w & 0x00FFu) + 0xFF00u);                   /* 0x056210..0x056214 andi.w #$ff,d0 ; addi.w #$ff00,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 3u);                               /* 0x056218 move.w #$3,d1 */
    push_long(m, r, 0x00056222u);                                  /* 0x05621C jsr $5c6d8.l */
    rc = helper_05C6D8(m, r);
    if (rc < 0) {
        return rc;
    }

L_056222:
    wr16(m, a5 - 0x7EBCu, 0x0078u);                                /* 0x056222 move.w #$78,-$7ebc(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                                     /* 0x056228 rts */
    return 0;
}
