/* ROM 0x0BF906: state-id driven damage/score add on the object in A0.
 *
 *   0BF906  d0.w -= 9
 *   0BF90A  d0 = long table[0x0BF8FA + d0.w*4]        (PC-relative, scale 4)
 *   0BF90E  movem.l d0/a0,-(a7)
 *   0BF912  d0 = word 0xBE(a0) ; jsr $15039A          (state still active?)
 *   0BF91C  movem.l (a7)+,d0/a0
 *   0BF920  beq *+2              ; inactive -> keep the value as is
 *   0BF922  add.l d0,d0          ; active   -> double it
 *   0BF924  add.l d0, 0x62(a0)
 *   0BF928  a0 = long 0x0C4E84 ; play the word it points at (0x002F3A)
 *
 * The movem pair restores D0 (the table value) and A0, so the 0x15039A check
 * only steers the doubling. A0 ends at the ROM pointer from 0x0C4E84. */
#include "ea_auto.h"

/* ROM 0x15039A: 0 when the state id D0.w (offset by A5+0x1BC6 into the
 * 0x40CA68 word table) is one of the two "still live" markers 0xBBBB / 0x0B0B,
 * -1 otherwise (and always -1 while A5+0x3790 is set). Leaves A0 = A5+0x4A68;
 * returns the Z flag (1 for the moveq #0 path). */
static int h_15039A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;

    if (rd16(m, a5 + 0x3790u) != 0u) {                  /* 0x15039A bne */
        r->d[0] = 0xFFFFFFFFu;                          /* 0x1503BE moveq #$ff,d0 */
        r->a[7] += 4u;
        return 0;
    }
    r->a[0] = a5 + 0x4A68u;                             /* 0x1503A2 lea */
    d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)); /* 0x1503A6 */
    r->d[0] = set_word(r->d[0], d0);
    {
        uint32_t ea = a5 + 0x4A68u + (uint32_t)(int32_t)(int16_t)d0 * 2u;
        uint16_t v = rd16(m, ea);                       /* 0x1503AA cmpi.w #$bbbb */
        if (v == 0xBBBBu) {                             /* 0x1503B0 beq */
            r->d[0] = 0u;                               /* 0x1503C2 moveq #0,d0 */
            r->a[7] += 4u;
            return 1;
        }
        if (v == 0x0B0Bu) {                             /* 0x1503B4 cmpi.w #$b0b */
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 1;
        }
    }
    r->d[0] = 0xFFFFFFFFu;                              /* 0x1503BE moveq #$ff,d0 */
    r->a[7] += 4u;
    return 0;
}

int Ea_0BF906(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0;

    d0 = (uint16_t)((uint16_t)r->d[0] - 9u);            /* 0x0BF906 subi.w #$9,d0 */
    r->d[0] = set_word(r->d[0], d0);
    /* 0x0BF90A move.l $bf8fa(pc,d0.w),d0: extension word at 0x0BF90C with
     * disp8 = -0x12, index D0.w sign-extended, scale 4. */
    r->d[0] = rd32(m, 0x000BF8FAu + (uint32_t)(int32_t)(int16_t)d0 * 4u);

    /* 0x0BF90E movem.l d0/a0,-(a7) */
    push_long(m, r, a0);
    push_long(m, r, r->d[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0xBEu));   /* 0x0BF912 */
    push_long(m, r, 0x0BF91Cu);                         /* 0x0BF916 jsr $15039a.l */
    {
        int live = h_15039A(m, r);

        r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0BF91C movem.l (a7)+ */
        r->a[0] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        if (!live)                                      /* 0x0BF920 beq */
            r->d[0] = r->d[0] + r->d[0];                /* 0x0BF922 add.l d0,d0 */
    }

    wr32(m, r->a[0] + 0x62u,                            /* 0x0BF924 add.l d0,$62(a0) */
         rd32(m, r->a[0] + 0x62u) + r->d[0]);

    r->a[0] = rd32(m, 0x000C4E84u);                     /* 0x0BF928 movea.l $c4e84.l,a0 */
    push_word(m, r, rd16(m, r->a[0]));                  /* 0x0BF92E move.w (a0),-(a7) */
    push_long(m, r, 0x0BF936u);                         /* 0x0BF930 jsr $2f3a.l */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                      /* 0x0BF936 addq.l #2,a7 */
    r->a[7] += 4u;                                      /* 0x0BF938 rts */
    return 0;
}
