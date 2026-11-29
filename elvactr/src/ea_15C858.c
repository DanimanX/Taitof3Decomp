/* ROM 0x15C858: a bumper/elevator unit re-spawn tick - take the unit's position
 * at A4+0x46 / A4+0x4A, nudge it by (-4, -0x10) and hand it to the 0x15045E
 * random-spawn helper with group 7 and arg 1.
 *
 *   15C858  d0.w = w[A4+0x46] - 4 ; d1.w = w[A4+0x4A] - 0x10
 *   15C868  push 1, push 7, push d1, push d0 ; jsr 0x15045E
 *   15C87A  addq.w #8,a7 ; rts
 */
#include "ea_auto.h"

/* Spawn chain of 0x15045E carried locally: the shared Ea_15045E stops at a
 * handler (0x15CE4A) it does not dispatch yet, so this file replays the whole
 * 0x15045E -> 0x393C -> 0x15AC68 -> 0x393C(0x15CE4A) path itself. */
static int s_393c(const f3mem_t *m, f3regs_t *r);
static int s_15045e(const f3mem_t *m, f3regs_t *r);
static int s_15ce4a(const f3mem_t *m, f3regs_t *r);
static int field_init(const f3mem_t *m, f3regs_t *r, uint32_t script, uint32_t ret);



/* ROM 0x15CE4A: field object on script 0x15D2D8 (same init shape as 0x15CE84). */
static int s_15ce4a(const f3mem_t *m, f3regs_t *r)
{
    return field_init(m, r, 0x0015D2D8u, 0x0015CE56u);
}

/* ROM 0x15039A: is the map cell at A5+0x4A68 + (D0 - w[A5+0x1BC6])*2 free?
 * D0 = 0 (Z set) for the 0xBBBB/0x0B0B markers, else D0 = -1. */
static int s_15039a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t ok = 0u;

    /* 0x15039A tst.w $3790(a5) ; 0x15039E bne.b $1503be */
    if (rd16(m, a5 + 0x3790u) == 0u) {
        /* 0x1503A2 lea $4a68(a5),a0 ; 0x1503A6 sub.w $1bc6(a5),d0 ;
         * 0x1503AA/0x1503B4 cmpi.w #$bbbb / #$0b0b,(a0,d0.w*2) */
        int16_t idx = (int16_t)(uint16_t)(r->d[0] - rd16(m, a5 + 0x1BC6u));
        uint16_t cell = rd16(m, a5 + 0x4A68u + (uint32_t)(idx * 2));

        ok = (cell == 0xBBBBu || cell == 0x0B0Bu) ? 1u : 0u;
    }
    r->d[0] = ok ? 0u : 0xFFFFFFFFu;      /* 0x1503C2 / 0x1503BE moveq #$ff,d0 */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0039E0: clear the 0x3A longs of the new task record at A4. */
static int s_39e0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4];
    unsigned i;

    r->d[1] = 0u;                         /* 0x0039E6 moveq #$0,d1 */
    for (i = 0; i <= 0x39u; i++) {        /* 0x0039E2 move.w #$39,d2 ; dbra */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;  /* dbra leaves -1 */
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x000A6954: give the sub-record at A4+4 back to the free list at
 * A5-0xAE8 and clear its "in use" byte. */
static int s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    if (d0 != 0u) {                       /* 0x0A6958 beq.b $a6974 */
        uint32_t a0 = rd32(m, a5 - 0xAE8u) - 4u;

        r->a[1] = d0;                     /* 0x0A695A movea.l d0,a1 */
        wr32(m, a0, d0);                  /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, a5 - 0xAE8u, a0);         /* 0x0A6962 */
        wr8(m, d0 + 0x13u, 0u);           /* 0x0A6966 move.b #$0,$13(a1) */
        wr32(m, a4 + 0x04u, 0u);          /* 0x0A696C move.l #$0,$4(a4) */
    }
    r->d[0] = d0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0039C0: pop one task record from the free list at A5-0x60EE (limit
 * 0x403090) into A4 and clear it; D0 = the record, or 0 when the list is dry. */
static int s_39c0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x60EEu);

    if (a0 < 0x00403090u) {               /* 0x0039C4 cmpa.l #$403090 ; bcc */
        r->a[4] = rd32(m, a0);            /* 0x0039CC movea.l (a0),a4 */
        r->d[0] = r->a[4];                /* 0x0039CE move.l a4,d0 */
        wr32(m, a0, 0u);                  /* 0x0039D0 clr.l (a0)+ */
        r->a[0] = a0 + 4u;
        wr32(m, a5 - 0x60EEu, a0 + 4u);   /* 0x0039D2 move.l a0,-$60ee(a5) */
        push_long(m, r, 0x0039DAu);       /* 0x0039D6 bsr.w $39e0 */
        s_39e0(m, r);
    } else {
        r->d[0] = 0u;                     /* 0x0039DC moveq #$0,d0 */
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x000A68FE: pop one sub-record from the free list at A5-0xAE8 (limit
 * 0x407518) into A4+4, initialise it; D0 = the record, or 0 when dry. */
static int s_a68fe(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t a0 = rd32(m, a5 - 0xAE8u);

    if (a0 < 0x00407518u) {               /* 0x0A6902 cmpa.l #$407518 ; bcc */
        uint32_t a1 = rd32(m, a0);        /* 0x0A690A movea.l (a0),a1 */

        r->a[1] = a1;
        r->d[0] = a1;                     /* 0x0A690C move.l a1,d0 */
        wr32(m, a0, 0u);                  /* 0x0A690E clr.l (a0)+ */
        wr32(m, a5 - 0xAE8u, a0 + 4u);    /* 0x0A6910 move.l a0,-$ae8(a5) */
        r->a[0] = a0 + 4u;
        wr32(m, a4 + 0x04u, a1);          /* 0x0A6914 move.l a1,4(a4) */
        wr16(m, a1 + 0x00u, 0u);          /* 0x0A6918 clr.w (a1) */
        wr16(m, a1 + 0x08u, 0u);          /* 0x0A691A clr.w 8(a1) */
        wr16(m, a1 + 0x04u, 0u);          /* 0x0A691E clr.w 4(a1) */
        wr16(m, a1 + 0x0Cu, 0u);          /* 0x0A6922 clr.w $c(a1) */
        wr16(m, a1 + 0x10u, 0u);          /* 0x0A6926 clr.w $10(a1) */
        wr8(m, a1 + 0x12u, 0xFFu);        /* 0x0A692A move.b #$ff,$12(a1) */
        wr8(m, a1 + 0x13u, 0u);           /* 0x0A6930 clr.b $13(a1) */
    } else {
        r->d[0] = 0u;                     /* 0x0A6936 moveq #$0,d0 */
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x003A4A: install the four fixed renderer slots on the task at A4, point
 * its step vector at 0x3A7A, set A6 to it and store it at (A4). rts. */
static int s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0Cu, 0x00003A9Au);     /* 0x003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);     /* 0x003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);     /* 0x003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);     /* 0x003A62 */
    r->a[0] = a4 + 0x34u;                 /* 0x003A6A lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);         /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, a4, r->a[6]);                 /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0015AC34: claim one of the eight A5+0x4DCA slots for A4. D1 = 0 when a
 * slot was taken, else A4 is parked on the "no room" script and D1 = 1. */
static int s_15ac34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t a2 = a5 + 0x4DCAu;
    int16_t d1 = 7;
    unsigned i;

    for (i = 0; i <= 7u; i++, a2 += 4u) { /* 0x15AC38 move.w #$7,d1 ; dbra */
        if (rd32(m, a2) == 0u) {          /* 0x15AC3C tst.l (a2) ; bne */
            wr32(m, a2, a4);              /* 0x15AC42 move.l a4,(a2) */
            d1 = 0;                       /* 0x15AC44 moveq #$0,d1 */
            break;
        }
    }
    if (i > 7u) {                         /* 0x15AC50 all slots busy */
        wr32(m, a4 + 0x1Cu, 0x0015B44Au);
        r->a[0] = a4 + 0x34u;
        wr32(m, a4 + 0x20u, r->a[0]);
        wr16(m, a4 + 0x44u, 0u);
        d1 = 1;                           /* 0x15AC64 moveq #$1,d1 */
    }
    r->a[2] = a2;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)(uint16_t)d1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0015CE84 / 0x0015CEBE: field-object init reached through the 0x393C
 * handler table. Same shape for both scripts. */
static int field_init(const f3mem_t *m, f3regs_t *r, uint32_t script,
                      uint32_t ret)
{
    uint32_t a4 = r->a[4];

    /* bfset $5e(a4){14:1}: bit 14 counted from the MSB of the word */
    wr16(m, a4 + 0x5Eu, (uint16_t)(rd16(m, a4 + 0x5Eu) | 0x0002u));
    push_long(m, r, ret);                 /* jsr $a6954 */
    s_a6954(m, r);
    wr32(m, a4 + 0x04u, 0u);              /* move.l #$0,$4(a4) */
    wr16(m, a4 + 0x4Eu, 0u);              /* move.w #$0,$4e(a4) */
    wr16(m, a4 + 0x56u, 0u);              /* move.w #$0,$56(a4) */
    wr32(m, a4 + 0x1Cu, script);          /* the object's own script */
    r->a[0] = a4 + 0x34u;                 /* lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);         /* move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);              /* clr.w $44(a4) */
    return s_3a4a(m, r);                  /* jmp $3a4a */
}

/* ROM 0x0015AC68: standard object init. Take one of the eight A5+0x4DCA slots,
 * drop the placeholder sub-record, seed the movement fields, pick the script
 * from the tables at 0x15ACF4/0x15AD24 by (id-0x141), spawn the companion
 * object and finish through 0x3A4A. */
static int s_15ac68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    int16_t slot, idx;
    uint32_t d0;

    push_long(m, r, 0x15AC6Au);           /* 0x15AC68 bsr.w $15ac34 */
    s_15ac34(m, r);
    slot = (int16_t)(uint16_t)r->d[1];
    if (slot == 0) {                      /* 0x15AC6A bne.w $15acee */
        push_long(m, r, 0x15AC74u);       /* 0x15AC6E jsr $a6954 */
        s_a6954(m, r);
        wr32(m, a4 + 0x04u, 0u);          /* 0x15AC74 */
        wr16(m, a4 + 0x5Eu, 0u);          /* 0x15AC7C clr.w $5e(a4) */
        wr16(m, a4 + 0x56u, 1u);          /* 0x15AC80 */
        wr16(m, a4 + 0x4Eu, 1u);          /* 0x15AC86 */
        wr16(m, a4 + 0x52u, 0u);          /* 0x15AC8C */
        wr16(m, a4 + 0x54u, 4u);          /* 0x15AC92 */
        wr32(m, a4 + 0x90u, 0x00002C00u); /* 0x15AC98 */

        /* 0x15ACA0 d1 = w[4a] ; 0x15ACA4 d0 = w[46] ; 0x15ACA8 jsr $bd9f2 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x4Au);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x46u);
        push_long(m, r, 0x15ACAEu);
        Ea_0BD9F2(m, r);
        wr16(m, a4 + 0xBCu, (uint16_t)r->d[0]);   /* 0x15ACAE */

        /* 0x15ACB2 d0 = w[5a] - 0x141 ; 0x15ACBA long[1c] = tbl[d0.w*4]
         * (PC base = the extension word at 0x15ACBC) */
        idx = (int16_t)(uint16_t)(rd16(m, a4 + 0x5Au) - 0x141u);
        wr32(m, a4 + 0x1Cu, rd32(m, 0x0015ACF4u + (uint32_t)(idx * 4)));
        d0 = rd16(m, 0x0015AD24u + (uint32_t)(idx * 2));  /* 0x15ACC4 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;

        /* 0x15ACCC..0x15ACD8: stage the parent's position and the child id */
        wr16(m, a5 - 0x60C6u, rd16(m, a4 + 0x46u));
        wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x4Au));
        wr16(m, a5 - 0x60C2u, (uint16_t)d0);
        push_long(m, r, 0x15ACE2u);       /* 0x15ACDC jsr $393c */
        if (s_393c(m, r) < 0)
            return -1;
        /* 0x15ACE2 tst.l d0 ; beq $15acee ; 0x15ACE8 movea.l d0,a0 ;
         * 0x15ACEA move.l a4,$3c(a0) */
        if (r->d[0] != 0u) {
            r->a[0] = r->d[0];
            wr32(m, r->a[0] + 0x3Cu, a4);
        }
    }
    r->a[4] = a4;
    return s_3a4a(m, r);                  /* 0x15ACEE jmp $3a4a */
}

/* ROM 0x00393C: allocate a task (A4) and its sub-record, link it into the task
 * list at A5-0x60E2/-0x60E6, seed it from the staging words at A5-0x60C0/-0x60C6
 * /-0x60C4/-0x60C2 and run the type's init handler from the table at 0xA6352,
 * indexed by (id-1)&0xFF. D0 = the task; D1/D2/A0-A2/A4 are restored. */
static int s_393c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv[6], d0, sp0 = r->a[7];
    int rc = 0;

    sv[0] = r->d[1]; sv[1] = r->d[2];
    sv[2] = r->a[0]; sv[3] = r->a[1]; sv[4] = r->a[2]; sv[5] = r->a[4];

    push_long(m, r, 0x003944u);           /* 0x003940 bsr.w $39c0 */
    s_39c0(m, r);
    d0 = r->d[0];                         /* 0x003944 movem.l d0,-(a7) */
    if (d0 != 0u) {                       /* 0x003948 tst.l d0 ; beq */
        push_long(m, r, 0x003952u);       /* 0x00394C jsr $a68fe */
        s_a68fe(m, r);
        if (r->d[0] != 0u) {              /* 0x003952 tst.l d0 ; beq */
            uint32_t a4 = r->a[4];
            uint32_t tail, id, handler;

            wr16(m, a5 - 0x60F0u,
                 (uint16_t)(rd16(m, a5 - 0x60F0u) + 1u));   /* 0x003956 */
            wr32(m, a4 + 0x38u, 0u);                        /* 0x00395A */
            tail = rd32(m, a5 - 0x60E2u);                   /* 0x003962 */
            if (tail == 0u)                                 /* 0x003966 */
                wr32(m, a5 - 0x60E6u, a4);                  /* 0x003968 */
            wr32(m, a5 - 0x60E2u, a4);                      /* 0x00396C */
            wr32(m, a4 + 0x34u, tail);                      /* 0x003970 */
            if (tail != 0u)                                 /* 0x003974 */
                wr32(m, tail + 0x38u, a4);                  /* 0x003978 */
            wr16(m, a4 + 0x5Cu, rd16(m, a5 - 0x60C0u));     /* 0x00397C */
            wr16(m, a4 + 0xD2u, rd16(m, a5 + 0x1BACu));     /* 0x003982 */
            wr16(m, a4 + 0x46u, rd16(m, a5 - 0x60C6u));     /* 0x003988 */
            wr16(m, a4 + 0x4Au, rd16(m, a5 - 0x60C4u));     /* 0x00398E */
            id = rd16(m, a5 - 0x60C2u);                     /* 0x003994 */
            wr16(m, a4 + 0x5Au, (uint16_t)id);              /* 0x003998 */
            r->d[1] = (r->d[1] & 0xFFFF0000u)
                      | ((id - 1u) & 0xFFu);                /* 0x00399C/0x00399E */
            handler = rd32(m, 0x000A6352u
                           + (((id - 1u) & 0xFFu) * 4u));   /* 0x0039A2..0x0039A8 */
            r->a[1] = handler;

            push_long(m, r, 0x0039B2u);   /* 0x0039AC movem.l d0 ; jsr (a1) */
            switch (handler) {
            case 0x15AC68u: rc = s_15ac68(m, r); break;
            case 0x15CE4Au: rc = s_15ce4a(m, r); break;
            default:          rc = -1; break;
            }
            if (rc < 0) {                 /* handler not decompiled yet */
                r->d[0] = d0;
                r->d[1] = sv[0]; r->d[2] = sv[1];
                r->a[0] = sv[2]; r->a[1] = sv[3];
                r->a[2] = sv[4]; r->a[4] = sv[5];
                r->a[7] = sp0 + 4u;
                return -1;
            }
            r->d[0] = d0;                 /* 0x0039B2 movem.l (a7)+,d0 */
        }
    }
    r->d[0] = d0;                         /* 0x0039B6 movem.l (a7)+,d0 */
    r->d[1] = sv[0]; r->d[2] = sv[1];
    r->a[0] = sv[2]; r->a[1] = sv[3]; r->a[2] = sv[4]; r->a[4] = sv[5];
    r->a[7] += 4u;                        /* 0x0039BE rts */
    return 0;
}


static int s_15045e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0, d1, sv_d1, sv_d2, sv_a0;
    int rc;

    /* 0x15045E movem.l d1-d2/a0,-(a7) */
    sv_d1 = r->d[1]; sv_d2 = r->d[2]; sv_a0 = r->a[0];
    r->a[7] = sp - 12u;
    wr32(m, sp - 12u, sv_d1);
    wr32(m, sp - 8u, sv_d2);
    wr32(m, sp - 4u, sv_a0);

    /* 0x150462 move.w $16(a7),d1 ; 0x150466 move.w $12(a7),d0 ;
     * 0x15046A jsr $15039a(pc) */
    d1 = (sv_d1 & 0xFFFF0000u) | (uint32_t)rd16(m, sp + 0x0Au);
    r->d[1] = d1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, sp + 0x06u);
    push_long(m, r, 0x15046Eu);
    s_15039a(m, r);

    /* 0x15046E beq.b $15047c ; 0x150472 cmpi.w #$1,d1 ; beq.b $15047c ;
     * 0x15047A asr.w #$1,d1 */
    if (r->d[0] != 0u && (uint16_t)d1 != 1u)
        d1 = (d1 & 0xFFFF0000u) | ((uint32_t)((int16_t)(uint16_t)d1 >> 1) & 0xFFFFu);

    /* 0x15047C subq.w #$1,d1 ; 0x15047E jsr $1338.l */
    d1 = (d1 & 0xFFFF0000u) | ((d1 - 1u) & 0xFFFFu);
    r->d[1] = d1;
    push_long(m, r, 0x150484u);
    Ea_001338(m, r);

    /* 0x150484 and.w d1,d0 ; 0x150486 bne.w $1504cc */
    d0 = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & d1) & 0xFFFFu);
    if ((uint16_t)d0 != 0u) {
        r->d[0] = d0;
        r->d[1] = sv_d1;
        r->d[2] = sv_d2;
        r->a[0] = sv_a0;
        r->a[7] = sp + 4u;                /* 0x1504CC movem.l (sp)+ ; rts */
        return 0;
    }

    /* 0x15048A move.w $14(a7),d0 ; 0x15048E lea $1504d2(pc),a0 ;
     * 0x150492 movea.l (a0,d0.w*4),a0 */
    d0 = (uint32_t)rd16(m, sp + 0x08u);
    {
        int16_t sel = (int16_t)(uint16_t)d0;
        uint32_t a0 = rd32(m, 0x001504D2u + (uint32_t)(sel * 4));
        uint32_t id;

        /* 0x150496 jsr $1338.l */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 & 0xFFFFu);
        push_long(m, r, 0x15049Cu);
        Ea_001338(m, r);

        /* 0x15049C andi.w #$7,d0 ; 0x1504A0 asl.w #$3,d0 ;
         * 0x1504A2 move.b -$7f30(a5),d1 ; ext.w ; asl.w #$1,d1 ; add.w d1,d0 */
        d0 = r->d[0] & 0x7u;
        d0 <<= 3;
        d1 = (r->d[1] & 0xFFFF0000u)
             | ((uint32_t)(uint16_t)((int16_t)(int8_t)rd8(m, r->a[5] - 0x7F30u) * 2)
                & 0xFFFFu);
        d0 = (d0 + d1) & 0xFFFFu;
        r->d[1] = d1;

        /* 0x1504AC move.w (a0,d0.w),d0: scale 1, so a byte offset */
        id = rd16(m, a0 + (uint32_t)(uint16_t)d0);

        /* 0x1504B0 move.w $10(a7),d1 ; 0x1504B4 move.w $12(a7),d2 */
        r->d[1] = (sv_d1 & 0xFFFF0000u) | (uint32_t)rd16(m, sp + 0x04u);
        r->d[2] = (sv_d2 & 0xFFFF0000u) | (uint32_t)rd16(m, sp + 0x06u);
        /* 0x1504B8/0x1504BC/0x1504C0 stash the three words for the spawner */
        wr16(m, r->a[5] - 0x60C6u, (uint16_t)r->d[1]);
        wr16(m, r->a[5] - 0x60C4u, (uint16_t)r->d[2]);
        wr16(m, r->a[5] - 0x60C2u, (uint16_t)id);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | id;

        /* 0x1504C4 jsr $393c.l ; 0x1504CA moveq #$0,d0 */
        push_long(m, r, 0x1504CAu);
        rc = s_393c(m, r);
    }
    r->d[0] = 0u;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;
    return rc;
}

/* ROM 0x15C858 */
int Ea_15C858(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t d0, d1;
    int rc;

    d0 = (uint16_t)(rd16(m, a4 + 0x46u) - 4u);      /* 0x15C858/0x15C85C */
    r->d[0] = set_word(r->d[0], d0);
    d1 = (uint16_t)(rd16(m, a4 + 0x4Au) - 0x10u);   /* 0x15C860/0x15C864 */
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, 1u);                            /* 0x15C868 move.w #$1,-(a7) */
    push_word(m, r, 7u);                            /* 0x15C86C move.w #$7,-(a7) */
    push_word(m, r, d1);                            /* 0x15C870 move.w d1,-(a7) */
    push_word(m, r, d0);                            /* 0x15C872 move.w d0,-(a7) */

    push_long(m, r, 0x15C87Au);                     /* 0x15C874 jsr $15045E */
    rc = s_15045e(m, r);

    r->a[7] = sp + 4u;                              /* 0x15C87A addq.w #8,a7 (callee already popped 0x15C87A) ; 0x15C87C rts */
    if (rc < 0)
        return -1;
    return 0;
}
