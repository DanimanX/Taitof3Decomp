/* ROM 0x05622A: select post-match win-quote index from winner A0+0x56 and loser A1+0x56, store at A5+0x6338, initialize quote text box, and set A5-0x7EBC = 0x78. */
#include "kk_auto.h"

/* ROM 0x001FF4: advance PRNG twice into high and low words of D0. */
static void sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    Kk_001FFA(m, r);
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x001FF8 swap d0 */
    Kk_001FFA(m, r);                                              /* 0x001FFA..0x00200C fallthrough + rts */
}

/* ROM 0x0561B8: compute win-quote index from winner id D0 and loser id D1.w (randomizing +0..2 when D1.w != 4, 5). */
static void sKk_0561B8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint16_t d1w = (uint16_t)r->d[1];

    if ((int32_t)r->d[0] < 0) {                                    /* 0x0561B8..0x0561BA */
        /* not counted: impossible, 0x05622A moveq #$0,d0 ; move.w: D0 is never negative here */
        d0w = (uint16_t)((uint16_t)r->d[0] + 0x0058u);
        /* not counted: impossible, 0x05622A moveq #$0,d0 ; move.w: D0 is never negative here */
        r->d[0] = set_word(r->d[0], d0w);
        /* not counted: impossible, 0x05622A moveq #$0,d0 ; move.w: D0 is never negative here */
        r->a[7] += 4u;
        /* not counted: impossible, 0x05622A moveq #$0,d0 ; move.w: D0 is never negative here */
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
    r->pc = 0x05C6D8u;
    if (Kk_05C6D8(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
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
