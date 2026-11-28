/* ROM 0x00393C: create one object from the spawn record staged at A5-0x60C0
 * (type), -0x60C6 (x), -0x60C4 (y), -0x60C2 (id): take an object block from
 * the pool at A5-0x60EE (0x39C0), attach an anim block from the A5-0xAE8 free
 * list (0xA68FE), link the object into the A5-0x60E2 list, copy the staged
 * words, and run the per-type initialiser picked from the 0xA6352 pointer
 * table by (id-1)&0xFF. D0 = the new object, 0 when a pool ran dry. */
#include "ea_auto.h"

/* 0x004D70-style object prologue shared by the initialisers: 0x003A4A installs
 * the four handler slots, arms +0x20 at +0x34 and the 0x3A7A script loop, then
 * rts's back to the caller of the initialiser. */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                        /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x003A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                 /* 0x003A78 rts */
}

/* 0x0A6954: release the anim block at A4+4 onto the A5-0xAE8 free list. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;                                  /* 0x0A6954 move.l $4(a4),d0 */
    if (d0 != 0u) {
        r->a[1] = d0;                              /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u);           /* 0x0A695C */
        r->a[0] -= 4u;                             /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, r->a[0], r->a[1]);
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6962 */
        wr8(m, r->a[1] + 0x13u, 0x00u);            /* 0x0A6966 */
        wr32(m, a4 + 0x04u, 0u);                   /* 0x0A696C */
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

/* 0x0039C0: pop an object block off the A5-0x60EE pool and clear it with
 * 0x0039E0. D0 = the block (A4 points at it), 0 when the pool is exhausted. */
static void s_39c0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[0] = rd32(m, a5 - 0x60EEu);               /* 0x0039C0 */
    if (r->a[0] < 0x00403090u) {                   /* 0x0039C4 cmpa.l #$403090,a0 */
        r->a[4] = rd32(m, r->a[0]);                /* 0x0039CC movea.l (a0),a4 */
        r->d[0] = r->a[4];                         /* 0x0039CE move.l a4,d0 */
        wr32(m, r->a[0], 0u);                      /* 0x0039D0 clr.l (a0)+ */
        r->a[0] += 4u;
        wr32(m, a5 - 0x60EEu, r->a[0]);            /* 0x0039D2 */
        push_long(m, r, 0x0039DAu);                /* 0x0039D6 bsr.w $39e0 */
        (void)Ea_0039E0(m, r);
    } else {
        r->d[0] = 0u;                              /* 0x0039DC moveq #$0,d0 */
    }
    r->a[7] += 4u;                                 /* 0x0039DE rts */
}

/* 0x0A68FE: pop an anim block off the A5-0xAE8 free list, hang it on A4+4 and
 * clear it. D0 = the block, 0 when the list is exhausted. */
static void s_a68fe(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    r->a[0] = rd32(m, a5 - 0x0AE8u);               /* 0x0A68FE */
    if (r->a[0] < 0x00407518u) {                   /* 0x0A6902 cmpa.l #$407518,a0 */
        r->a[1] = rd32(m, r->a[0]);                /* 0x0A690A movea.l (a0),a1 */
        r->d[0] = r->a[1];                         /* 0x0A690C move.l a1,d0 */
        wr32(m, r->a[0], 0u);                      /* 0x0A690E clr.l (a0)+ */
        r->a[0] += 4u;
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6910 */
        wr32(m, a4 + 0x0004u, r->a[1]);            /* 0x0A6914 */
        wr16(m, r->a[1] + 0x00u, 0u);              /* 0x0A6918 clr.w (a1) */
        wr16(m, r->a[1] + 0x08u, 0u);              /* 0x0A691A */
        wr16(m, r->a[1] + 0x04u, 0u);              /* 0x0A691E */
        wr16(m, r->a[1] + 0x0Cu, 0u);              /* 0x0A6922 */
        wr16(m, r->a[1] + 0x10u, 0u);              /* 0x0A6926 */
        wr8(m, r->a[1] + 0x12u, 0xFFu);            /* 0x0A692A move.b #$ff,$12(a1) */
        wr8(m, r->a[1] + 0x13u, 0x00u);            /* 0x0A6930 clr.b $13(a1) */
    } else {
        r->d[0] = 0u;                              /* 0x0A6936 moveq #$0,d0 */
    }
    r->a[7] += 4u;                                 /* 0x0A6938 rts */
}

/* 0x0B9E32: type 0x37 initialiser. */
static void s_b9e32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t f = (uint16_t)(rd16(m, a4 + 0x005Eu) & ~0x4000u); /* bfclr $5e{1:1} */

    wr16(m, a4 + 0x005Eu, f);                      /* 0x0B9E32 */
    wr16(m, a4 + 0x0090u, 0u);                     /* 0x0B9E38 clr.w $90(a4) */
    wr16(m, a4 + 0x0056u, 0u);                     /* 0x0B9E3C */
    wr32(m, a4 + 0x001Cu, 0x000B9FBAu);            /* 0x0B9E42 */
    s_3a4a(m, r);                                  /* 0x0B9E4A jmp $3a4a.l */
}

/* 0x0BC09C: type 0x38 initialiser. */
static void s_bc09c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t f = (uint16_t)(rd16(m, a4 + 0x005Eu) & ~0x4000u); /* bfclr $5e{1:1} */

    wr16(m, a4 + 0x005Eu, f);                      /* 0x0BC09C */
    wr16(m, a4 + 0x0090u, 0u);                     /* 0x0BC0A2 clr.w $90(a4) */
    wr16(m, a4 + 0x0056u, 0u);                     /* 0x0BC0A6 */
    wr32(m, a4 + 0x001Cu, 0x000BC13Cu);            /* 0x0BC0AC */
    s_3a4a(m, r);                                  /* 0x0BC0B4 jmp $3a4a.l */
}

/* 0x0BCA58: type 0x93 initialiser. The id is split by two signed divides:
 * the second quotient picks the script and the remainder word lands in +0x90. */
static void s_bca58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d7, d0;
    uint16_t f = (uint16_t)(rd16(m, a4 + 0x005Eu) & ~0x4000u); /* bfclr $5e{1:1} */

    wr16(m, a4 + 0x005Eu, f);                      /* 0x0BCA58 */
    wr32(m, a4 + 0x0090u, 0xFFFFFFFFu);            /* 0x0BCA5E */
    wr16(m, a4 + 0x00D4u, 0u);                     /* 0x0BCA66 */
    wr16(m, a4 + 0x0056u, 0u);                     /* 0x0BCA6A */
    wr16(m, a4 + 0x0052u, 0u);                     /* 0x0BCA70 */
    wr16(m, a4 + 0x0054u, 0u);                     /* 0x0BCA76 */
    wr16(m, a4 + 0x0064u, 0u);                     /* 0x0BCA7C */
    wr16(m, a4 + 0x0068u, 0u);                     /* 0x0BCA82 */
    push_long(m, r, 0x0BCA8Eu);                    /* 0x0BCA88 jsr $a6954.l */
    s_a6954(m, r);

    d7 = rd16(m, a4 + 0x005Cu);                    /* 0x0BCA8E/0x0BCA90 */
    wr32(m, a4 + 0x0064u, 0u);                     /* 0x0BCA94 clr.l $64(a4) */
    /* 0x0BCA98 divs.w #$64,d7: quotient low word, remainder high word */
    d7 = ((d7 % 100u) << 16) | (d7 / 100u);
    d7 = (uint32_t)(int32_t)(int16_t)(uint16_t)d7; /* 0x0BCA9C ext.l d7 */
    /* 0x0BCA9E divs.w #$a,d7 */
    {
        uint32_t q = (uint32_t)(int32_t)d7 / 10u;
        uint32_t rem = (uint32_t)(int32_t)d7 % 10u;
        d7 = (rem << 16) | (q & 0xFFFFu);
    }
    d0 = d7;                                       /* 0x0BCAA2 */
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x0BCAA4 swap d0 */
    r->d[0] = d0;
    r->d[7] = d7;
    if ((uint16_t)d7 != 0u) {                      /* 0x0BCAA6 tst.w d7 ; beq.b $bcab6 */
        wr16(m, a4 + 0x005Cu, (uint16_t)d7);       /* 0x0BCAAA */
        wr16(m, a4 + 0x0090u, (uint16_t)d0);       /* 0x0BCAAE */
    } else {
        wr16(m, a4 + 0x005Cu, (uint16_t)d0);       /* 0x0BCAB6 */
    }
    wr32(m, a4 + 0x001Cu, 0x000BCC4Cu);            /* 0x0BCABA */
    s_3a4a(m, r);                                  /* 0x0BCAC2 jmp $3a4a.l */
}

/* 0x15F666: type 0x7D initialiser (record 0x17D & 0xFF). */
static void s_15f666(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    wr16(m, a4 + 0x005Eu, 0u);                     /* 0x15F666 */
    wr16(m, a4 + 0x004Eu, 2u);                     /* 0x15F66C */
    wr16(m, a4 + 0x0052u, 0u);                     /* 0x15F672 */
    wr16(m, a4 + 0x0054u, 3u);                     /* 0x15F678 */
    wr16(m, a4 + 0x0096u, 0x001Au);                /* 0x15F67E */
    if (rd16(m, a5 - 0x6104u) == 2u)               /* 0x15F684 */
        wr16(m, a4 + 0x0096u, 0x0074u);            /* 0x15F68E */
    if (rd16(m, a5 - 0x6104u) == 3u)               /* 0x15F694 */
        wr16(m, a4 + 0x0096u, 0x0066u);            /* 0x15F69E */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x15F6A4 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x15F6A8 */
    push_long(m, r, 0x15F6B2u);                    /* 0x15F6AC jsr $bd9f2.l */
    (void)Ea_0BD9F2(m, r);
    wr16(m, a4 + 0x004Au, (uint16_t)r->d[0]);      /* 0x15F6B2 */
    wr32(m, a4 + 0x001Cu, 0x0015F896u);            /* 0x15F6B6 */
    r->a[0] = a4 + 0x0034u;                        /* 0x15F6BE lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x15F6C2 */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x15F6C6 clr.w $44(a4) */
    push_long(m, r, 0x15F6D0u);                    /* 0x15F6CA jsr $a6954.l */
    s_a6954(m, r);
    wr32(m, a4 + 0x0004u, 0u);                     /* 0x15F6D0 move.l #$0,$4(a4) */
    s_3a4a(m, r);                                  /* 0x15F6D8 jmp $3a4a.l */
}

int Ea_00393C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d1, a4;
    uint16_t type;

    /* 0x00393C movem.l d1-d2/a0-a2/a4,-(a7) */
    r->a[7] -= 24u;
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[2]);
    wr32(m, r->a[7] + 8u, r->a[1]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->d[2]);
    wr32(m, r->a[7] + 20u, r->d[1]);

    push_long(m, r, 0x003944u);                    /* 0x003940 bsr.w $39c0 */
    s_39c0(m, r);
    push_long(m, r, r->d[0]);                      /* 0x003944 movem.l d0,-(a7) */

    if (r->d[0] != 0u) {                           /* 0x003948 tst.l d0 ; beq.b $39b6 */
        push_long(m, r, 0x003952u);                /* 0x00394C jsr $a68fe.l */
        s_a68fe(m, r);
        if (r->d[0] != 0u) {                       /* 0x003952 tst.l d0 ; beq.b $39b6 */
            a4 = r->a[4];
            /* 0x003956 addq.w #$1,-$60f0(a5) */
            wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) + 1u));
            wr32(m, a4 + 0x0038u, 0u);             /* 0x00395A */
            /* 0x003962 move.l -$60e2(a5),d1 ; 0x003966 bne.b $396c */
            d1 = rd32(m, a5 - 0x60E2u);
            if (d1 == 0u)
                wr32(m, a5 - 0x60E6u, a4);         /* 0x003968 */
            wr32(m, a5 - 0x60E2u, a4);             /* 0x00396C */
            wr32(m, a4 + 0x0034u, d1);             /* 0x003970 */
            if (d1 != 0u) {                        /* 0x003974 beq.b $397c */
                r->a[0] = d1;                      /* 0x003976 movea.l d1,a0 */
                wr32(m, d1 + 0x0038u, a4);         /* 0x003978 */
            }
            wr16(m, a4 + 0x005Cu, rd16(m, a5 - 0x60C0u)); /* 0x00397C */
            wr16(m, a4 + 0x00D2u, rd16(m, a5 + 0x1BACu)); /* 0x003982 */
            wr16(m, a4 + 0x0046u, rd16(m, a5 - 0x60C6u)); /* 0x003988 */
            wr16(m, a4 + 0x004Au, rd16(m, a5 - 0x60C4u)); /* 0x00398E */

            /* 0x003994 move.w -$60c2(a5),d1 ; 0x003998 move.w d1,$5a(a4) */
            type = rd16(m, a5 - 0x60C2u);
            d1 = set_word(r->d[1], type);
            r->d[1] = d1;
            wr16(m, a4 + 0x005Au, (uint16_t)d1);
            /* 0x00399C subq.w #$1,d1 ; 0x00399E andi.w #$ff,d1 */
            d1 = set_word(d1, (uint16_t)(((uint16_t)d1 - 1u) & 0x00FFu));
            r->d[1] = d1;
            /* 0x0039A2 lea.l $a6352.l,a0 ; 0x0039A8 movea.l (a0,d1.w*4),a1 */
            r->a[0] = 0x000A6352u;
            r->a[1] = rd32(m, 0x000A6352u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 4u);
            /* 0x0039AC movem.l d0,-(a7) ; 0x0039B0 jsr (a1) ; 0x0039B2 movem.l (a7)+,d0 */
            push_long(m, r, r->d[0]);
            push_long(m, r, 0x0039B2u);
            switch (r->a[1]) {
            case 0x0B9E32u: s_b9e32(m, r); break;
            case 0x0BC09Cu: s_bc09c(m, r); break;
            case 0x0BCA58u: s_bca58(m, r); break;
            case 0x15F666u: s_15f666(m, r); break;
            case 0x158724u: (void)Ea_158724(m, r); break;
            default: r->a[7] += 4u; break;
            }
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
    }

    r->d[0] = rd32(m, r->a[7]);                    /* 0x0039B6 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    /* 0x0039BA movem.l (a7)+,d1-d2/a0-a2/a4 */
    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->d[2] = rd32(m, r->a[7] + 16u);
    r->d[1] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                /* 0x0039BE rts */
    return 0;
}
