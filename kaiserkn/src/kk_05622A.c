/* ROM 0x05622A: select post-match win-quote index from winner A0+0x56 and loser A1+0x56, store at A5+0x6338, initialize quote text box, and set A5-0x7EBC = 0x78. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

/* ROM 0x001FF4: advance PRNG twice into high and low words of D0. */
static void sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    sKk_001FFA(m, r);
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x001FF8 swap d0 */
    sKk_001FFA(m, r);                                              /* 0x001FFA..0x00200C fallthrough + rts */
}

/* ROM 0x0561B8: compute win-quote index from winner id D0 and loser id D1.w (randomizing +0..2 when D1.w != 4, 5). */
static void sKk_0561B8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint16_t d1w = (uint16_t)r->d[1];

    if ((int32_t)r->d[0] < 0) {                                    /* 0x0561B8..0x0561BA */
        d0w = (uint16_t)((uint16_t)r->d[0] + 0x0058u);
        r->d[0] = set_word(r->d[0], d0w);
        r->a[7] += 4u;
        return;
    }

    d0w = (uint16_t)((int16_t)(uint16_t)r->d[0] * 3 + 0x0034);     /* 0x0561BC..0x0561C0 muls.w #$3,d0 ; addi.w #$34,d0 */
    if (d1w == 4u || d1w == 5u) {                                  /* 0x0561C4..0x0561CE */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[7] += 4u;                                             /* 0x0561EC rts */
        return;
    }

    d0w = (uint16_t)(d0w + 1u);                                    /* 0x0561D0 addq.w #$1,d0 */
    d1w = d0w;                                                     /* 0x0561D2 move.w d0,d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    push_long(m, r, r->d[1]);                                      /* 0x0561D4 movem.l d1,-(a7) */
    push_long(m, r, 0x000561DEu);                                  /* 0x0561D8 jsr $1ff4.l */
    sKk_001FF4(m, r);
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x0561DE movem.l (a7)+,d1 */
    r->a[7] += 4u;

    d1w = (uint16_t)r->d[1];
    if ((r->d[0] & 0x01u) != 0u) {                                 /* 0x0561E2..0x0561E6 btst.b #$0,d0 ; beq.b $561ea */
        d1w = (uint16_t)(d1w + 1u);                                /* 0x0561E8 addq.w #$1,d1 */
        r->d[1] = set_word(r->d[1], d1w);
    }
    r->d[0] = set_word(r->d[0], d1w);                              /* 0x0561EA move.w d1,d0 */
    r->a[7] += 4u;                                                 /* 0x0561EC rts */
}

/* ROM 0x05C6D8 / 0x056CE4: initialize win-quote typewriter state at A5+0x670E for negative quote id D0.w. */
static int sKk_05C6D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp_save;
    uint32_t a0, a1;
    uint16_t d0w;

    if (rd16(m, 0x001FFFFEu) == 1u) {                              /* 0x05C6D8..0x05C6E0 (not counted: impossible, the region word of this ROM is 3) */
        return -1;
    }

    r->a[7] -= 32u;                                                /* 0x056CE4 movem.l d1-d4/a0-a3,-(a7) */
    sp_save = r->a[7];
    wr32(m, sp_save + 0u, r->d[1]);
    wr32(m, sp_save + 4u, r->d[2]);
    wr32(m, sp_save + 8u, r->d[3]);
    wr32(m, sp_save + 12u, r->d[4]);
    wr32(m, sp_save + 16u, r->a[0]);
    wr32(m, sp_save + 20u, r->a[1]);
    wr32(m, sp_save + 24u, r->a[2]);
    wr32(m, sp_save + 28u, r->a[3]);

    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x056CE8..0x056CEA (not counted: impossible, D0 is a constant whose sign does not lead here) */
        return -1;
    }

    /* 0x056E58 */
    wr32(m, a5 - 0x7EA8u, 0u);                                     /* 0x056E58 move.l #$0,-$7ea8(a5) */
    wr32(m, a5 - 0x7EACu, 0u);                                     /* 0x056E60 move.l #$0,-$7eac(a5) */
    a0 = a5 + 0x670Eu;                                             /* 0x056E68 lea.l $670e(a5),a0 */
    a1 = 0x00056EA8u;                                              /* 0x056E6C lea.l $56ea8(pc),a1 */
    d0w = (uint16_t)((r->d[0] & 0x00FFu) << 3);                    /* 0x056E70..0x056E78 andi.w #$ff,d0 ; *8 */
    r->d[0] = set_word(r->d[0], d0w);
    wr32(m, a0, rd32(m, a1 + (uint32_t)d0w));                      /* 0x056E7A move.l (a1,d0.w),(a0) */
    wr32(m, a0 + 0x12u, rd32(m, a1 + (uint32_t)d0w + 4u));         /* 0x056E7E move.l $4(a1,d0.w),$12(a0) */
    wr16(m, a0 + 6u, 0xD100u);                                     /* 0x056E84 move.w #$d100,$6(a0) */
    wr32(m, a0 + 8u, 0x0061C442u);                                 /* 0x056E8A move.l #$61c442,$8(a0) */
    wr16(m, a0 + 0x0Cu, 0u);                                       /* 0x056E92 move.w #$0,$c(a0) */
    wr8(m, a0 + 0x0Eu, 0u);                                        /* 0x056E98 move.b #$0,$e(a0) */
    wr8(m, a0 + 4u, 2u);                                           /* 0x056E9E move.b #$2,$4(a0) */

    r->d[1] = rd32(m, sp_save + 0u);                               /* 0x056D04 movem.l (a7)+,d1-d4/a0-a3 */
    r->d[2] = rd32(m, sp_save + 4u);
    r->d[3] = rd32(m, sp_save + 8u);
    r->d[4] = rd32(m, sp_save + 12u);
    r->a[0] = rd32(m, sp_save + 16u);
    r->a[1] = rd32(m, sp_save + 20u);
    r->a[2] = rd32(m, sp_save + 24u);
    r->a[3] = rd32(m, sp_save + 28u);
    r->a[7] = sp_save + 36u;                                       /* pop saved regs + rts */
    return 0;
}

int Kk_05622A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    if (r->pc == 0x056254u) goto L_056254;
    r->d[0] = (uint32_t)rd16(m, r->a[0] + 0x56u);                  /* 0x05622A..0x05622C moveq #$0,d0 ; move.w $56(a0),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x56u));         /* 0x056230 move.w $56(a1),d1 */

    push_long(m, r, 0x0005623Au);                                  /* 0x056234 jsr $561b8.l */
    sKk_0561B8(m, r);

    d0w = (uint16_t)r->d[0];
    r->a[0] = a5 + 0x6335u;                                        /* 0x05623A lea.l $6335(a5),a0 */
    wr16(m, r->a[0] + 3u, d0w);                                    /* 0x05623E move.w d0,$3(a0) */

    d0w = (uint16_t)((d0w & 0x00FFu) + 0xFF00u);                   /* 0x056242..0x056246 andi.w #$ff,d0 ; addi.w #$ff00,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x05624A move.w #$3,d1 */

    push_long(m, r, 0x00056254u);                                  /* 0x05624E jsr $5c6d8.l */
    if (sKk_05C6D8(m, r) < 0) {
        return -1;
    }

L_056254:
    wr16(m, a5 - 0x7EBCu, 0x0078u);                                /* 0x056254 move.w #$78,-$7ebc(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                                     /* 0x05625A rts */
    return 0;
}
