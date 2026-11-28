/* ROM 0x0B05A0: spawn burst for the object at A4. When the "spawned" flag
 * A5-0x60B6 is clear it clears the child's on-screen word, primes the spawn
 * parameters (A5-0x60C0..) and spawns two children of type 0x37 and 0x38 via
 * 0x00393C, then re-arms A4 with handler 0x3FD8. When the flag is set it just
 * reloads the script pointer A4+0x1C from the 0x0B0626 table. Both ends jump
 * into the shared handler dispatch 0x3FD8 -> ([$10,A4]) -> ([$14,A4]) ->
 * ([$18,A4]) -> 0x3FEA (physics 0x3FF4 + re-arm 0x3FB6). */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

static uint32_t s16(uint16_t w)
{
    return (uint32_t)(int32_t)(int16_t)w;
}

static void h_3A4A(const f3mem_t *m, f3regs_t *r);
static int h_3FD8(const f3mem_t *m, f3regs_t *r);

/* 0x003A4A: arm the object with the standard handler slots and the 0x3A7A
 * step body. Ends with its own rts. */
static void h_3A4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0Cu, 0x00003A9Au);            /* 0x003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);            /* 0x003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);            /* 0x003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);            /* 0x003A62 */
    wr32(m, a4 + 0x20u, a4 + 0x34u);             /* 0x003A6A/0x003A6E */
    wr32(m, a4 + 0x00u, 0x00003A7Au);            /* 0x003A72/0x003A76 */
}

/* 0x000B9E32: child type 0x37 init (clears the in-field bit, A4+0x90 and the
 * hold timer, installs script 0x0B9FBA), then 0x003A4A. */
static void h_B9E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & 0xBFu)); /* 0x0B9E32 bfclr {1:1} */
    wr16(m, a4 + 0x90u, 0u);                     /* 0x0B9E38 clr.w $90(a4) */
    wr16(m, a4 + 0x56u, 0u);                     /* 0x0B9E3C move.w #$0,$56(a4) */
    wr32(m, a4 + 0x1Cu, 0x000B9FBAu);            /* 0x0B9E42 */
    h_3A4A(m, r);                                /* 0x0B9E4A jmp $3a4a.l */
}

/* 0x000BC09C: child type 0x38 init (same, script 0x0BC13C), then 0x003A4A. */
static void h_BC09C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & 0xBFu)); /* 0x0BC09C bfclr {1:1} */
    wr16(m, a4 + 0x90u, 0u);                     /* 0x0BC0A2 clr.w $90(a4) */
    wr16(m, a4 + 0x56u, 0u);                     /* 0x0BC0A6 move.w #$0,$56(a4) */
    wr32(m, a4 + 0x1Cu, 0x000BC13Cu);            /* 0x0BC0AC */
    h_3A4A(m, r);                                /* 0x0BC0B4 jmp $3a4a.l */
}

/* the jsr (a1) through the 0x0A6352 type table: -1 for a type not in this draft */
static int h_type(const f3mem_t *m, f3regs_t *r, uint32_t fn)
{
    switch (fn) {
    case 0x000B9E32u: h_B9E32(m, r); return 0;
    case 0x000BC09Cu: h_BC09C(m, r); return 0;
    default: return -1;
    }
}

/* 0x0A68FE: pop a pending record from the free list A5-0xAE8, stamp it and hang
 * it on A4+0x04. D0 = the record, or 0 when the list is exhausted. */
static void h_A68FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0xAE8u);
    uint32_t a1;

    if (a0 >= 0x00407518u) {                     /* 0x0A6902 cmpa.l #$407518,a0 ; bcc */
        r->d[0] = 0u;                            /* 0x0A6936 moveq #$0,d0 */
        return;
    }
    a1 = rd32(m, a0);                            /* 0x0A690A movea.l (a0),a1 */
    r->d[0] = a1;                                /* 0x0A690C move.l a1,d0 */
    wr32(m, a0, 0u);                             /* 0x0A690E clr.l (a0)+ */
    wr32(m, a5 - 0xAE8u, a0 + 4u);               /* 0x0A6910 */
    wr32(m, a4 + 0x04u, a1);                     /* 0x0A6914 */
    wr16(m, a1, 0u);                             /* 0x0A6918 */
    wr16(m, a1 + 0x08u, 0u);                     /* 0x0A691A */
    wr16(m, a1 + 0x04u, 0u);                     /* 0x0A691E */
    wr16(m, a1 + 0x0Cu, 0u);                     /* 0x0A6922 */
    wr16(m, a1 + 0x10u, 0u);                     /* 0x0A6926 */
    wr8(m, a1 + 0x12u, 0xFFu);                   /* 0x0A692A move.b #$ff,$12(a1) */
    wr8(m, a1 + 0x13u, 0u);                      /* 0x0A6930 clr.b $13(a1) */
    r->a[1] = a1;
}

/* 0x0039C0: pop an object slot from the pool cursor A5-0x60EE (limit 0x403090),
 * make it A4 and clear its 58 longs. D0 = the object, or 0. */
static void h_39C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x60EEu);
    uint32_t d0;

    if (a0 >= 0x00403090u) {                     /* 0x0039C4 cmpa.l #$403090,a0 ; bcc */
        r->d[0] = 0u;                            /* 0x0039DC moveq #$0,d0 */
        return;
    }
    r->a[4] = rd32(m, a0);                       /* 0x0039CC movea.l (a0),a4 */
    d0 = r->a[4];                                /* 0x0039CE move.l a4,d0 */
    wr32(m, a0, 0u);                             /* 0x0039D0 clr.l (a0)+ */
    wr32(m, a5 - 0x60EEu, a0 + 4u);              /* 0x0039D2 */
    push_long(m, r, 0x0039DAu);                  /* 0x0039D6 bsr.w $39e0 */
    Ea_0039E0(m, r);
    r->d[0] = d0;
}

/* 0x00393C: spawn one child of type A5-0x60C2 at the primed position. D1-D2,
 * A0-A2 and A4 are saved; the new object is A4 for the type handler call. */
static int h_393C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4_in = r->a[4];
    uint32_t d1_in = r->d[1], d2_in = r->d[2];
    uint32_t a0_in = r->a[0], a1_in = r->a[1], a2_in = r->a[2];
    uint32_t d1, a0;
    int ret = 0;

    h_39C0(m, r);                                /* 0x003940 bsr.w $39c0 */
    if (r->d[0] == 0u)                           /* 0x003948 tst.l d0 ; beq $39b6 */
        goto done;
    push_long(m, r, 0x003952u);                  /* 0x00394C jsr $a68fe.l */
    h_A68FE(m, r);
    if (r->d[0] == 0u)                           /* 0x003952 tst.l d0 ; beq $39b6 */
        goto done;
    wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) + 1u)); /* 0x003956 */
    wr32(m, r->a[4] + 0x38u, 0u);                /* 0x00395A move.l #$0,$38(a4) */
    d1 = rd32(m, a5 - 0x60E2u);                  /* 0x003962 move.l -$60e2(a5),d1 */
    if (d1 == 0u)                                /* 0x003966 bne.b $396c */
        wr32(m, a5 - 0x60E6u, r->a[4]);          /* 0x003968 */
    wr32(m, a5 - 0x60E2u, r->a[4]);              /* 0x00396C */
    wr32(m, r->a[4] + 0x34u, d1);                /* 0x003970 move.l d1,$34(a4) */
    if (d1 != 0u) {                              /* 0x003974 beq.b $397c */
        a0 = d1;                                 /* 0x003976 movea.l d1,a0 */
        wr32(m, a0 + 0x38u, r->a[4]);            /* 0x003978 move.l a4,$38(a0) */
    }
    wr16(m, r->a[4] + 0x5Cu, rd16(m, a5 - 0x60C0u)); /* 0x00397C */
    wr16(m, r->a[4] + 0xD2u, rd16(m, a5 + 0x1BACu)); /* 0x003982 */
    wr16(m, r->a[4] + 0x46u, rd16(m, a5 - 0x60C6u)); /* 0x003988 */
    wr16(m, r->a[4] + 0x4Au, rd16(m, a5 - 0x60C4u)); /* 0x00398E */
    d1 = rd16(m, a5 - 0x60C2u);                  /* 0x003994 move.w -$60c2(a5),d1 */
    wr16(m, r->a[4] + 0x5Au, (uint16_t)d1);      /* 0x003998 */
    d1 = (uint16_t)(d1 - 1u);                    /* 0x00399C subq.w #$1,d1 */
    d1 &= 0x00FFu;                               /* 0x00399E andi.w #$ff,d1 */
    a0 = 0x000A6352u;                            /* 0x0039A2 lea.l $a6352.l,a0 */
    ret = h_type(m, r, rd32(m, a0 + s16((uint16_t)d1) * 4u)); /* 0x0039A8/0x0039B0 */
done:
    r->d[1] = d1_in;                             /* 0x0039BA movem.l (a7)+,d1-d2/a0-a2/a4 */
    r->d[2] = d2_in;
    r->a[0] = a0_in;
    r->a[1] = a1_in;
    r->a[2] = a2_in;
    r->a[4] = a4_in;
    return ret;
}

/* 0x004856: refresh the child's four corner words from A4's extent and offset
 * them by the object's world position. */
static void h_4856(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x04u);           /* 0x004856 move.l $4(a4),d0 */
    uint32_t d1 = r->d[1], a0;

    if (d0 == 0u)                                /* 0x00485A beq.w $48f4 */
        return;
    a0 = d0;                                     /* 0x00485E movea.l d0,a0 */
    if (rd16(m, a4 + 0xACu) == 0u) {             /* 0x004860 tst.w $ac(a4) ; bne */
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x86u)); /* 0x004866 */
        d0 = wset(d0, rd16(m, a4 + 0x70u));      /* 0x00486C */
        d1 = wset(d1, rd16(m, a4 + 0x7Au));      /* 0x004870 */
    } else {
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x88u)); /* 0x004876 */
        d0 = wset(d0, rd16(m, a4 + 0x72u));      /* 0x00487C */
        d1 = wset(d1, rd16(m, a4 + 0x7Cu));      /* 0x004880 */
    }
    wr16(m, a0, (uint16_t)d0);                   /* 0x004884 move.w d0,(a0) */
    wr16(m, a0 + 2u, (uint16_t)(d0 + rd16(m, a4 + 0x76u))); /* 0x004886/0x00488A */
    wr16(m, a0 + 4u, rd16(m, a4 + 0x74u));       /* 0x00488E..0x004892 */
    wr16(m, a0 + 6u, (uint16_t)(rd16(m, a4 + 0x74u) + rd16(m, a4 + 0x78u))); /* 0x004896 */
    wr16(m, a0 + 8u, (uint16_t)d1);              /* 0x00489E */
    wr16(m, a0 + 0xAu, (uint16_t)(d1 + rd16(m, a4 + 0x80u))); /* 0x0048A2/0x0048A6 */
    wr16(m, a0 + 0xCu, rd16(m, a4 + 0x7Eu));     /* 0x0048AA..0x0048AE */
    wr16(m, a0 + 0xEu, (uint16_t)(rd16(m, a4 + 0x7Eu) + rd16(m, a4 + 0x82u))); /* 0x0048B2 */
    wr16(m, a4 + 0xAAu, rd16(m, a4 + 0x8Au));    /* 0x0048BA */
    d0 = wset(d0, rd16(m, a4 + 0x46u));          /* 0x0048C0 */
    d1 = wset(d1, rd16(m, a4 + 0x4Au));          /* 0x0048C4 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x52u))); /* 0x0048C8 */
    d1 = wset(d1, (uint16_t)(d1 + rd16(m, a4 + 0x54u))); /* 0x0048CC */
    wr16(m, a0, (uint16_t)(rd16(m, a0) + d0));   /* 0x0048D0 add.w d0,(a0) */
    wr16(m, a0 + 2u, (uint16_t)(rd16(m, a0 + 2u) + d0));  /* 0x0048D2 */
    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + d1));  /* 0x0048D6 */
    wr16(m, a0 + 6u, (uint16_t)(rd16(m, a0 + 6u) + d1));  /* 0x0048DA */
    wr16(m, a0 + 8u, (uint16_t)(rd16(m, a0 + 8u) + d0));  /* 0x0048DE */
    wr16(m, a0 + 0xAu, (uint16_t)(rd16(m, a0 + 0xAu) + d0)); /* 0x0048E2 */
    wr16(m, a0 + 0xCu, (uint16_t)(rd16(m, a0 + 0xCu) + d1)); /* 0x0048E6 */
    wr16(m, a0 + 0xEu, (uint16_t)(rd16(m, a0 + 0xEu) + d1)); /* 0x0048EA */
    wr8(m, a0 + 0x13u, 1u);                      /* 0x0048EE move.b #$1,$13(a0) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
}

/* 0x003FF4: queue one sprite command for the object when its on-screen bit
 * A4+0xB4 is clear, then let 0x004856 refresh the child corners. */
static void h_3FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d2;
    uint32_t a1, a2;

    if (rd16(m, a4 + 0xB4u) != 0u)               /* 0x003FF4 tst.w ; bne.w $406e */
        return;
    d0 = rd16(m, a4 + 0x46u);                    /* 0x003FFA */
    d1 = rd16(m, a4 + 0x4Au);                    /* 0x003FFE */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x52u));   /* 0x004002 */
    d1 = (uint16_t)(d1 + rd16(m, a4 + 0x54u));   /* 0x004006 */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u)); /* 0x00400A */
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u)); /* 0x00400E */
    a1 = rd32(m, a4 + 0x08u);                    /* 0x004012 movea.l $8(a4),a1 */
    d2 = rd16(m, a1 + 2u);                       /* 0x004018 move.w $2(a1),d2 */
    d0 = (uint16_t)(d0 - (uint16_t)((uint16_t)(d2 + 1u) << 3)); /* 0x00401C..0x004024 */
    d1 = (uint16_t)(d1 - (uint16_t)((uint16_t)(rd16(m, a1) + 1u) << 4)); /* 0x004016..0x004026 */
    d2 = rd16(m, a4 + 0x4Eu) & 7u;               /* 0x004028/0x00402C */
    a2 = a5 + 0x1CF0u + d2 * 2u;                 /* 0x004030/0x004034 */
    if (rd16(m, a2) != 0u) {                     /* 0x004038 tst.w (a2) ; beq $4068 */
        wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u)); /* 0x00403C subq.w #1,(a2) */
        d2 = a5 + 0x1D00u + d2 * 4u;             /* 0x00403E/0x004042 */
        a2 = rd32(m, d2);                        /* 0x004048 movea.l (a2),a2 */
        wr16(m, a2 - 2u, 0u);                    /* 0x00404A */
        wr16(m, a2 - 4u, rd16(m, a4 + 0xACu));   /* 0x00404E */
        wr16(m, a2 - 6u, rd16(m, a4 + 0x96u));   /* 0x004052 */
        wr16(m, a2 - 8u, (uint16_t)d1);          /* 0x004056 */
        wr16(m, a2 - 10u, (uint16_t)d0);         /* 0x004058 */
        wr16(m, a2 - 12u, 0u);                   /* 0x00405A */
        wr16(m, a2 - 14u, 0u);                   /* 0x00405E */
        wr32(m, a2 - 18u, a1);                   /* 0x004062 move.l a1,-(a2) */
        a2 -= 18u;
        wr32(m, d2, a2);                         /* 0x004064 move.l a2,(d2.l) */
    }
    r->a[1] = a1;                                /* A1 stays at the child record */
    push_long(m, r, 0x00406Eu);                  /* 0x004068 jsr $4856.l */
    h_4856(m, r);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (d2 & 0xFFFFu);
    r->a[2] = a2;
}

/* 0x003FB6: point the object's step hook at the 0x3FBE body and return to the
 * caller of this whole dispatch chain. */
static int h_3FB6(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x00u, 0x00003FBEu);       /* 0x003FB6/0x003FBA */
    return 0;                                    /* 0x003FBC rts */
}

/* 0x003FEA: physics step then re-arm. */
static int h_3FEA(const f3mem_t *m, f3regs_t *r)
{
    h_3FF4(m, r);                                /* 0x003FEA bsr.w $3ff4 */
    return h_3FB6(m, r);                         /* 0x003FEE bra.b $3fb6 */
}

/* 0x003FE4: jmp ([$18,a4]) */
static int h_3FE4(const f3mem_t *m, f3regs_t *r)
{
    switch (rd32(m, r->a[4] + 0x18u)) {
    case 0x00003FEAu: return h_3FEA(m, r);
    default: return -1;
    }
}

/* 0x003FDE: jmp ([$14,a4]) */
static int h_3FDE(const f3mem_t *m, f3regs_t *r)
{
    switch (rd32(m, r->a[4] + 0x14u)) {
    case 0x00003FE4u: return h_3FE4(m, r);
    default: return -1;
    }
}

/* 0x003FD8: jmp ([$10,a4]) - the object's handler dispatch */
static int h_3FD8(const f3mem_t *m, f3regs_t *r)
{
    switch (rd32(m, r->a[4] + 0x10u)) {
    case 0x00003FDEu: return h_3FDE(m, r);
    default: return -1;
    }
}

int Ea_0B05A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    /* 0x0B05A0 tst.w -$60b6(a5) ; bne.b $b0606 */
    if (rd16(m, a5 - 0x60B6u) != 0u) {
        /* 0x0B0606: reload the script pointer from the 0x0B0626 table */
        uint32_t d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x60CAu);

        d0 = rd32(m, 0x000B0626u + s16((uint16_t)d0) * 4u); /* 0x0B060A */
        wr32(m, a4 + 0x1Cu, d0);                 /* 0x0B0612 */
        wr32(m, a4 + 0x20u, a4 + 0x34u);         /* 0x0B0616/0x0B061A */
        wr16(m, a4 + 0x44u, 0u);                 /* 0x0B061E clr.w $44(a4) */
        return h_3FD8(m, r);                     /* 0x0B0622 jmp $3fd8.w */
    }

    /* 0x0B05A6 move.l $4(a4),d0 ; beq ; 0x0B05AE clr.w $10(a0) */
    {
        uint32_t a0 = rd32(m, a4 + 0x04u);

        if (a0 != 0u)
            wr16(m, a0 + 0x10u, 0u);
    }
    /* 0x0B05B2..0x0B05CA: spawn parameters for the type 0x37 child */
    wr16(m, a5 - 0x60C0u, rd16(m, a4 + 0x5Cu));
    wr16(m, a5 - 0x60C6u, (uint16_t)(rd16(m, a4 + 0x46u) + 0x10u));
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x4Au));
    wr16(m, a5 - 0x60C2u, 0x0037u);
    if (h_393C(m, r) < 0)                        /* 0x0B05D0 jsr $393c.l */
        return -1;
    /* 0x0B05D6..0x0B05EE: same for the type 0x38 child */
    wr16(m, a5 - 0x60C0u, rd16(m, a4 + 0x5Cu));
    wr16(m, a5 - 0x60C6u, (uint16_t)(rd16(m, a4 + 0x46u) + 0x10u));
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x4Au));
    wr16(m, a5 - 0x60C2u, 0x0038u);
    if (h_393C(m, r) < 0)                        /* 0x0B05F4 jsr $393c.l */
        return -1;

    wr32(m, a4 + 0x0Cu, 0x00003FD8u);            /* 0x0B05FA move.l #$3fd8,$c(a4) */
    return h_3FD8(m, r);                         /* 0x0B0602 jmp $3fd8.w */
}
