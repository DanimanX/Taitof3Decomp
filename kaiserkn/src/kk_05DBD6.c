/* ROM 0x05DBD6: background script player. D0 < 0: start script D0.b in channel (D0>>16)&3 (table 0x05DE60, scripts
 * 0x05DD08; bit 15 = loop). D0 >= 0: step the channel; D0.w = 0 running, 0xFFFF looped, 0xFFF7 ended. */
/* DATA 0x05DE60-0x05DE6F: 4 pointers to the channels, read at 0x05DBF8 and 0x05DCC6 */
#include "kk_auto.h"

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

/* ROM 0x0024D6: clear the tile page at 0x610000 and its line table at 0x62A000. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                          /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                   /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                          /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x0024F4 move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                         /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x0024FE: clear the tile page at 0x611000 and its line table at 0x62A200. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                          /* 0x0024FE lea.l $611000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x002504 move.l #$1000, d1 */
    push_long(m, r, 0x00002510u);                                   /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A200u;                                          /* 0x002510 lea.l $62a200.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x002516 move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x00251C move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                         /* 0x002520 jmp $1fc6.l */
}

/* ROM 0x002526: clear the tile page at 0x612000, its line table, and the line attributes. */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                                          /* 0x002526 lea.l $612000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x00252C move.l #$1000, d1 */
    push_long(m, r, 0x00002538u);                                   /* 0x002532 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A400u;                                          /* 0x002538 lea.l $62a400.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x00253E move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x002544 move.w #$3f, d0 */
    push_long(m, r, 0x0000254Eu);                                   /* 0x002548 jsr $1fc6.l */
    if (Kk_001FC6(m, r) < 0) return -1;
    r->a[0] = 0x00624400u;                                          /* 0x00254E lea.l $624400.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x002554 move.l #$200, d1 */
    push_long(m, r, 0x0000255Eu);                                   /* 0x00255A jsr $25ca(pc) */
    r->d[0] = set_word(r->d[0], 0xFE00u);                           /* 0x0025CA move.w #$fe00, d0 */
    r->d[1] = set_word(r->d[1] >> 1, (uint16_t)((r->d[1] >> 1) - 1u)); /* 0x0025CE..0x0025D0 lsr.l #$1, d1 ; subq.w #$1, d1 */
    do {
        wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) & r->d[0]));   /* 0x0025D2 and.w d0, (a0)+ */
        r->a[0] += 2u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));      /* 0x0025D4 dbra d1, $25d2 */
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    r->a[7] += 4u;                                                  /* 0x0025D8 rts */
    r->a[0] = 0x00628400u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                           /* 0x002568 move.w #$80, d0 */
    r->d[1] = 0x000001C0u;                                          /* 0x00256C move.l #$1c0, d1 */
    return Kk_001FC6(m, r);                                         /* 0x002572 jmp $1fc6.l */
}

/* ROM 0x05EDCE: draw screen layout D0.b (table 0x05E70E); D0 bit 31 clears its tile page first. */
static int sKk_05EDCE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);                                       /* 0x05EDCE movem.l d0-d1/a0, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[1] = r->d[0];                                              /* 0x05EDD2 move.l d0, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4)); /* 0x05EDD4 lsl.w #$4, d0 */
    r->a[0] = 0x0005E70Eu + (uint32_t)(int32_t)(int16_t)r->d[0];    /* 0x05EDD6 lea.l $f936(a16, d0.w), a0 */
    if (rd16(m, r->a[0]) == 0x0000u) goto L_05EE08;                 /* 0x05EDDC..0x05EDE0 cmpi.w #$0, (a0) ; beq.w $5ee08 */
    if (rd16(m, r->a[0]) == 0x0001u) goto L_05EE18;                 /* 0x05EDE4..0x05EDE8 cmpi.w #$1, (a0) ; beq.w $5ee18 */
    if (rd16(m, r->a[0]) == 0x0002u) goto L_05EE28; else goto L_05EDF8; /* 0x05EDEC..0x05EDF4 cmpi.w #$2, (a0) ; beq.w $5ee28 ; bra.w $5edf8 */
L_05EDF8:
    r->a[1] = 0x00613000u;                                          /* 0x05EDF8 lea.l $613000.l, a1 */
    r->a[2] = 0x00002578u; goto L_05EE34;                           /* 0x05EDFE lea.l $2578.l, a2 ; 0x05EE04 bra.w $5ee34 */
L_05EE08:
    r->a[1] = 0x00610000u;                                          /* 0x05EE08 lea.l $610000.l, a1 */
    r->a[2] = 0x000024D6u; goto L_05EE34;                           /* 0x05EE0E lea.l $24d6.l, a2 ; 0x05EE14 bra.w $5ee34 */
L_05EE18:
    r->a[1] = 0x00611000u;                                          /* 0x05EE18 lea.l $611000.l, a1 */
    r->a[2] = 0x000024FEu; goto L_05EE34;                           /* 0x05EE1E lea.l $24fe.l, a2 ; 0x05EE24 bra.w $5ee34 */
L_05EE28:
    r->a[1] = 0x00612000u;                                          /* 0x05EE28 lea.l $612000.l, a1 */
    r->a[2] = 0x00002526u;                                          /* 0x05EE2E lea.l $2526.l, a2 */
L_05EE34:
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x05EE34 swap d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_05EE46;              /* 0x05EE36..0x05EE38 tst.w d1 ; bmi.w $5ee46 */
    push_long(m, r, r->a[1]);                                       /* 0x05EE3C movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x0005EE42u);                                   /* 0x05EE40 jsr (a2) */
    switch (r->a[2]) {
    case 0x000024D6u: if (sKk_0024D6(m, r) < 0) return -1; break;
    case 0x000024FEu: if (sKk_0024FE(m, r) < 0) return -1; break;
    case 0x00002526u: if (sKk_002526(m, r) < 0) return -1; break;
    default:          if (Kk_002578(m, r) < 0) return -1; break;
    }
    pop_long(m, r, &r->a[0]);                                       /* 0x05EE42 movem.l (a7)+, a0-a1 */
    pop_long(m, r, &r->a[1]);
L_05EE46:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x0002u));        /* 0x05EE46 move.w $2(a0), d0 */
    push_word(m, r, (uint16_t)r->d[0]);                             /* 0x05EE4A move.w d0, -(a7) */
    r->d[0] = 0x00000000u;                                          /* 0x05EE4C moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x0004u));        /* 0x05EE4E move.w $4(a0), d0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];       /* 0x05EE52 adda.w d0, a1 */
    push_long(m, r, r->a[1]);                                       /* 0x05EE54 move.l a1, -(a7) */
    r->d[0] = rd32(m, r->a[0] + 0x0006u);                           /* 0x05EE56 move.l $6(a0), d0 */
    push_long(m, r, r->d[0]);                                       /* 0x05EE5A move.l d0, -(a7) */
    if ((int32_t)rd32(m, r->a[0] + 0x000Au) < 0) goto L_05EE74;     /* 0x05EE5C..0x05EE60 tst.l $a(a0) ; bmi.w $5ee74 */
    if (call(m, r, 0x0005EE6Au, Kk_003FBE) < 0) return -1;          /* 0x05EE64 jsr $3fbe.l */
    r->a[7] = r->a[7] + 0x000Au;                                    /* 0x05EE6A lea.l $a(a7), a7 */
    pop_long(m, r, &r->d[0]);                                       /* 0x05EE6E movem.l (a7)+, d0-d1/a0 */
    pop_long(m, r, &r->d[1]);
    pop_long(m, r, &r->a[0]);
    r->a[7] += 4u; return 0;                                        /* 0x05EE72 rts */
L_05EE74:
    if (call(m, r, 0x0005EE7Au, Kk_003F94) < 0) return -1;          /* 0x05EE74 jsr $3f94.l */
    r->a[7] = r->a[7] + 0x000Au;                                    /* 0x05EE7A lea.l $a(a7), a7 */
    pop_long(m, r, &r->d[0]);                                       /* 0x05EE7E movem.l (a7)+, d0-d1/a0 */
    pop_long(m, r, &r->d[1]);
    pop_long(m, r, &r->a[0]);
    r->a[7] += 4u; return 0;                                        /* 0x05EE82 rts */
}

int Kk_05DBD6(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x05EDCEu) { if (sKk_05EDCE(m, r) < 0) return -1; r->pc = rd32(m, r->a[7] - 4u); return 0; }   /* back at the address that its rts took */
    push_long(m, r, r->a[2]);                                       /* 0x05DBD6 movem.l d1-d3/a0-a2, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    if ((int32_t)r->d[0] < 0) goto L_05DCB8; else goto L_05DBEA;    /* 0x05DBDA..0x05DBE0 tst.l d0 ; bmi.w $5dcb8 ; bra.w $5dbea */
L_05DBE4:
    pop_long(m, r, &r->d[1]);                                       /* 0x05DBE4 movem.l (a7)+, d1-d3/a0-a2 */
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->a[0]);
    pop_long(m, r, &r->a[1]);
    pop_long(m, r, &r->a[2]);
    r->a[7] += 4u; return 0;                                        /* 0x05DBE8 rts */
L_05DBEA:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x05DBEA swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x05DBEC andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DBF0 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DBF2 add.w d0, d0 */
    r->a[0] = 0x0005DE60u;                                          /* 0x05DBF4 lea.l $5de60(pc), a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x05DBF8 movea.l (a0, d0.w), a0 */
    if ((int32_t)rd32(m, r->a[0]) < 0) goto L_05DBE4;               /* 0x05DBFC..0x05DBFE tst.l (a0) ; bmi.b $5dbe4 */
    r->a[1] = rd32(m, r->a[0] + 0x0004u);                           /* 0x05DC00 movea.l $4(a0), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                  /* 0x05DC04 move.w (a1), d0 */
    if ((uint8_t)r->d[0] == rd8(m, r->a[0] + 0x0008u)) goto L_05DC16; /* 0x05DC06..0x05DC0A cmp.b $8(a0), d0 ; beq.w $5dc16 */
    wr8(m, r->a[0] + 0x0008u, (uint8_t)(rd8(m, r->a[0] + 0x0008u) + 0x01u)); goto L_05DBE4; /* 0x05DC0E addq.b #$1, $8(a0) ; 0x05DC12 bra.w $5dbe4 */
L_05DC16:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x0002u));        /* 0x05DC16 move.w $2(a1), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xFF00u)); /* 0x05DC1A andi.w #$ff00, d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_05DC54;              /* 0x05DC1E..0x05DC20 tst.w d0 ; bmi.w $5dc54 */
    if ((uint16_t)r->d[0] == 0u) goto L_05DC5A; else goto L_05DC2C; /* 0x05DC24..0x05DC28 beq.w $5dc5a ; bra.w $5dc2c */
L_05DC2C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x0002u));        /* 0x05DC2C move.w $2(a1), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xFF00u)); /* 0x05DC30 andi.w #$ff00, d0 */
    if ((uint16_t)r->d[0] != 0x0100u) goto L_05DC4A;                /* 0x05DC34..0x05DC3C cmpi.w #$100, d0 ; beq.w $5dc40 ; bra.w $5dc4a */
    if (call(m, r, 0x0005DC46u, sKk_0024FE) < 0) return -1; else goto L_05DC76; /* 0x05DC40 jsr $24fe.l ; 0x05DC46 bra.w $5dc76 */
L_05DC4A:
    if (call(m, r, 0x0005DC50u, sKk_0024D6) < 0) return -1; else goto L_05DC76; /* 0x05DC4A jsr $24d6.l ; 0x05DC50 bra.w $5dc76 */
L_05DC54:
    r->d[0] = 0x00000000u; goto L_05DC60;                           /* 0x05DC54 moveq #$0, d0 ; 0x05DC56 bra.w $5dc60 */
L_05DC5A:
    r->d[0] = 0x80000000u;                                          /* 0x05DC5A move.l #$80000000, d0 */
L_05DC60:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x0002u));        /* 0x05DC60 move.w $2(a1), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xFF00u)); /* 0x05DC64 andi.w #$ff00, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x05DC68 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x0002u));        /* 0x05DC6A move.w $2(a1), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x05DC6E andi.w #$ff, d0 */
    if (call(m, r, 0x0005DC76u, sKk_05EDCE) < 0) return -1;         /* 0x05DC72 jsr $5edce(pc) */
L_05DC76:
    wr8(m, r->a[0] + 0x0008u, 0x00u);                               /* 0x05DC76 move.b #$0, $8(a0) */
    r->a[1] = rd32(m, r->a[0] + 0x0004u);                           /* 0x05DC7C movea.l $4(a0), a1 */
    r->a[1] += 4u;                                                  /* 0x05DC80 addq.w #$4, a1 */
    wr32(m, r->a[0] + 0x0004u, r->a[1]);                            /* 0x05DC82 move.l a1, $4(a0) */
    if ((int16_t)rd16(m, r->a[1]) >= 0) goto L_05DCB2;              /* 0x05DC86..0x05DC88 tst.w (a1) ; bpl.w $5dcb2 */
    if ((int8_t)rd8(m, r->a[0] + 0x0009u) < 0) goto L_05DCA6;       /* 0x05DC8C..0x05DC94 tst.b $9(a0) ; bpl.w $5dc98 ; bra.w $5dca6 */
    wr32(m, r->a[0], 0xFFFFFFFFu);                                  /* 0x05DC98 move.l #$ffffffff, (a0) */
    r->d[0] = set_word(r->d[0], 0xFFF7u); goto L_05DBE4;            /* 0x05DC9E move.w #$fff7, d0 ; 0x05DCA2 bra.w $5dbe4 */
L_05DCA6:
    wr32(m, r->a[0] + 0x0004u, rd32(m, r->a[0]));                   /* 0x05DCA6 move.l (a0), $4(a0) */
    r->d[0] = set_word(r->d[0], 0xFFFFu); goto L_05DBE4;            /* 0x05DCAA move.w #$ffff, d0 ; 0x05DCAE bra.w $5dbe4 */
L_05DCB2:
    r->d[0] = 0x00000000u; goto L_05DBE4;                           /* 0x05DCB2 moveq #$0, d0 ; 0x05DCB4 bra.w $5dbe4 */
L_05DCB8:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x05DCB8 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x05DCBA andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DCBE add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DCC0 add.w d0, d0 */
    r->a[0] = 0x0005DE60u;                                          /* 0x05DCC2 lea.l $5de60(pc), a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x05DCC6 movea.l (a0, d0.w), a0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x05DCCA swap d0 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_05DCDE;             /* 0x05DCCC..0x05DCD2 tst.w d0 ; bmi.w $5dcd4 ; bra.b $5dcde */
    wr8(m, r->a[0] + 0x0009u, 0xFFu); goto L_05DCE8;                /* 0x05DCD4 move.b #$ff, $9(a0) ; 0x05DCDA bra.w $5dce8 */
L_05DCDE:
    wr8(m, r->a[0] + 0x0009u, 0x00u); goto L_05DCE8;                /* 0x05DCDE move.b #$0, $9(a0) ; 0x05DCE4 bra.w $5dce8 */
L_05DCE8:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x05DCE8 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DCEC add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DCEE add.w d0, d0 */
    r->a[1] = 0x0005DD08u;                                          /* 0x05DCF0 lea.l $5dd08(pc), a1 */
    r->a[1] = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x05DCF4 movea.l (a1, d0.w), a1 */
    wr32(m, r->a[0], r->a[1]);                                      /* 0x05DCF8 move.l a1, (a0) */
    wr32(m, r->a[0] + 0x0004u, r->a[1]);                            /* 0x05DCFA move.l a1, $4(a0) */
    wr8(m, r->a[0] + 0x0008u, 0x00u); goto L_05DBE4;                /* 0x05DCFE move.b #$0, $8(a0) ; 0x05DD04 bra.w $5dbe4 */
}
