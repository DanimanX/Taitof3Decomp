/* ROM 0x0043D8: raise the object's touch/contact message. It stages D0, D1
 * and the message id at A5-0x60C6/-0x60C4/-0x60C2 (0x401F3A..0x401F3E) and
 * calls 0x00393C: id 0x88 when the priority word A4+0x62 is positive, 0x89
 * otherwise. A0 is saved and restored across the call.
 *
 *   0043D8  movem.l a0,-(a7) ; tst.w $62(a4) ; bgt.b $43F8
 *   0043E2  w(A5-0x60C6)=d0 ; w(A5-0x60C4)=d1 ; w(A5-0x60C2)=0x89 ; jsr $393C
 *   0043F6  bra.b $440C
 *   0043F8  w(A5-0x60C6)=d0 ; w(A5-0x60C4)=d1 ; w(A5-0x60C2)=0x88 ; jsr $393C
 *   00440C  movem.l (a7)+,a0 ; rts
 *
 * 0x00393C spawns from the staged record and runs the initialiser that
 * (id-1)&0xFF picks out of the 0x0A6352 table; the two ids staged here,
 * 0x88 and 0x89, are 0x0BC23A and 0x0BC25E. */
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

/* 0x0BC23A: type 0x88 initialiser. Clears flag bit 1 of A4+0x5E, +0x90 and
 * +0x56, releases any anim block and points the script at 0x0BC448. */
static void s_bc23a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t f = (uint16_t)(rd16(m, a4 + 0x005Eu) & ~0x4000u); /* bfclr $5e{1:1} */

    wr16(m, a4 + 0x005Eu, f);                      /* 0x0BC23A */
    wr16(m, a4 + 0x0090u, 0u);                     /* 0x0BC240 clr.w $90(a4) */
    wr16(m, a4 + 0x0056u, 0u);                     /* 0x0BC244 move.w #$0,$56(a4) */
    push_long(m, r, 0x0BC250u);                    /* 0x0BC24A jsr $a6954.l */
    s_a6954(m, r);
    wr32(m, a4 + 0x001Cu, 0x000BC448u);            /* 0x0BC250 move.l #$bc448,$1c(a4) */
    s_3a4a(m, r);                                  /* 0x0BC258 jmp $3a4a.l */
}

/* 0x0BC25E: type 0x89 initialiser, as 0x0BC23A but script 0x0BC3D6. */
static void s_bc25e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t f = (uint16_t)(rd16(m, a4 + 0x005Eu) & ~0x4000u); /* bfclr $5e{1:1} */

    wr16(m, a4 + 0x005Eu, f);                      /* 0x0BC25E */
    wr16(m, a4 + 0x0090u, 0u);                     /* 0x0BC264 clr.w $90(a4) */
    wr16(m, a4 + 0x0056u, 0u);                     /* 0x0BC268 move.w #$0,$56(a4) */
    push_long(m, r, 0x0BC274u);                    /* 0x0BC26E jsr $a6954.l */
    s_a6954(m, r);
    wr32(m, a4 + 0x001Cu, 0x000BC3D6u);            /* 0x0BC274 move.l #$0bc3d6,$1c(a4) */
    s_3a4a(m, r);                                  /* 0x0BC27C jmp $3a4a.l */
}

/* 0x00393C: create one object from the spawn record staged at A5-0x60C0
 * (type), -0x60C6 (x), -0x60C4 (y), -0x60C2 (id): take an object block from
 * the pool at A5-0x60EE, attach an anim block from the A5-0xAE8 free list,
 * link the object into the A5-0x60E2 list, copy the staged words, and run the
 * initialiser picked from the 0xA6352 table by (id-1)&0xFF. D0 = the new
 * object, 0 when a pool ran dry. Returns -1 for an initialiser this file does
 * not carry. */
static int s_393c(const f3mem_t *m, f3regs_t *r)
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
            case 0x0BC23Au: s_bc23a(m, r); break;
            case 0x0BC25Eu: s_bc25e(m, r); break;
            default: return -1;                    /* initialiser not carried */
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

int Ea_0043D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                                /* 0x0043D8 movem.l a0,-(a7) */
    wr32(m, r->a[7], r->a[0]);

    if ((int16_t)rd16(m, r->a[4] + 0x0062u) > 0) {    /* 0x0043DC tst.w $62(a4) ; bgt */
        wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);     /* 0x0043F8 move.w d0,-$60c6(a5) */
        wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);     /* 0x0043FC move.w d1,-$60c4(a5) */
        wr16(m, a5 - 0x60C2u, 0x0088u);               /* 0x004400 move.w #$88,-$60c2(a5) */
        push_long(m, r, 0x00440Cu);                   /* 0x004406 jsr $393C.l */
    } else {
        wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);     /* 0x0043E2 move.w d0,-$60c6(a5) */
        wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);     /* 0x0043E6 move.w d1,-$60c4(a5) */
        wr16(m, a5 - 0x60C2u, 0x0089u);               /* 0x0043EA move.w #$89,-$60c2(a5) */
        push_long(m, r, 0x0043F6u);                   /* 0x0043F0 jsr $393C.l */
    }
    if (s_393c(m, r) < 0)                             /* 0x0043F6 bra.b $440C */
        return -1;

    r->a[0] = rd32(m, r->a[7]);                       /* 0x00440C movem.l (a7)+,a0 */
    r->a[7] = sp + 4u;                                /* 0x004410 rts */
    return 0;
}
