/* ROM 0x0022DE: format unsigned 16-bit D0 as 5 space-padded decimal tiles backwards from A0, ORed with D6 upper byte. */
#include "kk_auto.h"

/* ROM 0x00233C: emit one decimal digit (or fill char D5.b if quotient is 0), updating D4 to remainder. */
static int sKk_002344(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d5w = 0x0030u;                                        /* 0x002344 move.w #$30,d5 */
    uint16_t d6w;
    uint16_t rem;

    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);         /* 0x002348 move.b d4,d6 */
    d6w = (uint16_t)((r->d[6] & 0xFFFFu) + d5w);                   /* 0x00234A add.w d5,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    r->a[0] -= 2u;                                                 /* 0x00234C move.w d6,-(a0) */
    wr16(m, r->a[0], d6w);
    rem = (uint16_t)(r->d[4] >> 16);                               /* 0x00234E swap d4 */
    r->d[4] = (uint32_t)(int32_t)(int16_t)rem;                     /* 0x002350 ext.l d4 */
    r->a[7] += 4u;                                                 /* 0x002352 rts */
    return 0;
}

static int sKk_00233C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t div = (uint16_t)(r->d[7] & 0xFFFFu);
    uint32_t dvd = r->d[4];
    uint16_t q = (uint16_t)(dvd / div);                            /* 0x00233C divu.w d7,d4 */
    uint16_t rem = (uint16_t)(dvd % div);

    r->d[4] = ((uint32_t)rem << 16) | q;
    if (q != 0u) {                                                 /* 0x00233E bne.b $2344 */
        return sKk_002344(m, r);
    }
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (r->d[5] & 0xFFu);         /* 0x002340 move.b d5,d6 */
    r->a[0] -= 2u;                                                 /* 0x00234C move.w d6,-(a0) */
    wr16(m, r->a[0], (uint16_t)(r->d[6] & 0xFFFFu));
    r->d[4] = (uint32_t)(int32_t)(int16_t)rem;                     /* 0x00234E..0x002350 swap d4; ext.l d4 */
    r->a[7] += 4u;                                                 /* 0x002352 rts */
    return 0;
}

int Kk_0022DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];

    if (r->pc == 0x0000230Au) {                                    /* signed byte, with a blank or '-' as the last tile */
        push_long(m, r, d7);                                       /* 0x00230A movem.l d4-d7,-(a7) */
        push_long(m, r, d6);
        push_long(m, r, d5);
        push_long(m, r, d4);
        r->pc = rd32(m, r->a[7] + 16u);                            /* the rts at the end goes here */
        r->d[4] = r->d[0] & 0xFFu;                                 /* 0x00230E move.l d0,d4 ; 0x002310 andi.l #$ff,d4 */
        r->a[0] -= 2u;
        wr16(m, r->a[0], 0x8420u);                                 /* 0x002316 move.w #$8420,-(a0) */
        if ((r->d[4] & 0x80u) != 0u) {                             /* 0x00231A tst.b d4 ; 0x00231C bpl.b $2328 */
            r->d[4] = 0x100u - r->d[4];                            /* 0x00231E neg.b d4 */
            r->a[0] += 2u;                                         /* 0x002320 lea.l $2(a0),a0 */
            r->a[0] -= 2u;
            wr16(m, r->a[0], 0x842Du);                             /* 0x002324 move.w #$842d,-(a0) */
        }
        r->d[5] = set_word(r->d[5], 0x0020u);                      /* 0x002328 move.w #$20,d5 */
        goto L_00232C;
    }
    push_long(m, r, d7);                                           /* 0x0022DE movem.l d4-d7,-(a7) */
    push_long(m, r, d6);
    push_long(m, r, d5);
    push_long(m, r, d4);

    r->d[4] = r->d[0] & 0xFFFFu;                                   /* 0x0022E2..0x0022E4 moveq #0,d4; move.w d0,d4 */
    r->d[5] = set_word(r->d[5], 0x0020u);                          /* 0x0022E6 move.w #$20,d5 */
    r->d[7] = set_word(r->d[7], 0x2710u);                          /* 0x0022EA move.w #$2710,d7 */
    push_long(m, r, 0x000022F0u);                                  /* 0x0022EE bsr.b $233c */
    sKk_00233C(m, r);

    r->d[7] = set_word(r->d[7], 0x03E8u);                          /* 0x0022F0 move.w #$3e8,d7 */
    push_long(m, r, 0x000022F6u);                                  /* 0x0022F4 bsr.b $233c */
    sKk_00233C(m, r);

    /* 0x0022F6 bra.b $232c */
L_00232C:
    r->d[7] = 0x00000064u;                                         /* 0x00232C moveq #$64,d7 */
    push_long(m, r, 0x00002330u);                                  /* 0x00232E bsr.b $233c */
    sKk_00233C(m, r);

    r->d[7] = 0x0000000Au;                                         /* 0x002330 moveq #$a,d7 */
    push_long(m, r, 0x00002334u);                                  /* 0x002332 bsr.b $233c */
    sKk_00233C(m, r);

    push_long(m, r, 0x00002336u);                                  /* 0x002334 bsr.b $2344 */
    sKk_002344(m, r);

    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x002336 movem.l (a7)+,d4-d7 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                                 /* 0x00233A rts */
    return 0;
}
