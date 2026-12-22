/* ROM 0x041BA6: stream background tilemap columns into tile RAM as camera X (A5-0x7EC4) scrolls relative to A6-0x40. */
#include "kk_auto.h"

int Kk_041BA6(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[6] - 0x40u);                                 /* 0x041BA6 move.l -$40(a6),d0 */
    r->d[3] = rd32(m, r->a[5] - 0x7EC4u);                               /* 0x041BAA move.l -$7ec4(a5),d3 */
    wr32(m, r->a[6] - 0x40u, r->d[3]);                                  /* 0x041BAE move.l d3,-$40(a6) */
    r->d[2] = r->d[3];                                                  /* 0x041BB2 move.l d3,d2 */
    r->d[2] = r->d[2] - r->d[0];                                        /* 0x041BB4 sub.l d0,d2 */
    if (r->d[2] == 0u) goto L_041C42;                                   /* 0x041BB6 beq $41c42 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);                        /* 0x041BBA swap d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0x01E0u)); /* 0x041BBC andi.w #$1e0,d3 */
L_041BC0:
    if ((uint16_t)r->d[3] == rd16(m, r->a[6] - 0x3Cu)) goto L_041C42;   /* 0x041BC0 cmp.w -$3c(a6),d3; 0x041BC4 beq $41c42 */
    if ((int32_t)r->d[2] >= 0) goto L_041C0C;                           /* 0x041BC8 tst.l d2; 0x041BCA bpl $41c0c */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x3Cu));              /* 0x041BCC move.w -$3c(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0020u)); /* 0x041BD0 subi.w #$20,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x01E0u)); /* 0x041BD4 andi.w #$1e0,d0 */
    wr16(m, r->a[6] - 0x3Cu, (uint16_t)r->d[0]);                        /* 0x041BD8 move.w d0,-$3c(a6) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 2));    /* 0x041BDC lsr.w #2,d0 */
    r->a[0] = 0x00612E08u;                                              /* 0x041BDE lea $612e08.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];           /* 0x041BE4 adda.w d0,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x3Au));              /* 0x041BE6 move.w -$3a(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x041BEA subq.w #1,d0 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_041BF0;                 /* 0x041BEC bpl $41bf0 */
    r->d[0] = 9u;                                                       /* 0x041BEE moveq #$9,d0 */
L_041BF0:
    wr16(m, r->a[6] - 0x3Au, (uint16_t)r->d[0]);                        /* 0x041BF0 move.w d0,-$3a(a6) */
L_041BF4:
    push_word(m, r, 0xC4C0u);                                           /* 0x041BF4 move.w #$c4c0,-(a7) */
    push_long(m, r, r->a[0]);                                           /* 0x041BF8 move.l a0,-(a7) */
    push_long(m, r, rd32(m, 0x0004160Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x041BFA move.l ($4160c,d0.w*4),-(a7) */
    push_long(m, r, 0x00041C04u); if (Kk_003FBE(m, r) < 0) return -1;   /* 0x041C00 jsr $3fbe.w */
    r->a[7] += 0x0000000Au;                                             /* 0x041C04 adda.l #$a,a7 */
    goto L_041BC0;                                                      /* 0x041C0A bra $41bc0 */
L_041C0C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x3Cu));              /* 0x041C0C move.w -$3c(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0020u)); /* 0x041C10 addi.w #$20,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x01E0u)); /* 0x041C14 andi.w #$1e0,d0 */
    wr16(m, r->a[6] - 0x3Cu, (uint16_t)r->d[0]);                        /* 0x041C18 move.w d0,-$3c(a6) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0140u)); /* 0x041C1C addi.w #$140,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x01E0u)); /* 0x041C20 andi.w #$1e0,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 2));    /* 0x041C24 lsr.w #2,d0 */
    r->a[0] = 0x00612E08u;                                              /* 0x041C26 lea $612e08.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];           /* 0x041C2C adda.w d0,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x3Au));              /* 0x041C2E move.w -$3a(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x041C32 addq.w #1,d0 */
    if ((uint16_t)r->d[0] < 0x000Au) goto L_041C3C;                     /* 0x041C34 cmpi.w #$a,d0; 0x041C38 bcs $41c3c */
    r->d[0] = 0u;                                                       /* 0x041C3A moveq #$0,d0 */
L_041C3C:
    wr16(m, r->a[6] - 0x3Au, (uint16_t)r->d[0]);                        /* 0x041C3C move.w d0,-$3a(a6) */
    goto L_041BF4;                                                      /* 0x041C40 bra $41bf4 */
L_041C42:
    r->a[7] += 4u; return 0;                                            /* 0x041C42 rts */
}
