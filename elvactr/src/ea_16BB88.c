/* ROM 0x16BB88: per-frame elevator rider check. Skip when the object's +0x5E
 * flags carry bit 2 or bit 4, else ask 0x5924 about the floor under the rider;
 * if it returns an object in A0 with D0.w == 0, the same parity bit as
 * A4+0xAC, +0x38 == 0, +0x3A < 0 and +0x32 > 0, and the rider is more than
 * 0x40 away from the car, arm the 0x16C56E handler and the +0x34 local frame. */
#include "ea_auto.h"

/* 0x0BD5B6 / 0x0BD620: search the left (0x0BD5B6: map A5+0x98C, miss 0x8000)
 * or right (0x0BD620: map A5+0x990, miss 0x7FFF) edge of the selected map row
 * around (D0.w depth, D1.w position). D0.w = the edge key, A0 = the record, and
 * D2 is preserved through the stack word the routine pushes. */
static void s_edge(const f3mem_t *m, f3regs_t *r, int right)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x000BD5AEu;
    uint16_t edge = right ? 0x7FFFu : 0x8000u;
    uint16_t row = (uint16_t)((int16_t)(uint16_t)(r->d[0] - rd16(m, a5 + 0x99Au)) >> 1);
    uint16_t col = (uint16_t)((int16_t)(uint16_t)(r->d[1] - rd16(m, a5 + 0x998u)) >> 2);

    push_word(m, r, (uint16_t)r->d[2]);            /* 0x0BD5B6/0x0BD620 move.w d2,-(a7) */
    if (row < rd16(m, a5 + 0x99Eu) &&              /* 0x0BD5BE/0x0BD628 cmp.w ; bcc */
        col < rd16(m, a5 + 0x99Cu)) {              /* 0x0BD5CC/0x0BD636 */
        int16_t key;

        a0 = rd32(m, a5 + (right ? 0x990u : 0x98Cu)); /* 0x0BD5D2/0x0BD63C */
        /* 0x0BD5F8/0x0BD662 move.w (a0,d0.w*2),d0 ; neg.w d0 ;
         * adda.w -$2(a0,d0.w),a0 ; subq.w #$4,a0 */
        key = (int16_t)(0u - rd16(m, a0 + (uint32_t)(int32_t)(int16_t)row * 2u));
        a0 += (uint32_t)(int32_t)(int16_t)
              rd16(m, a0 + (uint32_t)(int32_t)key * 2u - 2u);
        a0 -= 4u;
        /* 0x0BD604/0x0BD66E addq.w #$4,a0 ; cmp.w (a0),d1 ; blt/bgt */
        edge = rd16(m, a0);
        while (right ? (int16_t)(uint16_t)r->d[1] > (int16_t)edge
                     : (int16_t)(uint16_t)r->d[1] < (int16_t)edge) {
            a0 += 4u;
            edge = rd16(m, a0);
        }
        edge = rd16(m, a0);                        /* 0x0BD60A/0x0BD674 (a0)+,d0 */
        a0 += 2u;
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* adda.w (a0),a0 */
    }
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], edge);
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7])); /* 0x0BD60E/0x0BD678 (a7)+,d2 */
    r->a[7] += 2u + 4u;                            /* the pop plus its own rts */
}

/* 0x5986: re-ask 0x471A, then D0.w = (D0.w > A4+0x46 ? 1 : 0) ^ A4+0xAC and
 * D1.w = A4+0xAC. */
static void s_5986(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    push_long(m, r, 0x598Au);                      /* 0x5986 jsr $471a.w */
    (void)Ea_00471A(m, r);
    /* 0x598A cmp.w $46(a4),d0 ; 0x598E sgt.b d0 ; 0x5990 andi.w #$1,d0 */
    d0 = r->d[0];
    d0 = (d0 & 0xFFFFFF00u) |
         ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a4 + 0x0046u) ? 0x000000FFu : 0u);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 1u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x00ACu)); /* 0x5994 move.w $ac(a4),d1 */
    r->d[0] = set_word(d0, (uint16_t)((uint16_t)d0 ^ (uint16_t)r->d[1])); /* 0x5998 eor.w */
    r->a[7] += 4u;                                 /* 0x599A rts */
}

/* 0x5924: with D7 = 4, ask 0x471A for the rider state and accept its row only
 * when the caller's D1.w is within 4 of A4+0x4A. D0 = 0xFFFFFFFF when it is
 * not, else the parity answer of 0x5986. D1/D2 come back shifted up one
 * register, because the ROM pushes d0-d1 and pops d1-d2. */
static void s_5924(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d1, d2;

    r->d[7] = 4u;                                  /* 0x5924 moveq #$4,d7 */
    push_long(m, r, 0x592Eu);                      /* 0x592A jsr $471a.w */
    (void)Ea_00471A(m, r);

    r->a[7] -= 8u;                                 /* 0x592E movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    d1 = r->d[1];                                  /* 0x5932 sub.w $4a(a4),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a4 + 0x004Au)));
    if ((int16_t)(uint16_t)d1 < 0)                 /* 0x5936 tst.w ; 0x593A neg.w d1 */
        d1 = set_word(d1, (uint16_t)(0u - (uint16_t)d1));
    r->d[1] = d1;
    if ((uint16_t)d1 > (uint16_t)r->d[7]) {        /* 0x593C cmp.w d7,d1 ; 0x593E bls */
        r->d[0] = 0xFFFFFFFFu;                     /* 0x5940 moveq #$ff,d0 */
        goto l_5980;
    }

    d2 = set_word(r->d[2], (uint16_t)r->d[0]);     /* 0x5944 move.w d0,d2 */
    r->d[2] = d2;
    r->d[3] = set_word(r->d[3],
                       (uint16_t)(rd16(m, a4 + 0x004Au) - 0x0010u)); /* 0x5946/0x594A */
    if ((int16_t)(uint16_t)d2 < (int16_t)rd16(m, a4 + 0x0046u)) { /* 0x594E cmp.w ; blt */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]); /* 0x5968 move.w d3,d0 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0046u)); /* 0x596A */
        push_long(m, r, 0x5974u);                  /* 0x596E jsr $bd5b6.l */
        s_edge(m, r, 0);
        if ((int16_t)(uint16_t)r->d[0] < (int16_t)(uint16_t)d2) /* 0x5974 cmp.w ; blt */
            goto l_597c;
        r->d[0] = 0xFFFFFFFFu;                     /* 0x5978 moveq #$ff,d0 */
        goto l_5980;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]); /* 0x5954 move.w d3,d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0046u)); /* 0x5956 */
    push_long(m, r, 0x5960u);                      /* 0x595A jsr $bd620.l */
    s_edge(m, r, 1);
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)(uint16_t)d2) /* 0x5960 cmp.w ; bgt */
        goto l_597c;
    r->d[0] = 0xFFFFFFFFu;                         /* 0x5964 moveq #$ff,d0 */
    goto l_5980;

l_597c:
    push_long(m, r, 0x5980u);                      /* 0x597C bsr.w $5986 */
    s_5986(m, r);
l_5980:
    r->d[1] = rd32(m, r->a[7] + 0u);               /* 0x5980 movem.l (a7)+,d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                 /* 0x5984 rts */
}

/* 0x5C16: step the A5-0x785E counter with 0x1338 and copy its new word into
 * A4+0xEE. */
static void s_5c16(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x5C1Au);                      /* 0x5C16 jsr $1338.w */
    (void)Ea_001338(m, r);
    /* 0x5C1A move.w -$785e(a5),$ee(a4) */
    wr16(m, r->a[4] + 0x00EEu, rd16(m, r->a[5] - 0x785Eu));
    r->a[7] += 4u;                                 /* 0x5C20 rts */
}

int Ea_16BB88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t f = rd16(m, a4 + 0x005Eu);

    if (f & 0x2000u) goto l_bbfc;                  /* 0x16BB88 bftst $5e(a4){2:1} */
    if (f & 0x0800u) goto l_bbfc;                  /* 0x16BB90 bftst $5e(a4){4:1} */

    push_long(m, r, 0x16BB9Cu);                    /* 0x16BB98 jsr $5924.w */
    s_5924(m, r);

    if (r->a[0] == 0u) goto l_bbfc;                /* 0x16BB9C tst.l a0 */
    if ((uint16_t)r->d[0] != 0u) goto l_bbfc;      /* 0x16BBA0 tst.w d0 */

    /* 0x16BBA4 move.w $6a(a0),d0 ; 0x16BBA8 move.w $ac(a4),d1 ;
     * 0x16BBAC eor.w d0,d1 ; 0x16BBAE andi.w #$1,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x006Au));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x00ACu));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] ^ (uint16_t)r->d[0]));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 1u));
    if ((uint16_t)r->d[1] != 0u) goto l_bbfc;      /* 0x16BBB2 bne.b */

    if ((int16_t)rd16(m, r->a[0] + 0x0038u) != 0) goto l_bbfc; /* 0x16BBB4 bne.b */
    if ((int16_t)rd16(m, r->a[0] + 0x003Au) >= 0) goto l_bbfc; /* 0x16BBB8 bge.b */
    if ((int16_t)rd16(m, r->a[0] + 0x0032u) <= 0) goto l_bbfc; /* 0x16BBBC ble.b */

    if (rd16(m, a4 + 0x00ACu) == 0u) {             /* 0x16BBC0 tst.w $ac(a4) ; beq.b */
        /* 0x16BBD6 move.w $46(a4),d0 ; 0x16BBDA sub.w $c0(a4),d0 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));
        r->d[0] = set_word(r->d[0],
                           (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x00C0u)));
    } else {
        /* 0x16BBCC move.w $c2(a4),d0 ; 0x16BBD0 sub.w $46(a4),d0 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x00C2u));
        r->d[0] = set_word(r->d[0],
                           (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x0046u)));
    }
    if ((int16_t)(uint16_t)r->d[0] <= 0x0040) goto l_bbfc; /* 0x16BBDE cmpi.w #$40 ; ble */

    wr32(m, a4 + 0x001Cu, 0x0016C56Eu);            /* 0x16BBE4 move.l #$16c56e,$1c(a4) */
    r->a[0] = a4 + 0x0034u;                        /* 0x16BBEC lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x16BBF0 move.l a0,$20(a4) */
    push_long(m, r, 0x16BBF8u);                    /* 0x16BBF4 jsr $5c16.w */
    s_5c16(m, r);
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x16BBF8 clr.w $44(a4) */

l_bbfc:
    r->a[7] += 4u;                                 /* 0x16BBFC rts */
    return 0;
}
